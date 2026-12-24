<!-- SPDX-License-Identifier: MPL-2.0 -->
# NBTFoundry community-apps checks on v0.3.0 (run locally, 2026-12-24)

NBTFoundry/community-apps `tools/check_entries.py --only healthstudio` accepted the entry in [community-submission.md](../community-submission.md) (exit 0; it adds the x86 rule: `git clean`, then `QNX_CPU=x86 make module`). `tools/scan_sources.py` on the published commit:

## Source scan (their output)

### healthstudio: no Fail

[yuanweize/nbt-health-studio@24af7d2eae56](https://github.com/yuanweize/nbt-health-studio/tree/24af7d2eae5628eed49593339037cf7d35cdc982): 206 files scanned, 0 Fail, 6 Warn

| | Rule | Where | Found |
| --- | --- | --- | --- |
| Warn | gateway-port | [src/fonts/healthstudio\_fonts\_jp\_24.c:6484](https://github.com/yuanweize/nbt-health-studio/blob/24af7d2eae5628eed49593339037cf7d35cdc982/src/fonts/healthstudio_fonts_jp_24.c#L6484) |  1 in data-table lines (fonts, images) |
| Warn | system-path | [tests/unit/test\_core.cpp:364](https://github.com/yuanweize/nbt-health-studio/blob/24af7d2eae5628eed49593339037cf7d35cdc982/tests/unit/test_core.cpp#L364) | `/tmp/hs-journal-XXXXXX`  |
| Warn | process | [tests/unit/test\_core.cpp:412](https://github.com/yuanweize/nbt-health-studio/blob/24af7d2eae5628eed49593339037cf7d35cdc982/tests/unit/test_core.cpp#L412) | `system(`  |
| Warn | system-path | [tests/unit/test\_core.cpp:708](https://github.com/yuanweize/nbt-health-studio/blob/24af7d2eae5628eed49593339037cf7d35cdc982/tests/unit/test_core.cpp#L708) | `/tmp/hs-unit-XXXXXX`  |
| Warn | process | [tests/unit/test\_core.cpp:782](https://github.com/yuanweize/nbt-health-studio/blob/24af7d2eae5628eed49593339037cf7d35cdc982/tests/unit/test_core.cpp#L782) | `system(`  |
| Warn | download | [tools/dev.sh:43](https://github.com/yuanweize/nbt-health-studio/blob/24af7d2eae5628eed49593339037cf7d35cdc982/tools/dev.sh#L43) | `git clone`  |

Rules: **download** downloads code or data: curl, wget, git clone, FetchContent; **gateway-port** gateway or in-car service port: HSFZ 6801/6811, DoIP 13400, SOME/IP 30490, the manager's lease 42861; **process** starts a program: system, popen, exec, fork, spawn; **system-path** absolute path outside the app's folders (does it write there?)


**Fail**: the application talks to the car's diagnostic gateway or in-car network itself, so the permissions its owner approves do not cover it (applications reach the car only through NBT Manager's bridges), or it builds an SDK commit that is not on NBTFoundry/sdk's main. A maintainer who has read the code can lift a Fail for that exact commit in `review/scan-overrides.json` on main, then re-run the check. **Warn**: listed for the review; check each against the package's permissions. The scan reads the source; it does not replace reading it.

## Each warning explained
- `gateway-port` in `src/fonts/healthstudio_fonts_jp_24.c`: a number in a generated glyph table, not code.
- `system-path` and `process` in `tests/unit/test_core.cpp`: the unit tests make temporary folders under `/tmp` and remove them with `system("rm -rf …")`; not part of the module.
- `download` in `tools/dev.sh`: `bootstrap` clones NBTFoundry/sdk and manager at the pinned commits; a developer tool, not part of the module.
