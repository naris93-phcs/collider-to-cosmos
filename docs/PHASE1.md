# v0.3.0 Phase 1 release preparation

## Viewing results

Open the SM [rate table](../results/cross_sections.csv) and [cutflow](../results/cutflow.csv),
the [GM rate table](../thesis_workspace/results/gm/cross_sections.csv), or the
[GM scan](../thesis_workspace/results/gm/plots/mass_scan/README.md) and
[SM–GM scan](../thesis_workspace/results/comparisons/sm_vs_gm_scan/README.md).
The five GM benchmarks are 150, 300, 450, 600 and 750 GeV. The SM EW+ parent
contains 50,000 events and the analyzed denominator is 10,000. These are
preliminary, ATLAS-inspired particle-level predictions. See
[validation status](VALIDATION_STATUS.md) for MET, truth objects, generation-cut
stability and limitations on comparisons. The GM ancestry mode is prompt.
The historical SM mode is directW. The EW+ normalization shift, GM150
QNUMBERS issue, historical analysis build provenance and systematic
uncertainties remain open. The SM curves show individual production components.

## Reproducing plots

Use ROOT 6.40.04 or a compatible version. The nine selected-event ROOT files are included in [results/datasets](../results/datasets/README.md).
The macro falls back to these regular files when the workspace aliases are absent.
An existing local workspace can keep its symlinks. Verify file hashes against the
dataset manifest before use. The original LHE and HepMC event files remain external inputs.

From the repository root:

    root -l -b -q 'thesis_workspace/analysis/macros/plot_gm_fiducial.C("thesis_workspace","gm_scan")'
    root -l -b -q 'thesis_workspace/analysis/macros/plot_gm_fiducial.C("thesis_workspace","sm_vs_gm_scan")'

Use a temporary workspace argument for verification. That workspace needs
samples/root, results/cross_sections.csv and results/gm/{cross_sections,cutflow}.csv.
The legacy modes are gm and sm_vs_gm. For the four-channel SM Python comparator,
run scripts/replay/analysis/compare_four_samples.py with the workspace as its
first argument and a new output directory as its second argument. The ROOT
input aliases and historical run folders in the manifests identify the
original local artifacts. A public checkout uses the curated exports and the
configuration records below.

## Replaying generation and analysis

The public configuration records are in configs/sm and configs/gm. Each
benchmark directory includes the banner, the process/run/SLHA sections
extracted from that banner, and the saved shower card. See phase1-copy-map.tsv
for the original path and the hashes of the extracted records. The marker
PROJECT_ROOT replaces local absolute prefixes in historical records. The
archived process record can contain session commands and its output directive
must point to a fresh scratch directory before replay. The recorded positive
QCD shower card is a reference. The log excerpt records available chunk
settings, with full effective chunk provenance still incomplete.

The validated local stack was MadGraph5_aMC@NLO 3.8.0, Pythia 8.317, HepMC
2.06.09, FastJet 3.5.1 and ROOT/PyROOT 6.40.04. Acquire these dependencies,
the corresponding GM UFO/restriction, and the required PDF sets separately.
The original GM production uses the recorded nominal settings and equal weights.
See the archived cards and manifests for seeds and mode choices. No model or
upstream software is bundled by this phase.

Configure a new CMake build with CMake >= 3.28 and a C++17 compiler. ROOT is
discovered through ROOT_DIR or CMAKE_PREFIX_PATH. Set CTC_FASTJET_ROOT,
CTC_HEPMC_ROOT and CTC_PYTHIA8_ROOT to the installation prefixes, or use
CMAKE_PREFIX_PATH. CTC_PYTHIA8_XML_DIR can point directly at xmldoc. The
existing hep environment and repository-local MadGraph HEPTools layout are
also supported. Use a fresh build directory when changing prefixes.

    cmake -S . -B /tmp/collider-build -DCMAKE_PREFIX_PATH="$CONDA_PREFIX"
    cmake --build /tmp/collider-build --target particle_level
    /tmp/collider-build/particle_level lifetime INPUT.hepmc FRESH.root prompt

Pass directW for historical SM analysis. Keep generator outputs and analysis
results outside the canonical aliases. The LHE preparation scripts in
scripts/replay/lhe accept the original LHE as argument one and a fresh output
directory as argument two. Some archived pipelines require historical inputs
and their recorded hashes. The scripts under scripts/replay/records preserve historical verification
entry points with their original run-layout assumptions. They are archival
references. The local [reproduction guide](REPRODUCIBILITY.md)
documents the original paths and limitations. Portable plotting replay was verified from an export of the public Git index
without original production directories or local sample aliases. Full
from-scratch production from a public clone remains unverified.

## v0.2.0 sample correction

The 339-event sample in the v0.2.0 tag README used the archived positive
run_04, seed 42, whose banner gives 10,000 events and 0.00895104 pb. The README
called it EW. Its input path and generator rate identify the run. The exported
matrix diagrams contain 160 labels QCD=2, QED=4, including the two leptonic W
decays. They establish QCD-induced W+W+jj production. The historical ROOT
snapshot matches all 12 published cutflow bins. See the [archived banner](../configs/sm/qcd_plus/banner.txt),
[coupling-order extract](../configs/sm/qcd_plus/diagram_orders.tsv) and
[v0.2.0 cutflow](../configs/sm/qcd_plus/v0.2.0-cutflow.csv).

## Publication decisions

The file inventories are explicit. The nine selected-event ROOT snapshots are approved for publication. Histogram
ROOT files, the historical ROOT snapshot, third-party source and model
implementations, PDF grids and papers remain local.
The project license remains undecided. The reference index provides arXiv and DOI
links. Local tools, production runs and previous release history remain available.
