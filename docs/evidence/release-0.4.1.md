# v0.4.1 developer-signed pre-release verification

Source: annotated tag `v0.4.1`, commit `76ec2a230ef9e70316ca01ccfb4658302e610089`. No physical vehicle or QNX VM validation of v0.4.1. The preceding v0.4.0 remains the published NBTFoundry community beta; the new community build requires its own CI and maintainer approval.

- Desktop test: 485 core checks, zero failures; 19 integration/policy/package/notice tests passed, including automatic bounded legacy CSV migration and passenger-consent behavior.
- ASan/UBSan: 11 integration launch tests passed; static constructors checked; no sanitizer report. An initial build exposed a conservative GCC format-truncation warning in the two companion system-key buffers; increased their capacity without changing key values, re-tagged the **unpublished local** candidate and re-ran all gates.
- Both classic NBT x86 and NBT EVO ARMv7 module ABI 1.1 checks passed; both linked with no undefined symbols and embed version `0.4.1 (v0.4.1)`.
- Both developer-signed packages verified with the committed developer public key. Version 0.4.1; sequence 5. Manifest access privileges unchanged from 0.4.0.
- UI unchanged; existing screenshots and videos are intentionally labelled 0.4.0 and older. Seven runtime languages, eleven documentation languages, no unsupported language claim.
- Community signing uses separate NBTFoundry keys and source-defined SemVer sequence (0.4.0 = 4000; 0.4.1 = 4001). Do not use the developer sequence-5 package to upgrade the community package; wait for its signed update. Do not remove the app just to upgrade because this deletes its data.

## SHA256SUMS (developer-signed packages)

```text
7bd75256b889260065c73bec01b921275fb50b8c7a81a425ef30832218ba9912  healthstudio-0.4.1-x86.nbt
2a630ff2d341a94196cfe539ce2b3965c38a95a3bba302c29b6b2a1295cfe85a  healthstudio-0.4.1.nbt
```
