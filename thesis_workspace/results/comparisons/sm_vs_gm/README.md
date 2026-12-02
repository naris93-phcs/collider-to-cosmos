# Preliminary particle-level SM and GM comparison

Run from the repository root in the existing `hep` environment.

```bash
root -l -b -q 'thesis_workspace/analysis/macros/plot_gm_fiducial.C("thesis_workspace","sm_vs_gm")'
```

The comparison uses the stored `fiducial_events` trees. Each sample has equal
nominal weights and uses its [SM rates](../../cross_sections.csv) or
[GM rates](../../gm/cross_sections.csv) export. Normalized densities use the
full selected count and bin width. Differential rates use the generator
cross section divided by the analyzed event count and bin width. For EW+,
the generator cross section is from the 50,000-event parent and the
denominator is the **10,000 analyzed events** in the subset. The documented
+6.05% pilot-to-parent rate shift remains an open normalization issue.

Both `mll_*_zoom` plots display 0–350 GeV from the same full-range histograms
and retain the full-range normalization. The ROOT file stores only the full
histograms. Error bars are approximate per-bin MC counting errors from
`Sumw2`. The shape denominator is treated as fixed. Bin covariance, generator
integration uncertainty and systematic uncertainties are excluded.

The historical SM samples use `directW` lepton ancestry and the GM samples
use the broader `prompt` ancestry approximation. The existing EW+ regression
found no candidate migrations, and the equivalent check is open for QCD+.
The precise analysis builds for the stored outputs remain incompletely
documented. The impact of the historical GM150 QNUMBERS declarations remains
unresolved. ATLAS fiducial validation, including MET and truth-object
definitions, is incomplete. The curves describe the four stored selections
and the two SM curves represent individual production components.
A validated common fiducial definition and a complete experimental background
model would require further work. See the [handover](../../../../docs/PHASE1.md)
and [prompt regression](../../../../validation/prompt_lepton/README.md).
