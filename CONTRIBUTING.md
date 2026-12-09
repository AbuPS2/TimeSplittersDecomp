# Contributing to TimeSplitters

## Build

You need GNU Make, python3 and the MIPS binutils (`mips-linux-gnu-as`, `-ld`, `-objdump`). A CHD also needs
`chdman`.

Put your own dump in `roms/`: `SLUS_200.90` itself, a disc image (`.cue` and `.bin`, or `.iso`) or a `.chd`.

```sh
make
```

`make` (the same as `make check`) makes `roms/SLUS_200.90` from the dump the first time (`make setup` does it
again), writes `asm/` for every unit (`make split`), assembles and links the units, and verifies the SHA256 of the
program. The C compiler is downloaded into `toolchain/` by `make toolchain` and checked against its pinned SHA-256
hash. Tool commands default to conventional names; put other paths in `local.mk`.

`make check CHECK=tree` needs no dump. It checks that every file of `versions/us/units.tsv` stands in `src/`, that no
two units claim one address and that no game byte is tracked.

## Pull requests

Run `make` before opening a pull request; the program must still match.
