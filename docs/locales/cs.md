<!-- SPDX-License-Identifier: MPL-2.0 -->
<p align="center"><img src="../../release/icon.png" alt="" width="96"></p>

# NBT Health Studio — Čeština

[English](../../README.md) · [简体中文](../../README.zh-CN.md) · [Deutsch](de.md) · [Français](fr.md) · [Italiano](it.md) · [Español](es.md) · [日本語](ja.md) · [Čeština](cs.md) · [Português](pt.md) · [한국어](ko.md) · [Polski](pl.md) · [Русский](ru.md) · [繁體中文](zh-TW.md)

NBT Health Studio je nezávislá open-source aplikace (MPL-2.0) pro NBT Manager. Na obrazovce iDrive zobrazuje stav vozidla, naměřené hodnoty, jejich vývoj, akumulátor, následnou úpravu výfukových plynů vznětového motoru a paměť závad. Diagnostika je pouze pro čtení; podrobné obrazovky a čtení závad jsou dostupné pouze při zaparkovaném vozidle. Zobrazují se jen údaje skutečně poskytované zdroji vozidla.

Tento průvodce je česky. Čeština je v nevydané vývojové verzi 0.5.0 dostupná s NBT Managerem 0.56.0 nebo novějším; vydané verze 0.4.x mají sedm jazyků.

> Instalace je na vlastní nebezpečí: úprava hlavní jednotky může způsobit její nefunkčnost. Verze 0.3.0 byla sestavena pro klasické NBT (x86) a NBT EVO (ARMv7) a ověřena na počítači se simulovanými daty. Test ve virtuálním stroji QNX ani v reálném vozidle zatím neproběhl.


Úplná česká dokumentace k v0.3.0 k jazykové revizi. **České UI není ve vydané v0.4.x; je v kandidátu v0.5.0**; všech sedm jazyků aplikace je uvedeno v přehledu. Anglické a zjednodušené čínské README jsou udržované referenční verze. Nejde o výrobek BMW ani o aplikaci schválenou BMW AG či NBTFoundry. BMW, iDrive a NBT jsou ochranné známky BMW AG.

[Stáhnout (předběžná verze)](https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1) · [Jazykový přehled](README.md)

> v0.4.0: nový sportovní přístrojový panel a volitelná diagnostika pro spolujezdce pouze pro čtení, aktivovaná při stání. Bez dalších diagnostických požadavků. Galerie a video níže zůstávají z v0.3.0.
> v0.4.1: udržuje posledních 256 platných záznamů v každém ze tří souhrnných CSV; starší záznamy se při migraci odstraní. Rozhraní a oprávnění zůstávají beze změny.
> [Developer pre-release v0.4.1](https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.4.1) · [NBTFoundry community beta v0.4.1](https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1) · [Installation / 安装](../user-guide.md)

> [v0.4.0](https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.4.0) · [SDK screenshots](../screens/v0.4.0/en/essential-motorway.png) · [EN/ZH release details](../../README.md#whats-new-in-v040)

[▶ v0.4.0 demo — English / 简体中文](https://github.com/yuanweize/nbt-health-studio/issues/1#issuecomment-8042517871)

## Video a galerie

Záznam skutečné desktopové aplikace v angličtině (2:16), se simulovanými daty; nejde o zkoušku ve voze. Níže jsou skutečné anglické snímky, nikoli návrhy. Čínské snímky jsou v čínském README. Podrobné obrazovky jsou dostupné pouze při zaparkovaném vozidle.

https://github.com/user-attachments/assets/3b640143-1fd9-45dc-8e45-911816c11bd5

[English MP4](https://github.com/yuanweize/nbt-health-studio/releases/download/v0.3.0/healthstudio-0.3.0-demo-en.mp4) · [中文 MP4](https://github.com/yuanweize/nbt-health-studio/releases/download/v0.3.0/healthstudio-0.3.0-demo-zh.mp4) · [EN/ZH](https://github.com/yuanweize/nbt-health-studio/issues/1)

![NBT Health Studio](../screens/en/overview.png)

| **Přehled a pokrytí** | **Přehled se zjištěními** |
| --- | --- |
| ![Přehled a pokrytí](../screens/en/overview-standard.png) | ![Přehled se zjištěními](../screens/en/overview-warning.png) |
| **Akumulátor a nabíjení** | **Úprava výfukových plynů** |
| ![Akumulátor a nabíjení](../screens/en/battery.png) | ![Úprava výfukových plynů](../screens/en/diesel.png) |
| **Regenerace DPF** | **Systémy** |
| ![Regenerace DPF](../screens/en/essential-regen.png) | ![Systémy](../screens/en/systems-standard.png) |
| **Pokročilé hodnoty dieselu** | **Průběhy a orientační meze** |
| ![Pokročilé hodnoty dieselu](../screens/en/advanced-diesel-regen.png) | ![Průběhy a orientační meze](../screens/en/trends.png) |
| **Vysvětlení závady** | **Zdroje a profil** |
| ![Vysvětlení závady](../screens/en/faults-explain.png) | ![Zdroje a profil](../screens/en/sources.png) |
| **Zastaralá data** | **Blokace za jízdy** |
| ![Zastaralá data](../screens/en/essential-stale.png) | ![Blokace za jízdy](../screens/en/locked-while-moving.png) |

[简体中文](../../README.zh-CN.md) · [GL](../screens/desktop-app-gl.png) · [NBT CPU](../screens/desktop-app-cpu-frames.png)

## Funkce

- **Přehled:** výsledek se skutečným pokrytím (např. 10/12), dvanáct systémů: motor, vzduch/přeplňování, palivo, chlazení, mazání, výfuk/DPF, SCR/AdBlue, elektrická soustava, pohon, podvozek, klimatizace a vozidlo. Barva, tvar a ukazatel rozlišují zkontrolováno, částečně, zastaralé, bez dat, nesledované a zjištění. Systémy bez důležitých hodnot se neoznačují za ověřené.
- **Základní:** velké čitelné otáčky s červenou oblastí, rychlost, převodový stupeň, teploty, napětí a palivo; indikátor regenerace DPF.
- **Pokročilé:** osm hodnot, malé grafy, min/max relace a referenční hranice; pět skupin motor, diesel, teploty, elektrika a SCR. Stiskem přepnout.
- **Akumulátor a nabíjení** (při stání): stav nabití/zdraví, nabíjení měřené proudem nebo odhadnuté z napětí, proud, teplota, zatížení alternátoru, minimální napětí a graf za deset minut.
- **Diesel** (při stání): zatížení DPF z DDE nebo podíl obvyklého intervalu regenerace; regenerace a jejich důkaz (počitadlo, příznak či odhad teplotou); hladina, dojezd, teplota, tlak a redukce NOx u SCR při dostupných datech.
- **Systémy:** schéma vzduch → sání → turbo → motor → výfuk → DPF → SCR a palivový, chladicí, bateriový, olejový a převodový systém/podvozek se stavem a podklady o výbavě; nejde o výkres vozidla.
- **Průběhy a Expert:** desetiminutové grafy, mezery chybějících dat, orientační meze a pětiminutový trend. Expert (při stání): jednotka, kvalita (živá/vypočtená/zastaralá/nedostupná/nepodporovaná/přehrávaná), stáří, přesný původ (`UDS 22 F405 · DME/DDE 12`) a statistiky.
- **Paměť závad** (při stání): OBD 03/07 a sedm jednotek UDS 19 02, vysvětlení, stav, zasažený systém, směr kontroly, nikdy příkaz k výměně dílu. Nikdy nemaže závady.
- **Jízdy, historie, údržba:** jízdy, relace, regenerace, vlastní připomínky výměny oleje a brzdové kapaliny (nikoli BMW CBS). Offline QR a Markdown, `tools/hs_report.py` pro HTML s grafy.
- **Zdroje a profily:** `auto` bez předpokladů, `f1x-n57` (F10/F11 N57), `f11-n57-scr` (F11 530d xDrive se SCR zjištěným servisním přístrojem). Detekce doplňuje podklady. Lokální Companion na telefonu: pokrytí, hodnoty/kvalita/trendy, diesel, akumulátor, hledání a vysvětlení závad, jízdy, relace a profil.
- Sedm jazyků UI, témata BMW/MINI/Supra, metrické a imperiální jednotky, bar/kPa/psi, den/noc.

## Zdroje dat

- CDS `car-data`: 13 názvů, otáčky, teploty, točivý moment, rychlost, převod, stav počitadla km, parkovací brzda, akumulátor, palivo/dojezd, venkovní teplota, TPMS, údaje motoru. Bez VIN a polohy; formát EVO na klasickém NBT neověřen.
- `diag`, UDS `22 F4xx` nebo OBD 01: zatížení, přeplňování (MAP−baro), cíl, MAF, tlak paliva, průtok, EGT, tlak/teplota DPF, napětí, MIL. Pouze hodnoty výslovně uvedené v bitmapě podpory ECU.
- Výrobní `22`: vzdálenosti regenerací, vstupní teplota DPF, cíl přeplňování (DDE 7.x/N57), teplota oleje 8HP. Experimentální podle nf-gauges, jednou zkusí a při odmítnutí již nepožaduje. SCR PID `85`/`9B`: jen bajt hladiny, je-li podporován.
- CSV `files`: další hodnoty SCR, IBS a DPF. Vzor `examples/definitions/scr-ibs-template.csv` obsahuje zástupné hodnoty, identifikátory je nutné ověřit.
- Paměť závad UDS `19 02 0D`/OBD `03`/`07`: DME/DDE 12, EGS 18, VTG 19, DSC 29, CAS/FEM 40, KOMBI 60, IHKA 78. Pouze při stání, neveřejné texty BMW nejsou zahrnuty.

[Zdroje dat](../data-catalog.md)

## Kompatibilita a ověření

D = desktop se simulací; B = sestavení cílového modulu, SDK `check_module.py`, podpis a `nbt-verify`; V = QNX VM nebo simulátor NBTFoundry (licencované QNX SDP 6.5, pro simulátor i x86-64 Linux a vlastní firmware); C = vozidlo. Správce NBTFoundry potvrdil u komunitní verze v0.4.1 instalaci, spuštění, vykreslení a ukončení na simulátoru NBT, NBT EVO a EntryNav2. Jde o nezávislé ověření V; test v reálném vozidle (C) stále chybí. SCR/IBS/CDS simulované, dekodéry a parser závad testované. Companion sestaven, nespouštěn se spárovaným telefonem (Manager ≥0.8.0). Diagnostika závisí na bridge runneru 1.26 a trase k DME (ENET/gateway nebo MOST). SDK NBT nenabízí split-screen/stavový panel iDrive, používá stavový řádek Manageru. Lokálně 485 jednotkových kontrol, 19 testů start/policy/balík; CI nakonfigurována, ale ještě neběžela. Neznámá rychlost se nepovažuje za stání.

| Head unit | Package | D | B | V | C |
| --- | --- | --- | --- | --- | --- |
| NBT / iDrive 4 / x86 (`NBT_…`) | `healthstudio-0.4.1-x86.nbt` | ✅ CPU | ✅ | V (external) | — |
| NBT EVO / iDrive 6 / ARMv7 (`NBTevo_…`) | `healthstudio-0.4.1.nbt` | ✅ | ✅ | V (external) | — |
| EntryNav2 | — | — | — | V (external) | — |

[Kompatibilita a ověření](../compatibility.md) · [Evidence](../evidence/) · [Car validation](../car-validation.md)

## Rychlý start (počítač bez vozidla)

```sh
git clone https://github.com/yuanweize/nbt-health-studio && cd nbt-health-studio
tools/dev.sh bootstrap
tools/dev.sh image
tools/dev.sh test
tools/dev.sh shots
tools/dev.sh run demo-parked
tools/dev.sh demo
```

Bootstrap stáhne fixované SDK/Manager a toolchain; image připraví Docker Linux na macOS/Windows; test = 485 kontrol +19 testů; shots vytvoří snímky; run používá X11/XQuartz; demo vytvoří EN/ZH videa. Šipky = naklopení, Enter = stisk, Backspace = BACK, Tab = OPTION, Esc = konec. `NBT_SETTING_SOURCE` i `demo-nodata`, `demo-stale`, `demo-cardata`; `demo-std` simuluje NBT bez definic. Přehrání: `NBT_HS_REPLAY=path/to/session-0001.csv` se zdrojem `demo`; zpráva `python3 tools/hs_report.py <folder> -o report.html`.

## Instalace do hlavní jednotky

Funkční NBT Manager ([návod](https://nbtfoundry.github.io/install.html)) a povolené aplikace. **Instalujte pouze po zaparkování.** Běžní uživatelé instalují komunitní beta v0.4.1 v záložce Apps v telefonu; vlastní vývojářský klíč není potřeba. Pouze pro samostatnou vývojářskou verzi stáhněte správný balík, SHA256SUMS a developer-public.pem; ověřte hash a přidejte veřejný klíč v telefonu, Car › Manage › Developer keys › Pick a key file; potvrďte stejný otisk ve vozidle. Otevřete App Manager (NBT: MENU › Multimedia › App Manager), odešlete .nbt z telefonu a schvalte instalaci na obrazovce. Manager provede interní kontrolu a aplikaci zpřístupní.

```sh
shasum -a 256 -c SHA256SUMS --ignore-missing
tools/dev.sh modules && tools/dev.sh package ~/.nbt/your-key.pem
```

**Nemíchejte podpisové kanály.** Komunitní v0.4.1 má pořadové číslo 4001, vývojářská v0.4.1 číslo 5. Aktualizujte komunitní verzi přes Apps, nikoli vývojářským balíkem. Odinstalování smaže místní data. Pro návrat používejte stejný podpisový kanál a Manager 0.55.0 nebo novější; starší Manager může starší balík odmítnout.

## Nastavení

Nastavit v NBT Manageru v telefonu; většinou hned, zdroj dat při příštím spuštění. `cardata` neposílá diagnostické požadavky, `auto` spojuje CDS a diagnostiku. Za jízdy je frekvence nižší.

| Nastavení | Možnosti |
| --- | --- |
| `source` | `auto`, `cardata`, `demo`, `demo-parked`, `demo-std`, `demo-warning` |
| profile | `auto`, `f1x-n57`, `f11-n57-scr` |
| units / boost | metric / imperial; bar/kPa/psi |
| start / set | overview/essential/advanced; engine/diesel/thermal/electrical/scr |
| display | auto/day/night |
| diagnosis | gentle 2/s → 1/s; normal 4/s → 2/s |
| maintenance / history / manufacturer values / debug log | oil-service km; history; manufacturer values; debug log |

## Soukromí a bezpečnost

V soukromé složce aplikace v jednotce: bez VIN, polohy, účtu a cloudu. Pouze `read` a `codes`, nikdy `clear`, `control` ani `drive`; jen `22`, `01`, `03`, `07`, `19`. Hranice vynucují testy. Za jízdy méně požadavků, při jiném testeru ustoupí.

[Soukromí a bezpečnost](../safety.md) · [Privacy](../privacy.md) · [Disclaimer](../../DISCLAIMER.md)

## FAQ

**Další hardware?** CDS ne; odpověď DME bez ENET závisí na MOST. **Nepodporováno?** Řídicí jednotka tuto hodnotu nenabízí. **Expert zamčen?** Jízda nebo neznámá rychlost. **Mazání závad?** Ne. **Nahradí ISTA/servis?** Ne, hranice orientační; sledujte výstrahy vozidla. **Aktualizace firmware?** Před BMW aktualizací odstranit Manager a poté znovu nainstalovat.

## Dokumentace a přispívání

[Architecture](../architecture.md) · [ADR](../adr/) · [Data catalog](../data-catalog.md) · [Compatibility](../compatibility.md) · [Car validation](../car-validation.md) · [Development](../development.md) · [Release](../release.md) · [Community submission](../community-submission.md) · [Engineering log](../engineering-log.md) · [Agent guide](../agent-guide.md) · [User guide](../user-guide.md)

[CHANGELOG](../../CHANGELOG.md) · [ROADMAP](../../ROADMAP.md) · [CONTRIBUTING](../../CONTRIBUTING.md) · [SECURITY](../../SECURITY.md) · [ACKNOWLEDGMENTS](../../ACKNOWLEDGMENTS.md) · [AGENTS](../../AGENTS.md)

## Licence

Copyright (c) 2026 NBT Health Studio contributors. Mozilla Public License 2.0. Části NBTFoundry/template MPL-2.0, LVGL MIT, Montserrat/Noto Sans CJK OFL-1.1, picolibc BSD, NBT App SDK MPL-2.0 a ostatní zachovávají vlastní licence. Jazykové opravy vítány.

[LICENSE](../../LICENSE) · [NOTICE](../../legal/NOTICE.txt) · [NBTFoundry/template](https://github.com/NBTFoundry/template) · [ACKNOWLEDGMENTS](../../ACKNOWLEDGMENTS.md)
