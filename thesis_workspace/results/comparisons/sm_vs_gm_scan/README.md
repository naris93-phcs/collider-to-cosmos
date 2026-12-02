# Preliminary particle-level GM mass scan

Five GM benchmarks (150, 300, 450, 600, 750 GeV) and the stored SM EW and QCD-induced W+W+jj components. Run from the repository root with the existing hep environment.

```bash
root -l -b -q 'thesis_workspace/analysis/macros/plot_gm_fiducial.C("thesis_workspace","sm_vs_gm_scan")'
```

Each directory contains 16 kinematic comparisons and four GM summary plots
in PDF and PNG. The ROOT file contains the full raw, normalized and differential
histograms. The kinematic summary records entries, flow counts and integral
checks. The mass summary records nominal values and separate uncertainties.
The cutflow summary contains counts and efficiencies relative to generated
events at each cumulative stage.

## Common binning

The same edges are used for both scan modes and all samples. All seven trees
were scanned before selecting the upper edges. Bin widths and lower edges
match the previously validated SM-vs-GM comparison. Ranges are half-open.

| Observable | Bins | Range | Width | Observed combined range |
|---|---:|---:|---:|---:|
| lepton1_pt | 110 | 0–1100 GeV | 10 GeV | 27.36–1049.69 GeV |
| lepton2_pt | 40 | 0–400 GeV | 10 GeV | 27.00–389.43 GeV |
| mll | 165 | 0–1650 GeV | 10 GeV | 20.18–1618.52 GeV |
| met | 42 | 0–840 GeV | 20 GeV | 30.04–810.96 GeV |
| mjj | 31 | 500–6700 GeV | 200 GeV | 500.25–6562.83 GeV |
| dy_jj | 28 | 2–9 | 0.25 | 2.00024–8.72560 |
| jet1_pt | 74 | 50–1900 GeV | 25 GeV | 65.01–1883.77 GeV |
| jet2_pt | 45 | 25–812.5 GeV | 17.5 GeV | 35.00–781.30 GeV |

## Normalization and uncertainties

The macro uses the nominal equal-weight convention documented in the
[GM manifest](../../gm/samples.json) and reads the [GM rates](../../gm/cross_sections.csv),
[SM rates](../../cross_sections.csv) and [GM cutflow](../../gm/cutflow.csv).
Normalized densities divide by the selected count and bin width.
Differential fiducial rates multiply counts by the generator cross section
divided by the analyzed sample size and bin width. EW+ uses its parent's
cross section and the 10,000-event analyzed subset as the denominator.
Kinematic bars use Sumw2 and give approximate per-bin MC counting errors
with fixed normalization factors. The generator-rate plot shows the
integration error, the efficiency plots show binomial MC errors, and the
fiducial-rate plot shows the MC and propagated integration errors separately.
Adjacent cumulative cutflow points share events. The bars are marginal
uncertainties and the summaries provide no covariance or systematic errors.
Cutflow points are offset within each category for readability. Mass-summary
points are evaluated at the five benchmark masses.

## Scientific status

The GM selection uses the broad prompt ancestry approximation and the SM
release uses directW. The existing EW+ regression found no candidate migration.
Equivalent validation for QCD+ remains open, as does exact historical
analysis-build provenance. The EW+ pilot-to-parent rate shift is +6.05%.
The impact of the historical GM150 QNUMBERS declarations remains unresolved.
The newer GM logs document SLHA notices and shower retries. The LHAPDF
systematics interface was unavailable for the newer runs, and the local
GMCALC build omits LoopTools-dependent radiative modes. ATLAS fiducial
validation, including MET, truth-object definitions and generation-cut
stability, is incomplete. The curves describe the stored selections and
the two SM curves represent individual production components. A complete
experimental background model would require additional components and
validation. See the [handover](../../../../docs/PHASE1.md) and
[thesis context](../../../../docs/VALIDATION_STATUS.md).
