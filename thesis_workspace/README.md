# Collider to Cosmos — χώρος εργασίας διπλωματικής

Ανοίγω αυτόν τον φάκελο για να βλέπω κώδικα, τέσσερα SM samples, πέντε GM benchmarks και έτοιμα
αποτελέσματα χωρίς περιήγηση στα generated MadGraph directories.
Τα links δείχνουν στα υπάρχοντα αρχεία· δεν δημιουργήθηκαν νέα physics data.

## Πού πηγαίνω

| Φάκελος | Τι ανοίγω συνήθως |
|---|---|
| [analysis/](analysis/) | `particle_level.cpp`, `reconstruction.h` και τα δύο χρήσιμα ROOT macros |
| samples/hepmc/ (local archive: `thesis_workspace/samples/hepmc`) | Τα showered inputs για SM και GM |
| [samples/root/](../results/datasets) | Τα διατηρούμενα τελικά ROOT για SM και GM |
| [plots/](plots/) | `four_sample_fiducial.pdf`, `combined_cutflow.pdf` και `physics_gallery/` |
| [results/](results/) | `cross_sections.csv`, `cutflow.csv`, `samples.json`, distributions και comparison JSON για SM. Στο [gm/](results/gm/) βρίσκονται τα GM cutflows, rates, provenance και checksums |
| [configs/](../configs) | Καταγεγραμμένες process/parameter/shower cards και generator banners |

Ο δικός μας ενεργός C++ κώδικας βρίσκεται στο `analysis/particle_level.cpp`
του κύριου repository. Το MG5 παράγει επιπλέον software/process directories·
εκείνα δεν είναι ανεξάρτητα thesis analyses και δεν χρειάζονται για προβολή.
Τα historical archives και το `analysis/pythia8312/` δεν εκτίθενται εδώ.

## Τα τέσσερα SM samples

EW = electroweak-induced, QCD = QCD-induced WWjj. `plus` = W+W+,
`minus` = W−W−, όχι πρόσημο event weight. Χρησιμοποιούν κοινή `lifetime`
particle-level ανάλυση, με 10.000 analyzed events ανά sample.

| Όνομα | HepMC | ROOT | Selected |
|---|---|---|---:|
| EW+ | ew_plus.hepmc (local archive: `thesis_workspace/samples/hepmc/ew_plus.hepmc`) | [ew_plus.root](../results/datasets/ew_plus.root) | 1.971 |
| EW− | ew_minus.hepmc (local archive: `thesis_workspace/samples/hepmc/ew_minus.hepmc`) | [ew_minus.root](../results/datasets/ew_minus.root) | 1.848 |
| QCD+ | qcd_plus.hepmc (local archive: `thesis_workspace/samples/hepmc/qcd_plus.hepmc`) | [qcd_plus.root](../results/datasets/qcd_plus.root) | 339 |
| QCD− | qcd_minus.hepmc (local archive: `thesis_workspace/samples/hepmc/qcd_minus.hepmc`) | [qcd_minus.root](../results/datasets/qcd_minus.root) | 291 |

Οι σύνδεσμοι περνούν από τα canonical `data/sm/` paths. Ειδικά το QCD−
καταλήγει στο `tag_1_pythia8_events_verified.hepmc`, ποτέ στο retired empty file.
Τα rates είναι preliminary: παραμένει το +6.05% EW+ pilot/parent ζήτημα,
το ATLAS fiducial audit είναι incomplete και λείπουν interference/systematics.

## Τα πέντε GM benchmarks

| Μάζα H₅⁺⁺ | HepMC | ROOT | Selected / generated |
|---|---|---|---:|
| 150 GeV | gm_150.hepmc (local archive: `thesis_workspace/samples/hepmc/gm_150.hepmc`) | [gm_150.root](../results/datasets/gm_150.root) | 724 / 10.000 |
| 300 GeV | gm_300.hepmc (local archive: `thesis_workspace/samples/hepmc/gm_300.hepmc`) | [gm_300.root](../results/datasets/gm_300.root) | 1.765 / 10.000 |
| 450 GeV | gm_450.hepmc (local archive: `thesis_workspace/samples/hepmc/gm_450.hepmc`) | [gm_450.root](../results/datasets/gm_450.root) | 2.290 / 10.000 |
| 600 GeV | gm_600.hepmc (local archive: `thesis_workspace/samples/hepmc/gm_600.hepmc`) | [gm_600.root](../results/datasets/gm_600.root) | 2.712 / 10.000 |
| 750 GeV | gm_750.hepmc (local archive: `thesis_workspace/samples/hepmc/gm_750.hepmc`) | [gm_750.root](../results/datasets/gm_750.root) | 2.800 / 10.000 |

Τα πέντε GM links οδηγούν στα original `run_03` έως `run_07` με σειρά μάζας. Το εγκεκριμένο grid είναι 150, 300, 450, 600 και 750 GeV.
Τα [GM rates](results/gm/cross_sections.csv) είναι προκαταρκτικά
αποτελέσματα particle level με ATLAS-inspired επιλογή σε `lifetime` και `prompt`.
Οι αρχικές διαδρομές και οι εκκρεμότητες καταγράφονται στο [GM manifest](results/gm/samples.json).
Από το repository root, `sha256sum -c thesis_workspace/results/gm/SHA256SUMS`
ελέγχει τα GM exports και τα αντίστοιχα αρχεία προέλευσης.

## VS Code και terminal

Στο WSL Ubuntu ορίζω το PROJECT_ROOT στη διαδρομή του checkout και ανοίγω:

```bash
cd "$PROJECT_ROOT"
code Collider_to_Cosmos_Thesis.code-workspace
```

Ο Explorer εμφανίζει μόνο το καθαρό thesis folder. Το νέο integrated terminal
ξεκινά στο κύριο repository root, για να λειτουργούν τα υπάρχοντα commands.
Δεν άλλαξαν οι global ή οι προηγούμενες τοπικές VS Code ρυθμίσεις.

```bash
pwd
source "$HOME/miniforge3/etc/profile.d/conda.sh"
conda activate hep
```

Αναμένω `pwd` = `$PROJECT_ROOT`. Αν άνοιξα terminal
από άλλο σημείο, επιστρέφω με το `cd` παραπάνω. Αν βρίσκομαι μέσα στο
`thesis_workspace/`, το `cd ..` επιστρέφει στο κύριο repository.

## Βλέπω ROOT χωρίς simulations ή build

Οι παρακάτω εντολές είναι Bash, από το repository root:

```bash
root -l thesis_workspace/samples/root/ew_plus.root
```

Μέσα στο ROOT prompt (C++):

```cpp
auto *f = TFile::Open("thesis_workspace/samples/root/ew_plus.root", "READ");
f->ls();
auto *t = f->Get<TTree>("fiducial_events");
t->GetEntries();
auto *cf = f->Get<TH1>("h_cutflow");
cf->Print("all");
.q
```

Δεν χρειάζεται επανεκτέλεση MadGraph/Pythia/C++. Για έτοιμη εικόνα ανοίγω
[τη σύγκριση](plots/four_sample_fiducial.pdf) ή το gallery στον Explorer.
Τα rates είναι στον [πίνακα cross sections](results/cross_sections.csv).
Τα `distributions.csv`/`comparison.json` είναι numerical comparison outputs,
ενώ το `combined_cutflow.txt` συνοδεύει το combined plot. Για binning και
normalization διαβάζω το [original gallery README](../results/physics_gallery/README.md).

## Τι δείχνω στον καθηγητή

1. Ανοίγω `analysis/particle_level.cpp`: εδώ ορίζονται objects, cuts και ROOT output.
2. Δείχνω `samples/hepmc/`: τέσσερα inputs, δύο charges και δύο production components.
3. Δείχνω `samples/root/` και το cutflow/tree: η ίδια ανάλυση εφαρμόζεται στα samples.
4. Ανοίγω `plots/four_sample_fiducial.pdf` και `plots/physics_gallery/05_Comparisons/`.
5. Ανοίγω `results/cross_sections.csv` και `results/samples.json` για rates και provenance.
6. Αν ζητηθούν generator settings, ανοίγω το αντίστοιχο `configs/*_generator_banner.txt`.

Η αλυσίδα είναι MadGraph → LHE → Pythia8 → HepMC → C++/FastJet → ROOT → plots.
Η επίδειξη των υπαρχόντων αποτελεσμάτων δεν απαιτεί νέα παραγωγή ή analysis.

## Configurations: τι γνωρίζουμε

- EW+: `ew_plus_process.mg5`, `ew_plus_parent_run.dat`, parameters, banner
  και `ew_plus_shower_10k.cmd`. Το run card αφορά τον parent των 50.000·
  το canonical HepMC είναι subset 10.000 events. Τα ουσιαστικά run settings
  του card συμφωνούν με το banner μετά την αφαίρεση comments/whitespace.
- EW−: process και parameters από το manual run, generator banner και
  `ew_minus_shower_10k.cmd`. Το banner καταγράφει MG5 seed 161804.
- QCD±: `*_recorded_process.mg5`, parameters και generator banners
  αντιστοιχούν στα original archived runs. Τα process/parameter περιεχόμενα
  ελέγχθηκαν έναντι των embedded banner cards, χωρίς CDATA wrappers.
- Τα standalone run cards των EW−/QCD+/QCD− γράφουν σήμερα seed 0, ενώ τα
  banners καταγράφουν αντίστοιχα 161804/42/314161. Δεν εκτίθενται εδώ ως
  exact effective run cards. Οι πραγματικές embedded run cards είναι μέσα
  στα τρία generator banners· δεν δημιουργήθηκαν νέα extracted cards.
- `qcd_plus_shower_nominal_reference.cmd` είναι nominal reference, όχι πλήρης
  καταγραφή των chunk invocations. Το `qcd_plus_effective_shower.log` κρατά
  τα logged overrides. Effective QCD shower seeds/chunks δεν έχουν πλήρως
  ανακατασκευαστεί. Το QCD− έχει την επιτυχή serial production shower card.
- Η παλιά QCD process syntax μπορεί να δείχνει παραπλανητικά coupling labels.
  Η QCD ταυτότητα στηρίζεται στο archived export/provenance record, όχι στο
  filename ή στην απομονωμένη command line. Βλ. [results index](../docs/RESULTS_INDEX.md).
- Η αρχική interactive manual EW− MG5 invocation παραμένει άγνωστη.

Οι cards είναι για ανάγνωση/provenance. Έχουν παλιά input/output paths και
working-directory assumptions· δεν τις εκτελώ ή επεξεργάζομαι για νέο run
χωρίς ξεχωριστό production setup.

## Symlinks και original locations

Symlink = μικρός σύνδεσμος προς άλλο αρχείο ή directory. Η επεξεργασία του
source μέσω link αλλάζει το ίδιο original source, όχι ανεξάρτητο αντίγραφο.
Ο σύνδεσμος δεν προστατεύει ένα ROOT/card από εγγραφή: τα references τα ανοίγω
σε READ και δεν γράφω νέα outputs πάνω τους.

| Workspace source link | Original location, από repository root |
|---|---|
| `analysis/particle_level.cpp` | `analysis/particle_level.cpp` |
| `analysis/reconstruction.h` | `validation/lifetime_impact/reconstruction.h` |
| `analysis/plot_cutflow.C` | `analysis/plot_cutflow.C` |
| `analysis/fiducial_shapes.C` | `analysis/macros/fiducial_shapes.C` |

Από το repository root βρίσκω κάθε πραγματικό target:

```bash
ls -l thesis_workspace/analysis/ thesis_workspace/configs/
readlink thesis_workspace/samples/hepmc/qcd_minus.hepmc
readlink -e thesis_workspace/samples/hepmc/qcd_minus.hepmc
readlink -e thesis_workspace/analysis/reconstruction.h
```

Το πρώτο readlink δείχνει το relative target, το `-e` ακολουθεί όλη την αλυσίδα.
Τα original artifacts υπάρχουν και στο `results/samples.json`. Τα builds
γίνονται από το repository root με το υπάρχον CMake και original source paths,
όχι με νέα build definition μέσα σε αυτόν τον φάκελο.
Για build/run οδηγίες: [κύριο README](../README.md) και
[οδηγός χρήσης](../docs/PHASE1.md).
Το `SHA256SUMS` χρησιμοποιεί repository-relative paths, άρα ελέγχεται από εκεί.

Το τοπικό `.gitignore` επιτρέπει τα δεκαοκτώ ονομαστικά sample navigation links
που αλλιώς θα αγνοούνταν λόγω κατάληξης. Δεν αλλάζει την πολιτική για τα
original datasets. Το Git αποθηκεύει link targets, όχι τα μεγάλα event files.
Χωρίς τα originals ένα checkout έχει broken data links· απαιτείται data backup.
