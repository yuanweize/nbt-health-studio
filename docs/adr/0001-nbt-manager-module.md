<!-- SPDX-License-Identifier: MPL-2.0 -->
# 0001: An NBT Manager module on the NBT App SDK

Date: 2026-12-24 · Status: Accepted

## Context
The owner's car is a 2013 F11 530d with HU_NBT (iDrive 4, x86, QNX 6.5). NBTFoundry's NBT Manager runs third-party applications on NBT and NBT EVO, supervises them (health check, heartbeat, stop), signs and verifies packages, and offers bridges for car data, diagnostics, files and a phone page. Classic NBT support is in early testing.

## Decision
Health Studio is an NBT Manager application in the **module** form (an `ET_DYN` payload loaded by `nbt-runner`, bridge 1.26), built with the open NBT toolchain, one source tree for ARMv7 (NBT EVO) and x86 (NBT). No BMW firmware is modified, no plugin of our own, no SSH tooling.

## Consequences
- Every car access is mediated and policy-checked by NBT Manager; installation, update, removal and rollback are the manager's.
- Diagnostics in a module need the bridge 1.26 runner (recent NBT Manager); older managers degrade to car data only.
- No sockets, processes or file access outside the data folder: no direct HSFZ, no network features.

## Alternatives
- *Native program* (bridge 1.5, own process): more freedom (sockets), but needs the car's libraries and more risk; not needed.
- *iDrive plugin / firmware patch*: rejected (risk, BMW code, not maintainable).
- *External dongle app on the phone*: possible later as an optional source, never a requirement.
