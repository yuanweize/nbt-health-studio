<!-- SPDX-License-Identifier: MPL-2.0 -->
# Security policy

Health Studio runs inside a car. Please report anything that could affect the car, its owner's data or the head unit **privately**:

- Use GitHub's *Report a vulnerability* (private security advisory) on this repository once it is public, or contact the maintainers privately before that.
- Do not open a public issue for: a way to send a writing, clearing or actuating diagnostic request; a way to bypass the parked-only gates; leaking data off the head unit; a crash reachable from a definition file or car data; a signing or packaging weakness.

Include the version, the head unit and its software build, and minimal steps. Never include your VIN, keys or full car logs.

Scope notes:

- NBT Manager, its runner and its signing are NBTFoundry's: report those to [NBTFoundry/manager](https://github.com/NBTFoundry/manager/security).
- Health Studio never needs network access and declares none; the phone page goes through NBT Manager's companion bridge only.
- Private signing keys never belong in the repository; `.gitignore` refuses `*.pem` except `release/developer-public.pem`.

Supported versions: the latest release.
