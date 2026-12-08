# DNAg5s-1.2.2

DNAg5 is a numerical simulator of the shapes of the generalized elastic
curves given by the real hyperelliptic solutions of the focusing gauged
modified KdV (FGMKdV) equation of genus g = 3 and 5, in

> S. Matsutani,
> *A numerical evaluation of real hyperelliptic solutions of the focusing
> gauged modified KdV equation*, arXiv:2612.09416 (2026),
> <https://arxiv.org/abs/2612.09416>.

Version 1.2.2, the version used in the paper, is archived at Zenodo:
<https://doi.org/10.5281/zenodo.24966257>

GitHub: <https://github.com/sh-matsutani/DNAg5s>

The points `phi_j` (j = 1, ..., g) on the hyperelliptic curve obey the CWBD
equation in the arc length `s`; the tangential angle `psi` and the curve
`Z = X + iY` are obtained from them.

All the libraries (`basictools`) are written by the author.

## Directory

| directory | contents |
|-----------|----------|
| `DNAg5/` | g = 3, 5, Euler method with turning at the branch points (link to `DNAg5-1.2.2/`) |
| `DNAg5R/` | g = 3, 5, Runge-Kutta method without turning (link to `DNAg5R-1.2.2/`) |
| `DNAg3C/` | g = 3, Runge-Kutta method including complex orbits (link to `DNAg3C-1.2.2/`) |
| `basictools/` | input-file reader (`iparams`) and utilities (link to `basictools-1.0.0/`) |
| `inputs/` | input files used in the paper, for `DNAg5`, `DNAg5R` and `DNAg3C` |
| `srctools/` | `connect.sh` (for `make pdf`), `inpconv.sh` (conversion of old input files) |

Each program consists of `HypCurve` (the points on the hyperelliptic
curve), `ElasCurve` (the elastic curve), `Output`, `Progress` and `mains`
(`input`, `init`, `main`, `test`).

## Build and run

A C++ compiler (`g++`) is required.

```
make clean; make
cd DNAg5R/mains/test/g3
../../main/DNAg5R.exe g3t1.inp > g3t1.log
```

The executables are `DNAg5/mains/main/DNAg5.exe`,
`DNAg5R/mains/main/DNAg5R.exe` and `DNAg3C/mains/main/DNAg3C.exe`.

The Makefiles do not follow the dependence on the libraries and the header
files, so run `make clean` before `make` after changing them.

Output files (every `Output.interval` steps from `istart` to `iend`):

| file | contents |
|------|----------|
| `<filehead>I.csv` | `istep`, `s`, `psi`, `dpsi/ds`, `t`, `dt/ds`, `X`, `Y` |
| `<filehead>II.csv` | `phi_j` (real and imaginary parts), `K_j` |
| `<filehead>III.csv` | `dt_g`, `dt_{g-1}` and the parts of each `j` |
| `<filehead>IV.csv` | `psi`, `dpsi/ds`, `dphi_j`, `Kresmax` |
| `<filehead>Ip.csv`, ..., `<filehead>IVp.csv` | the same with 16 digits (`precision = FINE`) |
| `<filehead>V.csv` | the global values of the run (below) |

The columns are separated by `|`, `||`, `|||` and `||||`.
With `header = ON`, the first line of each file gives the names of the
columns below. `phi1r, ..., phigr` stands for the `g` columns
`phi1r, phi2r, ..., phi5r` for `g = 5`, and so on.
`s` and `t` are measured from the step `istart`.

`<filehead>I.csv`

| header | description |
|--------|-------------|
| `istep` | istep |
| `s` | s |
| `psir` | psi = 2 (phi_1 + ... + phi_g), the tangential angle |
| `psii` | imaginary part of psi: the gauge part psi_i (`DNAg5`, `DNAg5R`), Im psi (`DNAg3C`) |
| `dpsirds` | d psir / d s, the curvature |
| `dpsiids` | d psii / d s |
| `s` | s |
| `tg` | t_g (= s) |
| `tgm1` | t_{g-1} |
| `tgm2` | t_{g-2} |
| `dtgds` | d t_g / d s |
| `dtgm1ds` | d t_{g-1} / d s |
| `dtgm2ds` | d t_{g-2} / d s |
| `X` | X, the real part of Z |
| `Y` | Y, the imaginary part of Z |

`<filehead>II.csv`

| header | description |
|--------|-------------|
| `istep` | istep |
| `s` | s |
| `sumphir` | phi_1 + ... + phi_g (real part) |
| `phi1r, ..., phigr` | phi_j (real part) |
| `s` | s |
| `sumphii` | imaginary part of phi_1 + ... + phi_g |
| `phi1i, ..., phigi` | imaginary part of phi_j: the gauge part (`DNAg5`, `DNAg5R`), Im phi_j (`DNAg3C`) |
| `K1, ..., Kg` | K_j (`DNAg5R`; not in `DNAg5`) |
| `K1r, ..., Kgr` | Re K_j (`DNAg3C`) |
| `K1i, ..., Kgi` | Im K_j (`DNAg3C`) |

`<filehead>III.csv`

| header | description |
|--------|-------------|
| `istep` | istep |
| `s` | s |
| `dtg` | increment of t_g (= s) in the step |
| `dtg_1, ..., dtg_g` | part of `dtg` from the point j |
| `istep` | istep |
| `s` | s |
| `dtgm1` | increment of t_{g-1} in the step |
| `dtgm1_1, ..., dtgm1_g` | part of `dtgm1` from the point j |

`<filehead>IV.csv`

| header | description |
|--------|-------------|
| `istep` | istep |
| `s` | s |
| `psir` | psir |
| `dpsirds` | d psir / d s |
| `dphi1r, ..., dphigr` | increment of phi_j (real part) in the step |
| `istep` | istep |
| `s` | s |
| `psii` | psii |
| `dpsiids` | d psii / d s |
| `dphi1i, ..., dphigi` | increment of the imaginary part of phi_j in the step |
| `Kresmax` | max_j \|K_j^2 - f_ang(phi_j)\| at the step |

`<filehead>V.csv` has six lines `name, value` (16 digits), the values at
the last step as they are (no interpolation):

| name | description |
|------|-------------|
| `ell` | `s` at the last step minus `s` at `istart` |
| `DeltaZ` | `|Z(last) - Z(istart)|` |
| `index(dpsi)` | the rotation index `n = round(Dpsi / 2 pi)`, `Dpsi = psi(last) - psi(istart)` |
| `Deltapsi` | `Dpsi - 2 pi n`, `n = index(dpsi)` |
| `Deltadpsids` | `dpsi/ds(last) - dpsi/ds(istart)` |
| `Kresidualmax` | maximum of `Kresmax` over all the steps from `istart` to `iend` |

## Input files used in the paper

The input files are in `inputs/DNAg5/`, `inputs/DNAg5R/` and
`inputs/DNAg3C/`, one directory for each program; `Readme.txt` in each
directory gives the correspondence to the models in the paper.

```
cd inputs/DNAg5R
../../DNAg5R/mains/main/DNAg5R.exe g3A_RK_m64.inp > g3A_RK_m64.log
```

| case in the paper | program | input file |
|-------------------|---------|------------|
| Model A | `DNAg5R` | `g3A_RK_m64.inp` |
| Model B | `DNAg5R` | `g5N23_RK_m1024.inp` |
| Model C | `DNAg5R` | `g5N57_RK_m1024.inp` |
| Model D | `DNAg3C` | `g3C-green-C2-cut.inp` |
| Models E--K | `DNAg5R` | `44-5-1C2`, `S31-1`, `S31`, `N20`, `12-2`, `fam15`, `fam23` |
| accuracy | `DNAg5R`, `DNAg5` | `*_RK_m*.inp`, `*_EU_m*.inp` |

## Input parameters

An input file consists of the classes `Epsparams`, `dsPackparams`,
`Hparams`, `InitCond` and `Output`; `//` begins a comment.
The same name in different classes denotes different items
(e.g. `Hparams.genus` and `InitCond.genus`, `Hparams.Debug` and
`Output.Debug`).

### Hparams and InitCond (the curve and the initial point)

| class | name | paper | meaning |
|-------|------|-------|---------|
| Hparams | `genus` | `g` | genus (3 or 5) |
| Hparams | `k[i]` | `k_i` | parameters of the curve |
| Hparams | `pm[i]` | | sign in `f_ang = prod_i (1 + pm_i k_i^2 sin^2 phi) / (k_1 ... k_g)^2` |
| Hparams | `ibst[j]`, `ibed[j]` | | the branch points at the ends of the `j`-th arc |
| Hparams | `type` | | `1`: the sign of `f_ang` reversed (`DNAg3C`) |
| InitCond | `ib[j]` | | the arc of `phi_j` |
| InitCond | `ratio[j]` | | initial `phi_j` at the ratio `ratio[j]` of the arc |
| InitCond | `phicor[j]` | | correction added to the initial `phi_j` |
| InitCond | `dir[j]` | | sign of the initial `K_j` |

### Epsparams and dsPackparams (the steps)

| class | name | program | meaning |
|-------|------|---------|---------|
| dsPackparams | `ds` | all | step in `s` |
| dsPackparams | `ratioSub`, `dsSubMin` | `DNAg5R`, `DNAg3C` | substeps: `dsSub <= ratioSub gap / |dphi/ds|`, `dsSub >= dsSubMin` |
| dsPackparams | `gapDetour`, `ratioDetour`, `dsDetourMax`, `dsHeightMin`, `nSubDetour` | `DNAg3C` | detours near the collisions of the points |
| Epsparams | `zero` | all | lower bound of `f_ang` against the square root of a negative number |
| Epsparams | `s_roundoff` | `DNAg5R`, `DNAg3C` | relative roundoff of `s` |
| Epsparams | `Imphi_zero` | `DNAg3C` | `|Im phi| > Imphi_zero` means complex |
| Epsparams | `dphi_nghd`, `dphi_restrt` | `DNAg5` | turning rule: neighborhood of a branch point and restart from it |

### Screen output and files

| class | name | default | meaning |
|-------|------|---------|---------|
| (all) | `Debug` | `OFF` | echo of the input data |
| Output | `filehead` | `dataOO` | head of the names of the output files |
| Output | `Nterminal` | `100` | number of steps |
| Output | `interval` | `1` | output every `interval` steps |
| Output | `Dinterval` | `interval` | one line of progress every `Dinterval` steps |
| Output | `istart`, `iend` | `0`, `Nterminal` | first and last steps of the output |
| Output | `precision` | `NFINE` | `FINE`: also the files with 16 digits |
| Output | `header` | `OFF` | `ON`: a line of the names of the columns before the first row |

## Converting old input files

An input file of the versions before DNAg5-1.0.2, DNAg5R-1.0.3 and
DNAg3C-1.0.2 is converted by

```
sh srctools/inpconv.sh old.inp > new.inp
```

which adds the classes `Epsparams` and `dsPackparams` with the names of the
program.

## Printing the sources

```
make pdf
```

makes a PDF of the sources in each directory (`a2ps` and `ps2pdf` are required).

## History

The libraries `basictools` (including `iparams`) are original libraries
written by S. Matsutani in 2015--2019 and modified since then.
DNAg3.0.1.3 was written by S. Matsutani on 2023.7.23--8.16 as software
drawing the shapes of the generalized elastic curves by the FGMKdV equation
of g = 3; it included DNAg3C.0.0.1a, in which the basic design toward the
complexification of the orbits was completed.
DNAg5.0.1.0 was written by S. Matsutani on 2025.7.23--2026.4.19 as the
software for g = 5; it uses the elementary symmetric polynomials so as to
treat a general genus.
They have been revised as follows.

| version | date | revision |
|---------|------|----------|
| basicutils | 2023.8.15 | class `cmplex` added |
| basictools-1.0.0 | 2025.6.29 | class `combinatory` added to basictools-0.1.4 |
| DNAg5.0.1.0b | 2026.10.17 | a bug in the turning, found by an error check with Claude, fixed |
| DNAg3.0.1.3b | 2026.10.21 | a bug in the turning, found by an error check with Claude, fixed |
| DNAg3C.0.0.1c | | complex orbits of g = 3, based on DNAg3C.0.0.1a in DNAg3.0.1.3b and consistent with DNAg5.0.1.0b, with the cooperation of Claude (lines not in the original: 25.5%) |
| DNAg5R.1.0.0 | | g = 3, 5 by the Runge-Kutta method without turning, based on DNAg5.0.1.0b and DNAg3C.0.0.1c, with the cooperation of Claude (lines not in the original: 9.5%) |
| DNAg5.1.2.0 | 2026.11.29 | package of DNAg5-1.1.0 (the Euler method of DNAg5.0.1.0b simplified), DNAg5R-1.1.0 and DNAg3C-1.1.0 (DNAg5R.1.0.0 and DNAg3C.0.0.1c), refactored so that the contents of the programs are clear, and basictools-1.0.0 (Makefiles arranged, name unchanged), with the cooperation of Claude |
| DNAg5.1.2.1 | 2026.12.02 | output changed (`Kresmax` in IV, the row of `s = 0`, `header`, `V.csv`, `Kresidual` in DNAg5, `itime` renamed `istep`), with the cooperation of Claude |
| DNAg5.1.2.1a | 2026.12.02 | DNAg5-1.2.1a, DNAg5R-1.2.1a, DNAg3C-1.2.1a (version names only) and the input files of the paper (`inputs/`) |
| DNAg5.1.2.1b | 2026.12.03 | `Deltadpsids` added to `V.csv`; test programs of `iparams` and the test directories revised |
| DNAg5s-1.2.2 | 2026.12.06 | the package renamed from DNAg5.1.2.x; DNAg5-1.2.2, DNAg5R-1.2.2, DNAg3C-1.2.2 (version names only); the temporary files of the editor removed |

The percentages are the lines of the source code not in the original
versions, written by Claude, an AI assistant developed by Anthropic.

## Copyright and license

Copyright (C) 2015-2026 Shigeki Matsutani

This program is free software: you can redistribute it and/or modify it
under the terms of the GNU General Public License version 3 or (at your
option) any later version. It is distributed WITHOUT ANY WARRANTY.
See the file `LICENSE` for the full text.
