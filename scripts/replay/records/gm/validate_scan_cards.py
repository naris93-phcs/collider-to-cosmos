"""Adapt the GMCALC approved EFTLO exports to the restricted GM300 card layout."""
from pathlib import Path
import math
import re
import sys

mass = int(sys.argv[1])
here = Path(__file__).resolve().parent / f"m{mass}"
repo = here.parents[4]
sys.path.insert(0, str(repo / 'MG5_aMC_v3_8_0'))
from models import check_param_card, import_ufo, model_reader

template = here.parent / 'm300' / 'param_card_m300.dat'
eftlo = check_param_card.ParamCard(str(here / 'param_card-EFTLO.dat'))
point = (here / 'point_validation.log').read_text()
assert 'W+W+    1.0000000000000000' in point
checks = [line for line in point.splitlines() if re.search(
    r'(Unitarity|bounded from below|alternative minima|real and positive|allowed)', line)]
assert len(checks) == 8 and all(line.split()[-1] == '1' for line in checks), checks
approved = {
    600: (626.57746009900711, 639.86045005686765, 233.85451945859572,
          0.043054615561510690, -0.11345638369378869, 0.62482054694119948),
    750: (772.75142707702412, 784.20561108670961, 351.33943790720838,
          0.049421562281564364, -0.11654751959176590, 1.2693638611529707),
}
m3, mH, expected_m1, lam1, alpha, width = approved[mass]
for label, expected_value in [('M_h [GeV]', 125), ('M_3 [GeV]', m3), ('M_H [GeV]', mH),
                              ('M_5 [GeV]', mass), ('M1 [GeV]', expected_m1),
                              ('M2 [GeV]', 10), ('lambda_1', lam1), ('alpha', alpha),
                              ('v_phi [GeV]', 244.98545930894571),
                              ('v_chi [GeV]', 8.705179236895912), ('sin(thetaH)', 0.1)]:
    value = float(re.search(fr'^\s*{re.escape(label)}\s*=\s*(\S+)', point, re.M)[1])
    assert math.isclose(value, expected_value, rel_tol=1e-12), (label, value, expected_value)
m1 = float(re.search(r'M1 \[GeV\]\s*=\s*(\S+)', point)[1])
sin_th = float(re.search(r'sin\(thetaH\)\s*=\s*(\S+)', point)[1])
widths = {}
for pdg, name in [(25, 'h'), (252, 'H'), (253, 'H3+'), (254, 'H3^0'),
                  (255, 'H5++'), (256, 'H5+'), (257, 'H5^0')]:
    decays = point.split(f'Decays of {name},', 1)[1]
    widths[pdg] = float(re.search(r'^\s*WIDTH\s+(\S+)', decays, re.M)[1])
    assert math.isclose(widths[pdg], eftlo['decay'].get((pdg,)).value, rel_tol=5e-6)

assert math.isclose(widths[255], width, rel_tol=1e-12)

match_blocks = {'neutralformfactors', 'rexchargedformfactors',
                'imxchargedformfactors', 'potentialparam', 'vev'}
card = check_param_card.ParamCard(str(template))
expected = {252: mH, 253: m3, 254: m3, 255: mass, 256: mass, 257: mass}
updates = {(block, p.lhacode[0]): p.value
           for block in match_blocks for p in eftlo[block]}
updates['potentialparam', 5] = m1
updates['vev', 1] = sin_th / math.sqrt(1 - sin_th**2)
updates.update({('decay', pdg): width for pdg, width in widths.items()})
for (block, pdg), value in updates.items():
    card[block].get((pdg,)).value = value
model = model_reader.ModelReader(import_ufo.import_model('GM_UFO'))
parameters = model.set_parameters_and_couplings(card)
for pdg, mass in expected.items():
    modelmass = parameters[model.get_particle(pdg).get('mass')].real
    assert math.isclose(modelmass, mass, rel_tol=2e-6), (pdg, modelmass, mass)
    updates['mass', pdg] = modelmass
    print(f'PDG {pdg}: model mass={modelmass:.15g} GeV, width={widths[pdg]:.15g} GeV')
for name in ['lam1', 'vphi', 'vchi', 'sa']:
    print(name, parameters.get('mdl_' + name))
for pdg, charge in [(253, 3), (255, 6), (256, 3)]:
    qn = card[f'qnumbers {pdg}']
    assert [qn.get((i,)).value for i in range(1, 5)] == [charge, 1, 1, 1]

# Keep original formatting and every unrelated SM/QNUMBERS line verbatim.
lines = []
block = ''
pending = updates.copy()
for line in template.read_text().splitlines(keepends=True):
    fields = line.partition('#')[0].lower().split()
    if fields and fields[0] == 'block':
        block = fields[1]
    match = re.match(r'^(\s*(?:DECAY\s+)?)(\d+)(\s+)(\S+)', line)
    if match:
        section = 'decay' if fields[0] == 'decay' else block
        key = section, int(match[2])
        if key in pending:
            line = line[:match.start(4)] + f'{pending.pop(key):.16e}' + line[match.end(4):]
    lines.append(line)
assert not pending, pending
output = here / f"param_card_m{mass}.dat"
output.write_text(''.join(lines))
model.set_parameters_and_couplings(str(output))
print('Restricted SM inputs and charged-scalar QNUMBERS preserved.')
