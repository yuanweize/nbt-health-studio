<!-- SPDX-License-Identifier: MPL-2.0 -->
<p align="center"><img src="../../release/icon.png" alt="" width="96"></p>

# NBT Health Studio — Deutsch

[English](../../README.md) · [简体中文](../../README.zh-CN.md) · [Deutsch](de.md) · [Français](fr.md) · [Italiano](it.md) · [Español](es.md) · [日本語](ja.md) · [Čeština](cs.md) · [Português](pt.md) · [한국어](ko.md) · [Polski](pl.md) · [Русский](ru.md) · [繁體中文](zh-TW.md)

NBT Health Studio ist eine unabhängige Open-Source-Anwendung (MPL-2.0) für NBT Manager. Sie zeigt Fahrzeugzustand, Messwerte, Verläufe, Batterie und Diesel-Abgasnachbehandlung sowie den Fehlerspeicher auf dem iDrive-Bildschirm. Die Diagnose ist ausschließlich lesend; Detailansichten und Fehlerabfragen sind nur im Stand verfügbar. Es werden nur Daten dargestellt, die der Fahrzeugdatenquelle tatsächlich vorliegen.

Die Oberfläche unterstützt Deutsch. Diese Übersetzung und die deutschen UI-Texte sind Entwürfe; Hinweise von Muttersprachlern sind willkommen.

> Installation auf eigene Gefahr: Änderungen an der Headunit können sie unbrauchbar machen. v0.3.0 wurde für klassisches NBT (x86) und NBT EVO (ARMv7) gebaut und am Desktop mit simulierten Fahrzeugdaten geprüft. Noch keine Prüfung im QNX-VM oder am realen Fahrzeug.


Vollständige lokalisierte Dokumentation für v0.3.0; englische und chinesische Fassungen bleiben die gepflegten Referenzen. Kein BMW-Produkt, keine Verbindung zu oder Empfehlung durch BMW AG oder NBTFoundry. BMW, iDrive und NBT sind Marken der BMW AG.

[Download (Vorabversion)](https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1) · [Sprachübersicht](README.md)

> v0.4.0: neue Sport-Instrumente und freiwillige Nur-Lese-Entwicklerdiagnose für Beifahrer. Aktivierung im Stand; keine zusätzlichen Diagnoseabfragen. Die folgende Galerie und das Video stammen weiterhin aus v0.3.0.
> v0.4.1: behält die letzten 256 gültigen Einträge je Zusammenfassungs-CSV; ältere Einträge werden bei der Migration entfernt. Oberfläche und Berechtigungen bleiben unverändert.
> [Developer pre-release v0.4.1](https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.4.1) · [NBTFoundry community beta v0.4.1](https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1) · [Installation / 安装](../user-guide.md)

> [v0.4.0](https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.4.0) · [SDK screenshots](../screens/v0.4.0/de/essential-motorway.png) · [EN/ZH release details](../../README.md#whats-new-in-v040)

[▶ v0.4.0 demo — English / 简体中文](https://github.com/yuanweize/nbt-health-studio/issues/1#issuecomment-8042517871)

## Demo und Bildergalerie

Aufzeichnung der tatsächlichen Desktop-Anwendung (Englisch, 2:16), simulierte Daten, kein Fahrzeugtest. Die folgenden Screenshots zeigen die englische Oberfläche, nicht Konzeptgrafiken; chinesische Bilder sind im chinesischen README verfügbar. Detailansichten sind nur im Stand nutzbar.

https://github.com/user-attachments/assets/3b640143-1fd9-45dc-8e45-911816c11bd5

[English MP4](https://github.com/yuanweize/nbt-health-studio/releases/download/v0.3.0/healthstudio-0.3.0-demo-en.mp4) · [中文 MP4](https://github.com/yuanweize/nbt-health-studio/releases/download/v0.3.0/healthstudio-0.3.0-demo-zh.mp4) · [EN/ZH](https://github.com/yuanweize/nbt-health-studio/issues/1)

![NBT Health Studio](../screens/en/overview.png)

| **Übersicht mit Abdeckung** | **Übersicht mit Befunden** |
| --- | --- |
| ![Übersicht mit Abdeckung](../screens/en/overview-standard.png) | ![Übersicht mit Befunden](../screens/en/overview-warning.png) |
| **Batterie und Laden** | **Diesel-Abgasnachbehandlung** |
| ![Batterie und Laden](../screens/en/battery.png) | ![Diesel-Abgasnachbehandlung](../screens/en/diesel.png) |
| **Partikelfilter-Regeneration** | **Systemübersicht** |
| ![Partikelfilter-Regeneration](../screens/en/essential-regen.png) | ![Systemübersicht](../screens/en/systems-standard.png) |
| **Erweiterte Dieselwerte** | **Verläufe und Richtwerte** |
| ![Erweiterte Dieselwerte](../screens/en/advanced-diesel-regen.png) | ![Verläufe und Richtwerte](../screens/en/trends.png) |
| **Fehlererklärung** | **Datenquellen und Profil** |
| ![Fehlererklärung](../screens/en/faults-explain.png) | ![Datenquellen und Profil](../screens/en/sources.png) |
| **Veraltete Daten** | **Sperre während der Fahrt** |
| ![Veraltete Daten](../screens/en/essential-stale.png) | ![Sperre während der Fahrt](../screens/en/locked-while-moving.png) |

[简体中文](../../README.zh-CN.md) · [GL](../screens/desktop-app-gl.png) · [NBT CPU](../screens/desktop-app-cpu-frames.png)

## Funktionen

- **Übersicht:** Gesundheitsurteil mit Abdeckung (z. B. 10/12), zwölf Systeme: Motor, Luft/Ladedruck, Kraftstoff, Kühlung, Schmierung, Abgas/DPF, SCR/AdBlue, Elektrik, Antriebsstrang, Fahrwerk, Klima und Fahrzeug. Farben, Formen und Status unterscheiden geprüft, teilweise geprüft, veraltet, keine Daten, nicht überwacht und Befunde. Fehlende Schlüsselwerte werden nie als geprüft dargestellt.
- **Essential:** gut ablesbarer Drehzahlmesser mit Rotbereich, Gang, Geschwindigkeit, Kühlmittel, Öl, Spannung und Kraftstoff. Kennzeichnung bei DPF-Regeneration.
- **Advanced:** acht Werte mit Kurven, Min/Max der Sitzung und Richtwerten; fünf Gruppen (Motor, Diesel, Thermik, Elektrik, SCR). Drücken wechselt die Gruppe.
- **Batterie und Laden** (Stand): Ladezustand, Gesundheitszustand, Ladung (gemessen per Stromsensor oder aus Spannung geschätzt), Strom, Temperatur, Generatorlast, Mindestspannung und Zehn-Minuten-Kurve.
- **Diesel** (Stand): DPF-Beladung aus DDE oder geschätzt anhand des üblichen Regenerationsintervalls; Regenerationen mit Nachweis (Zähler, Flag oder Temperatur); SCR-Tank, Reichweite, Temperatur, Druck und NOx-Reduktion, sofern verfügbar.
- **Systeme:** Flussschema von Ansaugluft über Turbo, Motor, DPF und SCR sowie Kraftstoff-, Kühl-, Batterie-, Öl-, Getriebe- und Fahrwerkskomponenten; kein Fahrzeugbauplan. Detailpanel mit Nachweis der Ausstattung.
- **Verläufe und Expert:** zehn Minuten, Lücken bei veralteten Daten, Richtwertlinien, Fünf-Minuten-Trend. Expert (Stand) zeigt Einheit, Qualität (live/berechnet/veraltet/nicht verfügbar/nicht unterstützt/Wiedergabe), Alter, genauen Pfad (z. B. `UDS 22 F405 · DME/DDE 12`) und Statistik.
- **Fehlerspeicher** (Stand): OBD 03/07 und sieben Steuergeräte (UDS 19 02), Erklärung, Status, betroffenes System und Prüfrichtung, keine Teiletausch-Empfehlung. Niemals löschen.
- **Fahrt, Historie, Wartung:** Fahrten, Sitzungen, Regenerationen, eigene Ölservice- und Bremsflüssigkeitsmarkierungen (kein BMW CBS). Offline-QR, Markdown-Bericht, `tools/hs_report.py` für HTML mit Diagrammen.
- **Datenquellen und Profile:** `auto` ohne Annahmen, `f1x-n57` (F10/F11 N57), `f11-n57-scr` (F11 530d xDrive mit SCR laut Werkstattgerät). Erkennung fügt Nachweise hinzu. Companion am Telefon: Abdeckung, alle Werte samt Qualität/Trend, Diesel, Batterie, Fehlersuche, Fahrten, Sitzungen, Profil; lokal.
- Sieben UI-Sprachen, BMW/MINI/Supra-Themen, metrische und imperiale Einheiten, bar/kPa/psi, Tag/Nacht.

## Datenquellen

- CDS über `car-data`: 13 Namen, Drehzahl, Kühlmittel/Öl, Drehmoment, Geschwindigkeit, Gang, Kilometerstand, Feststellbremse, Batterie, Kraftstoff/Reichweite, Außentemperatur, TPMS, Motorinfo. Keine VIN/Position; Formate auf klassischem NBT noch nicht verifiziert.
- `diag`: UDS `22 F4xx` oder OBD 01 für Last, Ladedruck (MAP−baro), Sollwert, MAF, Raildruck, Verbrauch, EGT, DPF-Druck/Temperatur, Spannung, MIL. Nur per Unterstützungs-Bitmap freigegebene Werte.
- Hersteller-`22`: DPF-Regenerationsabstände und Eintrittstemperatur, Ladedruckziel (DDE 7.x/N57), 8HP-Öltemperatur. Experimentell nach nf-gauges; einmal versucht, bei Ablehnung nicht erneut. SCR PID `85`/`9B`: nur Füllstandsbyte bei Unterstützung.
- CSV über `files`: zusätzliche SCR-, IBS- und DPF-Werte. `examples/definitions/scr-ibs-template.csv` enthält Platzhalter; Kennungen müssen geprüft sein.
- Fehlerspeicher: UDS `19 02 0D` und OBD `03`/`07` für DME/DDE 12, EGS 18, VTG 19, DSC 29, CAS/FEM 40, KOMBI 60, IHKA 78. Nur Stand; BMW-Originaltexte nicht enthalten.

[Datenquellen](../data-catalog.md)

## Kompatibilität und Nachweise

D = Desktop mit Simulation, B = Target-Build, SDK `check_module.py`, Signatur und `nbt-verify`; V = QNX-VM/NBTFoundry-Simulator (lizenzierte QNX SDP 6.5, für Simulator zusätzlich x86-64 Linux und eigene Firmware), C = Fahrzeug. Der NBTFoundry-Maintainer bestätigte Installation, Start, Darstellung und Beenden der Community-Version v0.4.1 im Simulator auf NBT, NBT EVO und EntryNav2 (V, extern bestätigt). Ein Fahrzeugtest (C) fehlt weiterhin. DDE/SCR/IBS und CDS sind simuliert, Fehlerparser und Decoder getestet; SCR/IBS benötigen ggf. CSV. Companion baut, nicht auf gekoppeltem Telefon getestet (Manager ≥0.8.0). Keine Split-Screen-/iDrive-Statusleiste auf NBT: Manager-Statuszeile. Diagnose benötigt Bridge 1.26 runner und Route (ENET/Gateway oder MOST). 485 Unit-Checks, 19 Start-/Policy-/Pakettests lokal; CI eingerichtet, nicht gelaufen. Unbekannte Geschwindigkeit gilt nicht als Stand.

| Head unit | Package | D | B | V | C |
| --- | --- | --- | --- | --- | --- |
| NBT / iDrive 4 / x86 (`NBT_…`) | `healthstudio-0.4.1-x86.nbt` | ✅ CPU | ✅ | V (external) | — |
| NBT EVO / iDrive 6 / ARMv7 (`NBTevo_…`) | `healthstudio-0.4.1.nbt` | ✅ | ✅ | V (external) | — |
| EntryNav2 | — | — | — | V (external) | — |

[Kompatibilität und Nachweise](../compatibility.md) · [Evidence](../evidence/) · [Car validation](../car-validation.md)

## Schnellstart (Desktop, ohne Fahrzeug)

```sh
git clone https://github.com/yuanweize/nbt-health-studio && cd nbt-health-studio
tools/dev.sh bootstrap
tools/dev.sh image
tools/dev.sh test
tools/dev.sh shots
tools/dev.sh run demo-parked
tools/dev.sh demo
```

Bootstrap lädt festgelegte SDK/Manager-Commits und Toolchain, Image Docker für macOS/Windows. Test umfasst 485 Unit-Checks und 19 Start-/Policy-/Pakettests; shots erzeugt Screenshots, run startet X11/XQuartz, demo erzeugt EN/ZH-Videos. Pfeile = Kippen, Enter = Drücken, Backspace = BACK, Tab = OPTION, Esc = Ende. Quelle `NBT_SETTING_SOURCE`: zusätzlich `demo-nodata`, `demo-stale`, `demo-cardata`; `demo-std` simuliert klassisches NBT ohne Definitionen. Wiedergabe: `NBT_HS_REPLAY=path/to/session-0001.csv` bei `demo`. Bericht: `python3 tools/hs_report.py <folder> -o report.html`.

## Installation auf der Headunit

NBT Manager muss installiert sein ([Anleitung](https://nbtfoundry.github.io/install.html)) und Apps müssen zugelassen sein. **Nur im Stand installieren.** Regulär die Community-signierte Beta v0.4.1 im Apps-Tab der Telefon-App installieren; kein Entwickler-Schlüssel nötig. Nur für den separat signierten Entwickler-Build das passende Paket, SHA256SUMS und developer-public.pem herunterladen, Hash prüfen und den Schlüssel im Manager unter Car › Manage › Developer keys › Pick a key file hinzufügen; identischen Fingerabdruck am Fahrzeug bestätigen. App Manager (NBT: MENU › Multimedia › App Manager) öffnen, .nbt vom Telefon senden und am Bildschirm bestätigen. Manager führt die Integritätsprüfung durch, dann App starten.

```sh
shasum -a 256 -c SHA256SUMS --ignore-missing
tools/dev.sh modules && tools/dev.sh package ~/.nbt/your-key.pem
```

**Signaturkanäle nicht mischen.** Community v0.4.1 hat Sequenz 4001, der Entwickler-Build Sequenz 5. Community-Versionen über Apps aktualisieren, nicht mit Entwicklerpaketen. Entfernen löscht lokale Daten. Für ein Rollback den gleichen Signaturkanal und Manager 0.55.0 oder neuer verwenden; ältere Manager können ältere Pakete ablehnen.

## Einstellungen

Im Manager auf dem Telefon ändern; meist sofort, Datenquelle beim Neustart. `cardata` sendet keinerlei Diagnoseabfragen. `auto` nutzt CDS und Diagnose; beim Fahren sind Abfragen begrenzt.

| Einstellungen | Optionen |
| --- | --- |
| `source` | `auto`, `cardata`, `demo`, `demo-parked`, `demo-std`, `demo-warning` |
| profile | `auto`, `f1x-n57`, `f11-n57-scr` |
| units / boost | metric / imperial; bar/kPa/psi |
| start / set | overview/essential/advanced; engine/diesel/thermal/electrical/scr |
| display | auto/day/night |
| diagnosis | gentle 2/s → 1/s; normal 4/s → 2/s |
| maintenance / history / manufacturer values / debug log | oil-service km; history; manufacturer values; debug log |

## Datenschutz und Sicherheit

Lokal im privaten App-Ordner, keine VIN, Position, Konten oder Cloud. Nur `read` und `codes`, niemals `clear`, `control` oder `drive`. Nur `22`, `01`, `03`, `07`, `19`; Tests erzwingen diese Grenzen. Weniger Anfragen während der Fahrt, Rückzug bei anderem Tester. Keine OEM-Sicherheits- oder Wartungsfreigabe.

[Datenschutz und Sicherheit](../safety.md) · [Privacy](../privacy.md) · [Disclaimer](../../DISCLAIMER.md)

## FAQ

**Zusätzliche Hardware?** CDS nicht; DME-Antwort ohne ENET hängt vom MOST-Tunnel ab. **Nicht auf diesem Fahrzeug?** ECU meldet fehlende Unterstützung. **Expert gesperrt?** Fahrzeug bewegt sich oder Geschwindigkeit unbekannt. **Fehler löschen?** Nein. **Ersatz für ISTA/Werkstatt?** Nein, generische Richtwerte, Fahrzeugwarnungen beachten. **Firmware-Update?** Vor BMW-Update Manager entfernen und danach neu installieren.

## Dokumentation und Mitwirkung

[Architecture](../architecture.md) · [ADR](../adr/) · [Data catalog](../data-catalog.md) · [Compatibility](../compatibility.md) · [Car validation](../car-validation.md) · [Development](../development.md) · [Release](../release.md) · [Community submission](../community-submission.md) · [Engineering log](../engineering-log.md) · [Agent guide](../agent-guide.md) · [User guide](../user-guide.md)

[CHANGELOG](../../CHANGELOG.md) · [ROADMAP](../../ROADMAP.md) · [CONTRIBUTING](../../CONTRIBUTING.md) · [SECURITY](../../SECURITY.md) · [ACKNOWLEDGMENTS](../../ACKNOWLEDGMENTS.md) · [AGENTS](../../AGENTS.md)

## Lizenz

Copyright (c) 2026 NBT Health Studio contributors. Mozilla Public License 2.0. Teile aus NBTFoundry/template (MPL-2.0); LVGL (MIT), Montserrat/Noto Sans CJK (OFL-1.1), picolibc (BSD), NBT App SDK (MPL-2.0) und andere behalten ihre Lizenzen. Muttersprachliche Korrekturen und Beiträge willkommen.

[LICENSE](../../LICENSE) · [NOTICE](../../legal/NOTICE.txt) · [NBTFoundry/template](https://github.com/NBTFoundry/template) · [ACKNOWLEDGMENTS](../../ACKNOWLEDGMENTS.md)
