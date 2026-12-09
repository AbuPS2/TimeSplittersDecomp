# TimeSplitters decompilation.
#
# make setup          makes roms/SLUS_200.90 from your own dump (a CHD, a disc image or the program itself).
# make split          writes asm/ for every object of versions/us/units.tsv, build/us/link.ld and build/us/units.mk.
# make                (the same as make check) builds the program from the objects and checks its SHA256.
# make check CHECK=tree
#                     checks only the committed tree: every unit stands, no game byte is tracked.
# make report         writes progress.json, docs/overview-us.svg, docs/map-us.json and the README block.
# make toolchain      downloads the EE compiler into toolchain/ (needed once a unit holds C).
# local.mk (machine-local) names the tools: AS, LD, OBJDUMP, CC, PYTHON.
SHELL := /bin/sh
.SUFFIXES:
.DELETE_ON_ERROR:
.DEFAULT_GOAL := check
Q = $(if $(filter 1,$(V)),,@)
CHECK ?= build
-include local.mk
VERSION ?= us
PYTHON ?= python3 -I
# make's own defaults (as, ld, cc) name the host tools, so a default is replaced.
AS := $(if $(filter default,$(origin AS)),mips-linux-gnu-as,$(AS))
LD := $(if $(filter default,$(origin LD)),mips-linux-gnu-ld,$(LD))
CC := $(if $(filter default,$(origin CC)),wine toolchain/ee-gcc/bin/ee-gcc.exe,$(CC))
OBJDUMP ?= mips-linux-gnu-objdump
export OBJDUMP AS
export WINEDEBUG ?= -all
ASFLAGS := -EL -march=r5900 -mabi=eabi -mno-pdr -G0 --no-pad-sections
CFLAGS := -O2 -G8
CASFLAGS := -EL -march=mips4 -mabi=eabi -mgp64 -mno-pdr -G8 --no-pad-sections
LDFLAGS := -EL -m elf32ltsmip -e 0x200008
SHA := $(shell $(PYTHON) -c 'import tomllib;print(tomllib.load(open("config.toml","rb"))["version"]["$(VERSION)"]["sha256"])')
B := build/$(VERSION)

ifeq ($(CHECK),tree)
check:
	$(Q)$(PYTHON) tools/check_tree.py .
	$(Q)$(PYTHON) tools/test_tree.py .
	$(Q)$(PYTHON) tools/test_check_tree.py
	$(Q)$(PYTHON) tools/test_split.py
else
check: $(B)/SLUS_200.90
	$(Q)echo "$(VERSION): the built program has sha256 $(SHA)"
endif

.PHONY: check setup split report toolchain clean

setup:
	$(Q)$(PYTHON) tools/setup.py .

roms/SLUS_200.90:
	$(Q)$(PYTHON) tools/setup.py .

$(B)/units.mk: $(shell find src -type f) roms/SLUS_200.90 tools/split.py tools/elf.py versions/$(VERSION)/units.tsv versions/$(VERSION)/symbol_addrs.txt
	$(Q)$(PYTHON) tools/split.py . $(VERSION)

split:
	$(Q)$(PYTHON) tools/split.py . $(VERSION)

-include $(B)/units.mk

FN_ASM := $(wildcard asm/fn/*.s)
DATA_ASM := $(wildcard asm/data/*/*/*.s asm/data/*/*/*/*.s)

$(B)/obj/%.o: asm/%.s
	$(Q)mkdir -p $(dir $@)
	$(Q)$(AS) $(ASFLAGS) $< -o $@

define C_RULE
$(1): src/$(basename $(patsubst $(B)/obj/%,%,$(basename $(1)))) tools/cc.py $(FN_ASM) $(DATA_ASM)
	$$(Q)mkdir -p $$(dir $$@)
	$$(Q)$$(PYTHON) tools/cc.py $$@ $$< -- $$(CC) $$(CFLAGS) -- $$(AS) $$(CASFLAGS)
endef
$(foreach o,$(C_OBJS),$(eval $(call C_RULE,$(o))))

$(B)/link.elf: $(UNITS) $(B)/link.ld
	$(Q)$(LD) $(LDFLAGS) -T $(B)/link.ld -o $@ 2>/dev/null

$(B)/SLUS_200.90: $(B)/link.elf tools/pack.py roms/SLUS_200.90
	$(Q)$(PYTHON) tools/pack.py roms/SLUS_200.90 $(B)/link.elf $@ $(SHA)

report: $(B)/SLUS_200.90
	$(Q)$(PYTHON) tools/report.py . $(VERSION)

toolchain:
	$(Q)$(PYTHON) tools/toolchain.py .

clean:
	$(Q)$(RM) -r build asm
