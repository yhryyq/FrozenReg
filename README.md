# HPD — Variability Wizard

HPD is the software that accompanies the book
**_Stochastics and Computational Techniques: Exact Variability Propagation,
Liberated Distributions, Total Models, GUI-Based Tools_**
by Jean Parks (De Gruyter Brill).
For background, theory, and worked examples, please refer to the book.

This README covers only what readers need in order to **install** HPD
on their own computer and **launch** it for the first time.
All usage instructions are in the book.

---

## 1. System requirements

HPD is distributed as a Debian package (`.deb`) for **Ubuntu 22.04 LTS (64-bit)**.
The configuration that has been tested so far is listed in Section 1.4.
<TBD: decide the release platform: Ubuntu version (22.04 or 24.04) and Qt
build. The current HPD binary was built on Ubuntu 24.04 against Qt 5.12 from
qt.io; the tested build in Section 1.4 uses the distribution's own Qt 5.15.>

Before installing HPD, please install the following two groups of software.

### 1.1 Packages from Ubuntu

| Component | Apt package | Purpose |
|---|---|---|
| Qt 5 runtime | `libqt5widgets5`, `libqt5printsupport5`, `libqt5gui5` | GUI framework |
| Grace | `grace` (provides the `xmgrace` command) | Plotting back-end used by HPD |
| Ghostscript | `ghostscript` | Used when generating printable reports |
| tcsh | `tcsh` | Shell used by some of HPD's internal scripts |

```bash
sudo apt update
sudo apt install libqt5widgets5 libqt5printsupport5 libqt5gui5 \
                 grace ghostscript tcsh
```

### 1.2 Intel Fortran Compiler Classic (`ifort`) 2024.2

HPD **requires** Intel's Fortran compiler on your computer. Whenever you
enter a formula (for example `z = x*x + y*y + w`), HPD turns it into a small
Fortran program and compiles it with `ifort`. Without the compiler, HPD can
display earlier results but cannot compute new ones.

Intel stopped including `ifort` in its compiler releases after version
**2024.2**, so please install exactly that version. It is free to download
from Intel's official package repository (about 0.6 GB to download and
2.3 GB on disk); installing it means accepting Intel's license terms.

```bash
wget -O- https://apt.repos.intel.com/intel-gpg-keys/GPG-PUB-KEY-INTEL-SW-PRODUCTS.PUB \
  | gpg --dearmor | sudo tee /usr/share/keyrings/oneapi-archive-keyring.gpg > /dev/null
echo "deb [signed-by=/usr/share/keyrings/oneapi-archive-keyring.gpg] https://apt.repos.intel.com/oneapi all main" \
  | sudo tee /etc/apt/sources.list.d/oneAPI.list
sudo apt update
sudo apt install intel-oneapi-compiler-fortran-2024.2
```

### 1.3 Connect `ifort` to HPD

HPD was written for an older Intel installation layout, and it treats any
message from the compiler as an error, including the notice that `ifort` is
deprecated. The commands below create a small settings file in the location
HPD expects and turn off that one notice. Real errors in your formulas are
still reported.
<TBD: move this step into the `.deb` post-install script so that readers do
not have to run it by hand.>

```bash
sudo mkdir -p /opt/intel/bin
echo "-diag-disable=10448" | sudo tee /opt/intel/bin/hpd-ifort.cfg > /dev/null
sudo tee /opt/intel/bin/compilervars.sh > /dev/null <<'EOF'
# Load Intel oneAPI 2024.2 for HPD, and hide ifort's deprecation notice.
source /opt/intel/oneapi/setvars.sh --force > /dev/null 2>&1
export IFORTCFG=/opt/intel/bin/hpd-ifort.cfg
EOF
```

To check that it works, run:

```bash
bash -c 'source /opt/intel/bin/compilervars.sh && ifort --version'
```

It should print a line beginning with `ifort (IFORT) 2021.13`, with no
"deprecated" notice.

### 1.4 Tested configuration

HPD has been tested with the following versions:

| Component | Version tested |
|---|---|
| Operating system | Debian GNU/Linux 13 (trixie), 64-bit |
| HPD | Rebuilt from the source in this repository with `qmake` and GCC 14.2 |
| Qt 5 | 5.15.15 (the distribution's own packages) |
| Intel Fortran | `ifort` 2021.13.3, from oneAPI 2024.2 (Sections 1.2 and 1.3) |
| Grace | 5.1.25 |
| Ghostscript | 10.05.1 |
| tcsh | 6.24.13 |

What was checked: in **HPD_VA → TAVA**, the bundled Old Project `tavasimp`
was opened, its results and plots were displayed, the project was edited
and run again. The new results were identical to those of the original
2019 run. The other tools have not yet been re-tested on this configuration.

---

## 2. Installation

### 2.1 Obtain the package

Download the latest `.deb` from the
[Releases page](../../releases) of this repository:

```
hpd_1.0_amd64.deb
```

### 2.2 Install the package

Open a terminal in the directory where you saved the `.deb` file and run:

```bash
sudo apt install ./hpd_1.0_amd64.deb
```

This will:

- copy the HPD binary and its supporting files into `/usr/local/bin/`
  (<TBD: confirm final install prefix after the package is rebuilt for Ubuntu 22>);
- place an **HPD_Reg** icon on each user's desktop;
- copy the bundled example projects to `~/ProjectMasterFiles/` in your home
  directory.

If `apt` reports missing dependencies, install them and re-run the command
above; `apt` will then complete the installation automatically.

### 2.3 Verify the installation

After the command finishes, you should see:

- a new icon labelled **HPD_Reg** on your desktop;
- a new directory `~/ProjectMasterFiles/` containing the bundled example
  projects (e.g. `cantbeam`, `clutch`, and a `MasterFiles/` directory of
  pre-defined project files).

---

## 3. Launching HPD

There are two equivalent ways to launch HPD:

1. **Desktop icon (recommended)**: double-click the **HPD_Reg** icon on
   your desktop.
2. **Command line**: open a terminal and run
   ```bash
   source /opt/intel/bin/compilervars.sh
   /usr/local/bin/<TBD: final install dir>/VariabilityWizard
   ```
   The first line loads the Intel compiler settings from Section 1.3. HPD
   needs them to compute; the desktop icon loads them automatically
   <TBD: the `.deb` must install a launcher script that does this>.

The first screen offers a choice of HPD's tool suites:

- **HPD_VA** — variability analysis (includes TAVA, FRate, Linz, Cpk)
- **HPD_Opt** — optimisation tools (not activated in this release; see Section 4)
- **HPD_OW** / **HPD_OW_NoWt** — output-weighting tools
- **HPD_M** — moment-based tools

Select the suite you need; please consult the book for what each tool does
and how to interpret its outputs.

The bundled **Old Projects** (in `~/ProjectMasterFiles/MasterFiles/`) are
the example cases referenced throughout the book; they will appear in the
"Old Project" lists inside each HPD tool.

---

## 4. Known limitations

- **HPD_Opt**: As stated in the book, HPD_Opt has not been currently
  activated.
- **HPD_Frq**: Although HPD_Frq is mentioned in the book, that tool is not
  downloadable now. Please contact Prof. Noori at some future date for any
  status change (see Section 19.2 of the book for his contact details).

---

## 5. Getting help

For questions about the **science** or how to interpret HPD's output,
please refer to the book.

For other information, please contact Prof. Noori (see Section 19.2 of the
book for his contact details). He can also provide a rough user manual,
although the GUI is so user-friendly that you may not need it, and the book
gives a great deal of information on using the software.

For installation problems, please open an issue on this repository.

---

## 6. For developers

If you want to rebuild HPD from source rather than use the `.deb`,
please see [`docs/BUILDING.md`](docs/BUILDING.md) <TBD: this developer
document does not yet exist; it will be added once Alex confirms the build
toolchain (compiler versions, Qt version, gnu-Fortran availability for
all modules).>
