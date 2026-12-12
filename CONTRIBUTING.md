# Contributing to TimeSplitters

## Build

You need GNU Make, Python 3, Wine (`wine32` on Debian), and MIPS binutils (`mips-linux-gnu-as`, `-ld`, `-objdump`). Extracting from a `.chd` also requires `chdman`.

Place one or more supported disc dumps in `roms/` (`.chd`, `.bin`/`.cue`, `.iso`, or the ELF itself):

- `SLUS_200.90` (USA v2.00, `us-2.0`)
- `SLUS_200.90` (USA v1.10, `us-1.1`)
- `SLES_500.78` (Europe EnFrDeEsIt, `eu`)

```sh
make
```

`make` (same as `make check`) extracts the program from your dump on first run (`make setup`), splits assembly units (`make split`), compiles and links every unit, and verifies the resulting binary matches the original release. `make toolchain` downloads the pinned C compiler into `toolchain/` and verifies its SHA-256 hash. Override tool paths in `local.mk`.

`make check CHECK=tree` requires no dump and verifies unit layout, non-overlapping sections, and zero tracked game bytes.

## Pull Requests

Run `make` across all supported versions before opening a pull request so every target still matches identically. Enable the repository commit hook (`git config core.hooksPath .githooks`) so commits follow `type(scope): short sentence`.
