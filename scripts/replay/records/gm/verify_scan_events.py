"""Verify the approved GM600 and GM750 nominal LHE and HepMC records and their run configuration."""
from collections import Counter, defaultdict
from decimal import Decimal
import gzip
import json
import math
from pathlib import Path
import re
import sys

repo = Path(__file__).resolve().parents[4]
events = repo / 'production_runs/gm_h5pp_leptonic/Events'
mass = int(sys.argv[1])
run_name, seed, width = {
    600: ('run_06', 600051, 0.62482054694119948),
    750: ('run_07', 750057, 1.2693638611529707),
}[mass]
run = events / run_name
old_banner = (events / 'run_05/run_05_tag_2_banner.txt').read_text()
banners = list(run.glob(f'{run_name}_tag_*_banner.txt'))
assert len(banners) == 1, banners
banner_path = banners[0]
banner = banner_path.read_text()

def section(text, tag):
    return re.search(fr'<{tag}>\s*(.*?)\s*</{tag}>', text, re.S)[1].removeprefix('<![CDATA[').removesuffix(']]>').strip()

def settings(text):
    cards = {}
    for line in text.splitlines():
        content = line.partition('!')[0].strip()
        if content.startswith('#') or '=' not in content:
            continue
        value, key = content.rsplit('=', 1)
        cards[key.strip()] = value.strip()
    return cards

info = section(banner, 'MGGenerationInfo')
assert int(re.search(r'Number of Events\s*:\s*(\d+)', info)[1]) == 10000
sigma_pb = Decimal(re.search(r'Integrated weight \(pb\)\s*:\s*(\S+)', info)[1])
generated = settings(section(banner, 'MGRunCard'))
reference = settings(section(old_banner, 'MGRunCard'))
diff = {key: (reference.get(key), generated.get(key))
        for key in reference.keys() | generated.keys()
        if reference.get(key) != generated.get(key)}
assert not diff.keys() - {'iseed', 'run_tag'}, diff
assert int(generated['iseed']) == seed
assert section(banner, 'MG5ProcCard') == section(old_banner, 'MG5ProcCard')
card = section(banner, 'slha')
blocks = defaultdict(dict)
block = ''
for line in card.splitlines():
    fields = line.partition('#')[0].lower().split()
    if not fields:
        continue
    if fields[0] == 'block':
        block = ' '.join(fields[1:])
    elif fields[0] == 'decay':
        blocks['decay'][int(fields[1])] = float(fields[2])
    elif block == 'mass' or block.startswith('qnumbers'):
        blocks[block][int(fields[0])] = float(fields[1])
assert abs(blocks['mass'][255] - mass) < 0.001
assert math.isclose(blocks['decay'][255], width, rel_tol=1e-10)
for pdg, charge in [(253, 3), (255, 6), (256, 3)]:
    assert blocks[f'qnumbers {pdg}'] == dict(enumerate([charge, 1, 1, 1], 1))
lhe_weights = Counter()
with gzip.open(run/'unweighted_events.lhe.gz', 'rt') as stream:
    for line in stream:
        if line.strip() == '<init>':
            beams = next(stream).split()
            assert beams[-1] == '1'
            xsec_init, error, _, _ = next(stream).split()
        if line.strip().startswith('<event>'):
            lhe_weights[float(next(stream).split()[2])] += 1
assert len(lhe_weights) == 1 and sum(lhe_weights.values()) == 10000
nominal = next(iter(lhe_weights))
assert nominal > 0 and math.isclose(nominal, float(sigma_pb), rel_tol=1e-6)
assert math.isclose(float(xsec_init), float(sigma_pb), rel_tol=1e-6)
assert float(error) > 0
print(f'{banner_path.name}: {sigma_pb} pb, XERRUP={error} pb, seed={generated["iseed"]}',
      f'mass={blocks["mass"][255]}, width={blocks["decay"][255]}, XWGTUP={nominal}')

record = dict(banner=banner_path.name, generator_sigma_pb=str(sigma_pb),
              integration_error_pb=str(Decimal(error)), mg5_seed=int(generated['iseed']),
              banner_mass_gev=blocks['mass'][255], banner_width_gev=blocks['decay'][255],
              lhe_nominal_weight=nominal, lhe_events=10000)
if len(sys.argv) > 2:
    path = Path(sys.argv[2])
    shower_card = path.with_name(path.name.replace('_events.hepmc', '.cmd'))
    reference_card = events / 'run_05/tag_2_pythia8.cmd'

    def shower_settings(card_path):
        return {key.strip(): value.strip()
                for line in card_path.read_text().splitlines()
                if not line.lstrip().startswith(('!', '#')) and '=' in line
                for key, value in [line.split('=', 1)]}

    shower_old, shower_new = map(shower_settings, (reference_card, shower_card))
    for data in (shower_old, shower_new):
        data.pop('HEPMCoutput:file')
    assert shower_old == shower_new, {
        key: (shower_old.get(key), shower_new.get(key))
        for key in shower_old.keys() | shower_new.keys()
        if shower_old.get(key) != shower_new.get(key)}
    shower_log = shower_card.with_suffix('.log').read_text()
    versions = set(re.findall(r'This is PYTHIA version (\S+)', shower_log))
    assert versions == {'8.317'}, versions
    assert 'Inclusive cross section:' in shower_log
    counts = Counter()
    merging = set()
    chunks = []
    end = False
    with path.open('rb') as stream:
        for line in stream:
            if line.startswith(b'E '):
                fields = line.split()
                event, random_count = int(fields[1]), int(fields[11])
                weight_count = int(fields[12+random_count])
                assert weight_count >= 2
                weights = [float(w) for w in fields[13+random_count:]]
                assert len(weights) == weight_count
                counts[weights[0]] += 1
                merging.add(weights[1])
                if event == 0:
                    chunks.append(0)
                assert event == chunks[-1]
                chunks[-1] += 1
            if line.startswith(b'HepMC::IO_GenEvent-END_EVENT_LISTING'):
                end = True
    assert end and sum(counts.values()) == 10000 and len(counts) == 1
    assert all(math.isclose(weight, nominal, rel_tol=1e-6) for weight in (*counts, *merging))
    record.update(hepmc=path.name, hepmc_events=sum(counts.values()),
                  hepmc_nominal_weight=next(iter(counts)), hepmc_merging_slot_values=sorted(merging),
                  hepmc_numbering_sequence_sizes=chunks)
    print(f'{path.name}: {sum(counts.values())} events, chunks={chunks}, nominal={next(iter(counts))}')
(run/'event_validation.json').write_text(json.dumps(record, indent=2)+'\n')
