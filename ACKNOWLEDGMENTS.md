<!-- SPDX-License-Identifier: MPL-2.0 -->
# Acknowledgments

Health Studio stands on the work of others. Thank you.

## NBTFoundry

[NBTFoundry](https://github.com/NBTFoundry) and its maintainer Fabien Poussin made applications on BMW's NBT and NBT EVO head units possible at all: [NBT Manager](https://github.com/NBTFoundry/manager) (install, supervision, the car-data, diagnostics, files and companion bridges), the [NBT App SDK](https://github.com/NBTFoundry/sdk) (lifecycle, UI kit on LVGL, CPU frames for the classic NBT), the free [toolchain](https://github.com/NBTFoundry/toolchains), the [template](https://github.com/NBTFoundry/template) this repository started from, and the [simulator](https://github.com/NBTFoundry/simulator). The manager's documentation (`docs/engine-diagnostics.md`, `docs/original-nbt.md`, `docs/car-data-properties.tsv`, `docs/diag-bridge.md`) is the factual basis of this application's data access.

[nf-gauges](https://github.com/NBTFoundry/nf-gauges) (MPL-2.0) documented which manufacturer identifiers several BMW diesel computers (including the N57's DDE 7.3) and the 8HP gearbox answer, with their scalings, and the definition-file format Health Studio reads too. Those facts are re-entered and credited in `src/core/defs.cpp` and `src/car/diag_worker.cpp`; no code was copied.

Owners who reported their cars in NBTFoundry's compatibility threads and issues (notably nf-gauges issue 5) are the reason any of those facts are known.

## Libraries and assets

- [LVGL](https://lvgl.io) (MIT): every pixel on the screen.
- [Montserrat](https://github.com/JulietaUla/Montserrat) and [Noto Sans CJK](https://github.com/notofonts/noto-cjk) (SIL OFL 1.1): the type.
- [picolibc](https://github.com/picolibc/picolibc), LLVM's libc++ and compiler-rt: the head-unit runtime through the NBT toolchain.
- Full notices: [legal/NOTICE.txt](legal/NOTICE.txt).

## Reference project

[bmw-cic-sport-data](https://github.com/wangshihao0726-lang/bmw-cic-sport-data) shows a similar idea on the older CIC head unit. Its licence (MITNC-NC-1.0) forbids commercial use and excludes AI developers, including the developer of the assistant that wrote much of this code, from any grant. So **none of its code, assets, documentation or data was read or used**. Health Studio was designed independently from its owner's feature list and the MPL-2.0 NBTFoundry interfaces above. The project is named here only to credit the idea and to be transparent about that boundary.

## Standards

SAE J1979 / ISO 15031-5 (standard OBD values and their public formulas), SAE J2012 (structure of OBD fault codes) and ISO 14229 (UDS services and the DTC status byte). No standard text is reproduced.

## Not BMW

BMW, iDrive, NBT, MINI and the names of BMW control units are trademarks or designations of BMW AG, used only to describe compatibility. Health Studio is not a BMW product and is not endorsed by BMW AG or NBTFoundry.
