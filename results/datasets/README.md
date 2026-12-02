# Portable selected-event ROOT datasets

These nine files preserve the original canonical ROOT payloads, including the
fiducial_events trees and cutflows. See [manifest.json](manifest.json) for the
sample counts, source paths and SHA-256 digests. The generated count for SM EW+
is the 50,000-event parent. The analyzed 10,000-event subset is the
normalization denominator. These are preliminary simulations.

From the repository root, verify the files with:

    (cd results/datasets && sha256sum -c SHA256SUMS)

With ROOT in the existing hep environment, run:

    root -l -b -q 'thesis_workspace/analysis/macros/plot_gm_fiducial.C("thesis_workspace","publication")'

The macro uses a local workspace sample if available and falls back to
results/datasets. To select the portable copies explicitly, pass
"results/datasets" as the third macro argument. Rates and cutflows come from
the existing CSVs under thesis_workspace/results.

For the four-channel SM Python comparator, create a temporary workspace
with samples/root pointing to results/datasets. Run
scripts/replay/analysis/compare_four_samples.py with that workspace and a
new output directory. Original paths in the manifest identify archival
artifacts. Generator LHE and showered HepMC inputs are external.
