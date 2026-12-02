# Changelog

## v0.3.0 — From Standard Model VBS to Extended Higgs Sectors

### Physics and Phenomenology

- Established four Standard Model same-sign WWjj reference samples, covering electroweak and QCD-induced production in both charge channels.
- Extended the analysis to the Georgi–Machacek model.
- Completed five doubly charged Higgs benchmark simulations at 150, 300, 450, 600 and 750 GeV, with fixed sin(theta_H) = 0.1.
- Analyzed a total of 90,000 Monte Carlo events across nine samples.
- Calculated benchmark selection efficiencies, generator cross sections and fiducial cross sections.
- Produced normalized and differential kinematic comparisons using common histogram binning.
- Recorded Monte Carlo selection and generator integration uncertainties separately.

### Analysis and Reconstruction

- Extended particle-level lepton ancestry handling.
- Implemented and documented prompt-lepton and direct-W selection modes.
- Improved photon dressing and ancestry diagnostics.
- Expanded cumulative cutflow and event-level ROOT outputs.
- Preserved scientific provenance and documented remaining validation limitations.

### Reproducibility

- Added nine portable selected-event ROOT datasets.
- Added dataset manifests and SHA-256 integrity checks.
- Implemented portable ROOT plotting replay.
- Verified numerical summary reproduction and histogram-level consistency.
- Improved configurable CMake dependency discovery.

### Scientific Visualization

- Added a publication-style collection of 12 figures in PNG and vector PDF formats.
- Added full benchmark mass-scan comparisons.
- Improved plot typography, legends, marker visibility and uncertainty presentation.
- Added logarithmic differential distributions and a dilepton-mass display zoom.
- Preserved numerical histogram contents and normalization throughout the visual refinement.

### Repository Organization

- Reduced the tracked public snapshot by removing unnecessary generated artifacts and compiled binaries.
- Preserved local simulation data and production directories.
- Retained essential production configurations, banners, benchmark definitions and provenance records.
- Preserved existing Git history and previous release tags.
- Introduced a redesigned README and project visual identity.

### Scientific Correction to v0.2.0

The 339-event sample previously described as electroweak same-sign WWjj production was identified as QCD-induced W⁺W⁺jj production.

This correction is supported by the archived run banner, exported matrix-element coupling orders and reproduction of the historical cutflow. See the [provenance and correction](docs/PHASE1.md#v020-sample-correction).

The current electroweak positive-charge reference sample contains 1,971 selected events out of 10,000 analyzed events.

The original release history is retained for transparency.

### Known Limitations

All results remain preliminary and particle-level.

Experimental fiducial validation, complete systematic uncertainties, historical provenance checks and signal–background interference studies remain outstanding.

Portable plotting replay has been verified. Full end-to-end production reproducibility from a clean public clone has not yet been established.

Statistical inference, exclusion limits and electroweak phase-transition calculations are planned research stages.

## Previous Releases

See the existing Git tags and GitHub release history for v0.1.0 and v0.2.0.
