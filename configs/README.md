# Configuration index

The authoritative generator settings are in the LHE banners. The separate
cards and effective shower logs are linked per sample in the
[results index](../docs/RESULTS_INDEX.md).

- EW positive generator process (local archive: `production_runs/ew_wpwpjj_50000_seed314159/cards/process.mg5`),
  run (local archive: `production_runs/ew_wpwpjj_50000_seed314159/cards/run_card.dat`) and
  parameter (local archive: `production_runs/ew_wpwpjj_50000_seed314159/cards/param_card.dat`) cards.
- EW negative manual [banner](sm/ew_minus/banner.txt),
  process (local archive: `production_runs/ew_wmwmjj_manual/Cards/proc_card_mg5.dat`),
  run (local archive: `production_runs/ew_wmwmjj_manual/Cards/run_card.dat`) and
  parameter (local archive: `production_runs/ew_wmwmjj_manual/Cards/param_card.dat`) cards.
- EW 10k Pythia cards for [W⁺W⁺](sm/ew_plus/shower.cmd)
  and [W⁻W⁻](sm/ew_minus/shower.cmd).
- Archived QCD Pythia [positive reference card](sm/qcd_plus/shower.cmd)
  and [negative effective production card](sm/qcd_minus/shower.cmd).
  The positive log records chunk-level overrides.

Central convention for the four files is LHE `event_norm=average`,
`IDWTUP=-4`, GeV kinematics and generator cross sections in pb.

## Card file links

- EW positive parent process (local archive: `configs/ew_plus_parent/process.mg5`), run (local archive: `configs/ew_plus_parent/run_card.dat`), parameters (local archive: `configs/ew_plus_parent/param_card.dat`)
- EW negative manual process (local archive: `configs/ew_minus_manual/process.mg5`), run (local archive: `configs/ew_minus_manual/run_card.dat`), parameters (local archive: `configs/ew_minus_manual/param_card.dat`)
- Pythia EW positive (local archive: `configs/shower/ew_plus_10k.cmd`), EW negative (local archive: `configs/shower/ew_minus_10k.cmd`), QCD positive nominal (local archive: `configs/shower/qcd_plus_nominal_reference.cmd`), QCD negative production (local archive: `configs/shower/qcd_minus_archived_production.cmd`)

The links expose the preserved cards. Replays use a fresh copy with their
own output paths and the working directory expected by the card.
