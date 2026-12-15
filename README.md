# HPD — Variability Wizard

HPD is the software that accompanies the book
**_Stochastics and Computational Techniques: Exact Variability Propagation,
Liberated Distributions, Total Models, GUI-Based Tools_**
by Jean Parks and Mohammad Noori.
For background, theory, and worked examples, please refer to the book.

This README covers only what readers need in order to **install** HPD
on their own computer and **launch** it for the first time.
All usage instructions are in the book.

---

## 1. System requirements

HPD runs on 64-bit Linux and has been tested on **Ubuntu 24.04 LTS** and
Debian 13. You build it from the source in this repository on your own
computer (Section 2). The exact versions it has been built and tested with
are listed in Section 1.4.

Before installing HPD, please install the following two groups of software.

### 1.1 Packages from your Linux distribution

| Component | Apt package | Purpose |
|---|---|---|
| Git | `git` | Downloads the HPD source |
| C++ compiler | `build-essential` | Builds the HPD program |
| Qt 5 | `qtbase5-dev` | GUI framework (also installs the Qt 5 run-time libraries) |
| Grace | `grace` (provides the `xmgrace` command) | Plotting back-end used by HPD |
| Ghostscript | `ghostscript` | Used when generating printable reports |
| tcsh | `tcsh` | Shell used by some of HPD's internal scripts |

```bash
sudo apt update
sudo apt install git build-essential qtbase5-dev grace ghostscript tcsh
```

### 1.2 Intel Fortran Compiler Classic (`ifort`) 2024.2

HPD **requires** Intel's Fortran compiler on your computer. It is used to
build HPD's numerical tools (Section 2.2), and whenever you enter a formula
(for example `z = x*x + y*y + w`), HPD turns it into a small Fortran program
and compiles it with `ifort`.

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

HPD has been built and run successfully with the following versions:

| Component | Ubuntu 24.04 LTS | Debian 13 |
|---|---|---|
| Operating system | Ubuntu 24.04.5 LTS, 64-bit | Debian GNU/Linux 13 (trixie), 64-bit |
| C++ compiler | GCC 13.3 | GCC 14.2 |
| Qt 5 | 5.15.13 | 5.15.15 |
| Intel Fortran | `ifort` 2021.13.3, from oneAPI 2024.2 | `ifort` 2021.13.3, from oneAPI 2024.2 |
| Grace | 5.1.25 | 5.1.25 |
| Ghostscript | 10.02.1 | 10.05.1 |
| tcsh | 6.24.10 | 6.24.13 |

All packages came from the distribution's own repositories, except Intel
Fortran (Sections 1.2 and 1.3).

What was checked: on a fresh Ubuntu 24.04 system, Sections 1 and 2 were
followed exactly as written; on Debian 13, Section 2 was. Both started from
a fresh download of this repository. Then, on both systems, in
**HPD_VA → TAVA**, the example project `tavasimp` was opened, its results
and plots were displayed, the project was edited and run again. The new
numerical results were identical to those of the original 2019 run. The
other tools have not yet been re-tested on these systems. Ubuntu 22.04 has
not been tested.

---

## 2. Installation

The commands below install HPD in the folder `~/HPD`. Run them one block at
a time in a terminal.

### 2.1 Download the source

```bash
git clone https://github.com/yhryyq/FrozenReg.git ~/HPD
```

### 2.2 Build HPD's numerical tools

This compiles the Fortran tools used by HPD_VA and HPD_M. It takes a few
minutes.

```bash
cd ~/HPD
source /opt/intel/bin/compilervars.sh
for tool in HPDVA HPDM; do
  (cd $tool/Fortran/CompiledTools && mkdir -p Objects && tcsh ./Compile.sh)
done
```

### 2.3 Build the HPD program

```bash
cd ~/HPD
qmake VariabilityWizard.pro
make -j"$(nproc)"
```

This creates the program `~/HPD/VariabilityWizard`. Compiler warnings are
normal; the build has succeeded if the file exists at the end.

### 2.4 Copy the example projects

HPD looks for projects in your home folder. The commands below copy the
example projects used in the book, and the folders they need, into it.

```bash
cd ~/HPD/ProjectMasterFiles
cp -r MF DEN DAT FCN ~/
cp -r Pearson_Files ~/MF/
cp -r MF/TAVAProjects/* ~/
mkdir -p ~/HPDReports
```

---

## 3. Launching HPD

Open a terminal and run:

```bash
cd ~/HPD
source /opt/intel/bin/compilervars.sh
./VariabilityWizard
```

The second line loads the Intel compiler settings from Section 1.3. HPD
needs them to compute, so please run it every time before starting HPD.

The first screen offers a choice of HPD's tool suites:

- **HPD_VA** — variability analysis (includes TAVA, FRate, Linz, Cpk)
- **HPD_Opt** — optimisation tools (not activated in this release; see Section 4)
- **HPD_OW** / **HPD_OW_NoWt** — output-weighting tools
- **HPD_M** — moment-based tools

Select the suite you need; please consult the book for what each tool does
and how to interpret its outputs.

The example projects copied in Section 2.4 appear in the "Old Project"
lists inside each HPD tool. For example, **HPD_VA → TAVA → Old Project**
lists `tavasimp`, `test5_3mean`, `test5_3sigma`, `Li_test4`, `Li_Test5` and
`Li_Test5_Blue`.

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
