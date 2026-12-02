# Preliminary particle-level figures

The publication mode uses the validated seven-sample scan binning and
normalization, the stored [ROOT datasets](../datasets/README.md) and the existing
SM and GM CSV exports. Regenerate from the repository root with ROOT available:

    root -l -b -q 'thesis_workspace/analysis/macros/plot_gm_fiducial.C("thesis_workspace","publication","results/datasets")'

Each stem has a vector PDF and a PNG at 2400 × 1700 pixels, except the
cumulative cutflow PNG at 2600 × 1800 pixels.

| Stem | Display |
|---|---|
| generator_cross_section | Five GM points, generator integration uncertainty |
| selection_efficiency | Five GM points, binomial MC selection uncertainty |
| fiducial_cross_section | Five GM points, MC selection and propagated generator integration errors shown separately |
| cumulative_selection_efficiency | Five GM cutflows, binomial stage uncertainties |
| lepton1_pt_normalized | Leading-lepton transverse momentum |
| mll_normalized | Dilepton invariant mass |
| mll_normalized_zoom_800 | Same normalized dilepton histograms shown from 0 to 800 GeV |
| mjj_normalized | Dijet invariant mass |
| lepton1_pt_differential | Leading-lepton differential fiducial cross sections |
| lepton1_pt_differential_log | Same contents with logarithmic y axis |
| mll_differential | Dilepton differential fiducial cross sections |
| mll_differential_log | Same contents with logarithmic y axis |

Zooming changes only the frame. Logarithmic panels use a positive frame
limit derived from the smallest nonzero bin. The histogram contents and errors
are unchanged. Kinematic bars use the existing Sumw2 counting uncertainties.
The summary CSVs record full-range checks and separate uncertainty terms.
Mass points appear at the five calculated masses. The cumulative-cutflow
points are offset within each category for readability.

All samples are preliminary particle-level predictions for pp collisions
at 13 TeV. GM benchmarks have sin(theta_H) = 0.1. The SM release uses directW
and the GM release uses prompt. The QCD+ classifier cross-check, exact
historical analysis-build provenance, EW+ pilot/parent normalization shift,
GM150 QNUMBERS issue, generator-cut stability, systematics and ATLAS fiducial
validation remain open. The SM curves show individual production components.
See the [full comparison notes](../../thesis_workspace/results/comparisons/sm_vs_gm_scan/README.md).
