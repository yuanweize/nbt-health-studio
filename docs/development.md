<!-- SPDX-License-Identifier: MPL-2.0 -->
# Development

## Layout
```
src/core/   data core, C++11, no SDK (catalog, store, OBD/CDS/DTC decoders, health, trip, journal, demo)
src/car/    NBT Manager bridges: car data reader, diagnostics worker (thread)
src/ui/     look, screens (Surface views + kit pages), phone page
src/main.cpp, src/shot.cpp (screenshot tool), src/text.* and src/fonts/ (generated)
text/       catalogs in thirteen languages (0.5.0 candidate) (source of src/text.*)
tests/      unit/ (core), test_healthstudio.py (launch, policy, safety, package, notice), ubsan.supp
tools/      dev.sh, docker/, make_notice.py, gen_catalog.py, ppm_to_png.py, make_icon.py
release/    package.args, sdk.ref, manager.ref, developer-public.pem, icon
docs/       this documentation; screens/ (generated pictures); evidence/ (test logs per release)
examples/   definition file samples (synthetic)
```

## Toolchain
- Desktop: Linux with gcc, X11/EGL/GLES dev files, Xvfb, Python 3 (Pillow, fontTools for `make text`), fonts-noto-cjk, openssl, zstd, libssl/zlib dev (for the manager's `nbt-verify`). On macOS/Windows: Docker, `tools/dev.sh image` (Debian trixie, `tools/docker/Dockerfile`).
- Head unit: GNU make ≥ 4.3 (macOS: `brew install make`), Python 3, the NBT toolchain pinned by the SDK (`make -C .deps/sdk toolchain`, SHA-256 checked). Hosts: Linux x86-64, macOS arm64, Windows x86-64.
- Pins: `release/sdk.ref` (NBTFoundry/sdk), `release/manager.ref` (NBTFoundry/manager). `tools/dev.sh bootstrap` checks them out in `.deps/` (git-ignored).

## Everyday commands
| Task | Command |
| --- | --- |
| Core tests only (seconds, any compiler) | `make unit` |
| Desktop build + all tests | `tools/dev.sh test` |
| Sanitizers + static constructors | `tools/dev.sh asan` |
| Pictures for docs | `tools/dev.sh shots` |
| Real app captured under Xvfb (GL and CPU paths) | `tools/dev.sh preview` |
| Interactive window | `tools/dev.sh run demo-parked` |
| Both head-unit modules | `tools/dev.sh modules` |
| Signed packages + checksums | `tools/dev.sh package ~/.nbt/key.pem` |
| Verify packages | `tools/dev.sh verify` |
| Texts/fonts after editing `text/` | `make text` (in the Docker image) |
| Catalog doc after editing signals | `python3 tools/gen_catalog.py` |
| Notices after a dependency change | `make notice` |

## QNX VM
`make vm-test` boots QNX 6.5 SP1 under QEMU with the module in `nbt-runner`. It needs a QNX SDP 6.5 SP1 (licensed, not redistributable; `QNX_ENV`, `QNX_SCREEN_LIBDIR`), not available here, so level **V** is open. NBTFoundry's simulator likewise needs your own firmware or PSdZData.

## Debugging
- `debug_log=on` setting (or `NBT_SETTING_DEBUG_LOG=on`): diagnostics and car-data lines.
- `NBT_VIDEO_CPU=1` on the desktop: the classic NBT's CPU presentation path.
- Logs on the car: NBT Manager's log (phone app › More › Report a problem) carries the app's lines.
