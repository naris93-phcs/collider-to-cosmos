<p align="center">   <img src="assets/collider_to_cosmos_banner.png" alt="Collider to Cosmos — artistic illustration of the connection between particle physics and cosmology" width="100%"> </p>

<p align="center"><em>Conceptual artwork illustrating the research themes.</em></p>

<h1 align="center">Collider to Cosmos</h1>

<p align="center">
 <b>From Collider Physics to the Early Universe</b><br>
 Same-Sign W-Boson Scattering · Extended Higgs Sectors · Electroweak Phase Transition
</p>

<p align="center">
 <img src="https://img.shields.io/badge/Release-v0.3.0-0891b2" alt="Release">
 <img src="https://img.shields.io/badge/C%2B%2B-17-00599C" alt="C++17">
 <img src="https://img.shields.io/badge/ROOT-Data%20Analysis-3776AB" alt="ROOT">
 <img src="https://img.shields.io/badge/Collision%20Energy-13%20TeV-0f766e" alt="Collision energy">
 <img src="https://img.shields.io/badge/Research-Ongoing-d97706" alt="Research status">
</p>

---

## Research Overview

How can measurements at particle colliders constrain the physics of the early Universe?

**Collider to Cosmos** is a computational particle physics research project investigating the connection between same-sign vector boson scattering, extended Higgs sectors and the electroweak phase transition.

The project establishes a Standard Model particle-level baseline for same-sign WW scattering and extends the analysis to the Georgi–Machacek model, focusing on the phenomenology of the doubly charged Higgs boson.

The long-term objective is to translate collider sensitivity into constraints on extended scalar sectors and investigate their implications for electroweak symmetry breaking in the early Universe.

Developed as part of an MSc thesis in Subatomic Physics at Aristotle University of Thessaloniki.

## Research at a Glance

| Analyzed MC events | Independent sample definitions | Collision energy |
| :----------------: | :----------------------------: | :--------------: |
|     **90,000**     |              **9**             |    **13 TeV**    |

| GM mass benchmarks | Kinematic observables | Benchmark mass range |
| :----------------: | :-------------------: | :------------------: |
|        **5**       |         **8**         |    **150–750 GeV**   |

The current release includes four Standard Model samples, five Georgi–Machacek benchmarks, portable selected-event ROOT datasets and reproducible plotting workflows.

All results are preliminary and obtained at particle level.

## Physics Framework

### Standard Model Vector Boson Scattering

Same-sign WW scattering provides a sensitive probe of the electroweak sector and the mechanism of electroweak symmetry breaking.

The analysis considers leptonic final states:

$$
pp \rightarrow W^\pm W^\pm jj
\rightarrow \ell^\pm \nu \ell^\pm \nu jj
$$

where the charged leptons are electrons or muons, with the corresponding neutrinos or antineutrinos.

Electroweak and QCD-induced production components are simulated separately for both charge channels.

### Beyond the Standard Model: Georgi–Machacek

The Georgi–Machacek model extends the Standard Model scalar sector through additional scalar triplets while preserving custodial symmetry at tree level in its custodially symmetric formulation.

Its physical scalar spectrum contains a custodial fiveplet, including a doubly charged Higgs boson.

The signal topology investigated here is

$$
pp \rightarrow H_{5}^{++},jj
\rightarrow W^{+(\ast)},W^{+(\ast)},jj
\rightarrow \ell^{+}\nu_{\ell},\ell^{+}\nu_{\ell},jj
$$

Five mass benchmarks are investigated:

$$
m_5 \in \{150,300,450,600,750\}\ \mathrm{GeV}
$$

at fixed

$$
\sin\theta_H=0.1.
$$

The benchmark points were evaluated using GMCALC, including the available theoretical consistency and indirect constraint checks.

The 150 GeV benchmark lies below the on-shell WW threshold, while the higher-mass benchmarks allow two on-shell W bosons.

## Computational Pipeline

```mermaid
flowchart TD
    A["Standard Model / Georgi–Machacek"] --> B["MadGraph5_aMC@NLO"]
    B --> C["LHE Events"]
    C --> D["Pythia8: Shower & Hadronization"]
    D --> E["HepMC Event Record"]
    E --> F["C++17 Particle-Level Analysis"]
    F --> G["FastJet Reconstruction"]
    G --> H["Fiducial Event Selection"]
    H --> I["ROOT Histograms & TTrees"]
    I --> J["Cross Sections & Kinematic Distributions"]
    J -.-> K["Statistical Inference"]
    K -.-> L["Model Parameter Constraints"]
    L -.-> M["Electroweak Phase Transition"]
```

Solid connections represent the implemented computational workflow. Dashed connections represent planned research stages.

### Analysis Features

- Particle-level event reconstruction.
- Dressed charged leptons.
- Photon ancestry filtering.
- Anti-kT jet clustering with R = 0.4.
- Lepton–jet overlap removal.
- Heavy-flavour jet identification through ghost association.
- Neutrino-based missing transverse momentum.
- ATLAS-inspired fiducial selections.
- Cumulative cutflows and event-selection efficiencies.
- ROOT-based normalized and differential distributions.
- Benchmark provenance and SHA-256 integrity checks.

## Standard Model Baseline

Four Monte Carlo samples establish the initial Standard Model reference.

| Production component | Analyzed events | Selected events | Efficiency | Fiducial cross section [fb] |
| -------------------- | --------------: | --------------: | ---------: | --------------------------: |
| EW W⁺W⁺jj            |          10,000 |           1,971 |     19.71% |                    2.054917 |
| EW W⁻W⁻jj            |          10,000 |           1,848 |     18.48% |                    0.753366 |
| QCD W⁺W⁺jj           |          10,000 |             339 |      3.39% |                    0.303440 |
| QCD W⁻W⁻jj           |          10,000 |             291 |      2.91% |                    0.112634 |

The EW positive-charge sample is an analyzed subset of a 50,000-event parent production.

These are separately simulated production components, not a complete experimental background prediction.

## Georgi–Machacek Mass Scan

Each benchmark contains 10,000 analyzed Monte Carlo events.

| Mass [GeV] | Selected | Efficiency [%] | Generator cross section [fb] |    Fiducial cross section [fb] |
| ---------: | -------: | -------------: | ---------------------------: | -----------------------------: |
|        150 |      724 |    7.24 ± 0.26 |          1.547986 ± 0.003732 | 0.112074 ± 0.004012 ± 0.000270 |
|        300 |    1,765 |   17.65 ± 0.38 |          0.600393 ± 0.001810 | 0.105969 ± 0.002289 ± 0.000320 |
|        450 |    2,290 |   22.90 ± 0.42 |          0.307839 ± 0.000885 | 0.070495 ± 0.001294 ± 0.000203 |
|        600 |    2,712 |   27.12 ± 0.44 |          0.178004 ± 0.000610 | 0.048275 ± 0.000791 ± 0.000165 |
|        750 |    2,800 |   28.00 ± 0.45 |          0.109070 ± 0.000461 | 0.030540 ± 0.000490 ± 0.000129 |

Efficiency uncertainties are binomial Monte Carlo selection uncertainties, expressed in percentage points.

For the fiducial cross sections, the first uncertainty is due to Monte Carlo selection statistics and the second is propagated from generator integration. These do not represent a complete systematic uncertainty budget.

### Production Rate and Selection Efficiency

The generator-level cross section decreases with increasing benchmark mass, while the fraction of events passing the fiducial selection increases.

<table> <tr> <td width="50%"><img src="results/publication/generator_cross_section.png" alt="Generator cross section versus GM benchmark mass"></td> <td width="50%"><img src="results/publication/selection_efficiency.png" alt="Selection efficiency versus GM benchmark mass"></td> </tr> </table>

### Fiducial Cross Section

The selected cross section is calculated as

$$
\sigma_{\mathrm{fid}} =
\sigma_{\mathrm{gen}}
\frac{N_{\mathrm{selected}}}{N_{\mathrm{analyzed}}}.
$$

<p align="center">   <img src="results/publication/fiducial_cross_section.png" width="85%" alt="Fiducial cross section versus GM benchmark mass"> </p>

The competition between the decreasing production rate and increasing selection efficiency produces the observed mass dependence of the fiducial signal cross section.

### Selection Dynamics

<p align="center">   <img src="results/publication/cumulative_selection_efficiency.png" width="95%" alt="Cumulative selection efficiency across the five GM benchmarks"> </p>

The cumulative cutflow illustrates how the different benchmark masses respond to the lepton, missing transverse momentum and VBS topology requirements.

## Kinematic Phenomenology

Eight observables are currently studied:

| Leptonic observables                  | Hadronic observables               |
| ------------------------------------- | ---------------------------------- |
| Leading lepton transverse momentum    | Leading jet transverse momentum    |
| Subleading lepton transverse momentum | Subleading jet transverse momentum |
| Dilepton invariant mass               | Dijet invariant mass               |
| Missing transverse momentum           | Dijet rapidity separation          |

### Dilepton Invariant Mass

<p align="center">   <img src="results/publication/mll_normalized_zoom_800.png" width="95%" alt="Normalized dilepton invariant mass distributions for SM and GM samples"> </p>

The dilepton invariant mass exhibits a pronounced dependence on the assumed GM benchmark mass, motivating its investigation as a discriminating observable in future statistical analyses.

It is not a direct reconstruction of the doubly charged Higgs mass because the final state contains two invisible neutrinos.

### Lepton Kinematics and VBS Topology

<table> <tr> <td width="50%"><img src="results/publication/lepton1_pt_normalized.png" alt="Normalized leading lepton transverse momentum"></td> <td width="50%"><img src="results/publication/mjj_normalized.png" alt="Normalized dijet invariant mass"></td> </tr> </table>

Normalized distributions isolate differences in kinematic shape, while differential cross sections retain information about the predicted event rates.

### Differential Fiducial Distributions

<p align="center">   <img src="results/publication/mll_differential_log.png" width="95%" alt="Differential fiducial dilepton invariant mass distributions on a logarithmic scale"> </p>

The complete figure collection is available in [results/publication](results/publication/).

## Reproducibility

The project supports three levels of scientific reuse.

### Level 1 — Explore Published Results

The repository includes numerical tables, cutflows, benchmark configurations and publication-style figures.

- [Standard Model results](results/)
- [GM benchmark results](thesis_workspace/results/gm/)
- [Full SM–GM comparison](thesis_workspace/results/comparisons/sm_vs_gm_scan/)
- [Publication figures](results/publication/)

### Level 2 — Reproduce the ROOT Analysis Figures

Nine compact selected-event ROOT datasets are included in [results/datasets](results/datasets/).

From the repository root, with a compatible ROOT environment:

```bash
root -l -b -q 'thesis_workspace/analysis/macros/plot_gm_fiducial.C("thesis_workspace","publication","results/datasets")'
```

The portable plotting workflow has been tested without the original production directories or local sample aliases.

The verification reproduced the existing numerical summaries byte-for-byte and confirmed histogram bin contents, bin edges and statistical errors.

Dataset provenance and integrity information are available in:

- [Dataset manifest](results/datasets/manifest.json)
- [SHA-256 checksums](results/datasets/SHA256SUMS)

### Level 3 — Reproduce Event Generation and Reconstruction

The full computational workflow uses:

| Tool               | Purpose                                         |
| ------------------ | ----------------------------------------------- |
| MadGraph5_aMC@NLO | Matrix elements and event generation            |
| GMCALC             | Georgi–Machacek benchmark calculation           |
| Pythia8            | Parton shower and hadronization                 |
| HepMC2             | Event representation                            |
| FastJet            | Jet reconstruction                              |
| C++17              | Particle-level analysis                         |
| ROOT               | Histograms, TTrees and scientific visualization |
| CMake              | Build configuration                             |
| Python             | Workflow utilities and numerical comparisons    |

External software and large event-generation files are not bundled in the current public snapshot.

See the [public reproducibility guide](docs/PHASE1.md) and [production configurations](configs/) for the documented setup and benchmark provenance.

Full end-to-end event-generation reproducibility from a clean public clone has not yet been established.

## Repository Organization

| Directory           | Contents                                                  |
| ------------------- | --------------------------------------------------------- |
| `analysis/`         | Particle-level reconstruction and analysis source         |
| `assets/`           | Project visual identity                                   |
| `configs/`          | Production cards and benchmark provenance                 |
| `docs/`             | Methodology, reproducibility and validation documentation |
| `references/`       | Scientific bibliography                                   |
| `results/`          | Numerical results, portable datasets and figures          |
| `scripts/`          | Computational workflow utilities                          |
| `thesis_workspace/` | Research workspace and ROOT plotting framework            |
| `validation/`       | Regression tests and validation evidence                  |

## Scientific Status and Limitations

This repository presents ongoing, preliminary phenomenological research.

The analysis is performed at particle level and is inspired by published ATLAS fiducial selections. It is not an official ATLAS analysis or a detector-level measurement.

Current limitations include:

- Incomplete validation against published ATLAS fiducial measurements.
- Remaining differences in truth-object and missing-momentum definitions.
- Differences between the SM direct-W and GM prompt-lepton selections.
- Outstanding historical build-provenance and GM150 metadata checks.
- Incomplete generator-cut stability and systematic uncertainty studies.
- No complete treatment of experimental backgrounds or signal–background interference.

No discovery significance, observed exclusion limits or electroweak phase-transition conclusions are claimed in this release.

Further details are documented in the [validation status](docs/VALIDATION_STATUS.md).

## Research Roadmap

| Research stage                                      | Status      |
| --------------------------------------------------- | ----------- |
| Computational event-generation pipeline             | Implemented |
| Standard Model same-sign WW baseline                | Implemented |
| Particle-level reconstruction and fiducial analysis | Implemented |
| Five-point Georgi–Machacek mass scan                | Completed   |
| SM–GM kinematic comparisons                         | Completed   |
| Experimental fiducial validation                    | Ongoing     |
| Statistical likelihood construction                 | Planned     |
| Expected 95% CL upper limits                        | Planned     |
| Extended Higgs parameter-space constraints          | Planned     |
| Electroweak phase-transition investigation          | Planned     |

## Release Notes

See the [changelog](CHANGELOG.md) and [v0.3.0 release notes](docs/releases/v0.3.0.md).

## Academic Context

**MSc in Subatomic Physics**
Aristotle University of Thessaloniki, Greece

**Thesis title:**
*From Collider Physics to the Early Universe: Same-Sign W-Boson Scattering, Extended Higgs Sectors and the Electroweak Phase Transition.*

**Supervisor:** Prof. Konstantinos Kordas

Scientific references and supporting literature are collected in [references/](references/).

---

<p align="center">   <b>From particle interactions to the evolution of the Universe.</b><br>   Collider to Cosmos · Computational Particle Physics Research </p>
