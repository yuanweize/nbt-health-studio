<!-- SPDX-License-Identifier: MPL-2.0 -->
<p align="center"><img src="../../release/icon.png" alt="" width="96"></p>

# NBT Health Studio — Polski

[English](../../README.md) · [简体中文](../../README.zh-CN.md) · [Deutsch](de.md) · [Français](fr.md) · [Italiano](it.md) · [Español](es.md) · [日本語](ja.md) · [Čeština](cs.md) · [Português](pt.md) · [한국어](ko.md) · [Polski](pl.md) · [Русский](ru.md) · [繁體中文](zh-TW.md)

NBT Health Studio to niezależna aplikacja open source (MPL-2.0) dla NBT Manager. Wyświetla w iDrive stan pojazdu, pomiary i ich trendy, akumulator, układy oczyszczania spalin silnika Diesla oraz pamięć błędów. Diagnostyka działa wyłącznie w trybie odczytu; widoki szczegółowe i odczyt błędów są dostępne tylko podczas postoju. Wyświetlane są wyłącznie dane rzeczywiście udostępniane przez źródła danych pojazdu.

Ten przewodnik jest po polsku. Polski interfejs jest dostępny w niewydanej wersji kandydującej 0.5.0 z NBT Manager 0.56.0 lub nowszym; wydane wersje 0.4.x mają siedem języków.

> Instalacja odbywa się na własne ryzyko: modyfikacja jednostki głównej może uniemożliwić jej działanie. Wersja 0.3.0 została skompilowana dla klasycznego NBT (x86) oraz NBT EVO (ARMv7) i zweryfikowana na komputerze z danymi symulowanymi. Nie przeprowadzono jeszcze testów w maszynie wirtualnej QNX ani w rzeczywistym pojeździe.


Pełna polska dokumentacja v0.3.0 do weryfikacji językowej. **Polski interfejs jest w kandydacie v0.5.0, nie w wydanej v0.4.x**, zobacz tabelę języków. Utrzymywane wersje referencyjne: angielska i chińska uproszczona. Nie jest to produkt BMW ani aplikacja powiązana lub zatwierdzona przez BMW AG lub NBTFoundry. BMW, iDrive i NBT są znakami towarowymi BMW AG.

[Pobierz (wersja wstępna)](https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1) · [Języki](README.md)

> v0.4.0: nowe sportowe zegary i opcjonalna diagnostyka tylko do odczytu dla pasażera, aktywowana na postoju. Bez dodatkowych zapytań. Poniższa galeria i film nadal przedstawiają v0.3.0.
> v0.4.1: zachowuje ostatnie 256 prawidłowych wpisów każdego podsumowującego CSV; starsze wpisy są usuwane podczas migracji. Interfejs i uprawnienia bez zmian.
> [Developer pre-release v0.4.1](https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.4.1) · [NBTFoundry community beta v0.4.1](https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1) · [Installation / 安装](../user-guide.md)

> [v0.4.0](https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.4.0) · [SDK screenshots](../screens/v0.4.0/en/essential-motorway.png) · [EN/ZH release details](../../README.md#whats-new-in-v040)

[▶ v0.4.0 demo — English / 简体中文](https://github.com/yuanweize/nbt-health-studio/issues/1#issuecomment-8042517871)

## Film i galeria

Nagranie rzeczywistej aplikacji komputerowej po angielsku (2:16), dane symulowane; nie jest to test w samochodzie. Zrzuty przedstawiają prawdziwy angielski interfejs, nie makiety. Chińskie zrzuty znajdują się w chińskim README. Widoki szczegółowe dostępne wyłącznie na postoju.

https://github.com/user-attachments/assets/3b640143-1fd9-45dc-8e45-911816c11bd5

[English MP4](https://github.com/yuanweize/nbt-health-studio/releases/download/v0.3.0/healthstudio-0.3.0-demo-en.mp4) · [中文 MP4](https://github.com/yuanweize/nbt-health-studio/releases/download/v0.3.0/healthstudio-0.3.0-demo-zh.mp4) · [EN/ZH](https://github.com/yuanweize/nbt-health-studio/issues/1)

![NBT Health Studio](../screens/en/overview.png)

| **Przegląd i zakres kontroli** | **Przegląd z wykrytymi problemami** |
| --- | --- |
| ![Przegląd i zakres kontroli](../screens/en/overview-standard.png) | ![Przegląd z wykrytymi problemami](../screens/en/overview-warning.png) |
| **Akumulator i ładowanie** | **Układ oczyszczania spalin Diesla** |
| ![Akumulator i ładowanie](../screens/en/battery.png) | ![Układ oczyszczania spalin Diesla](../screens/en/diesel.png) |
| **Regeneracja DPF** | **Systemy** |
| ![Regeneracja DPF](../screens/en/essential-regen.png) | ![Systemy](../screens/en/systems-standard.png) |
| **Zaawansowane parametry Diesla** | **Trendy i wartości odniesienia** |
| ![Zaawansowane parametry Diesla](../screens/en/advanced-diesel-regen.png) | ![Trendy i wartości odniesienia](../screens/en/trends.png) |
| **Wyjaśnienie błędu** | **Źródła i profil** |
| ![Wyjaśnienie błędu](../screens/en/faults-explain.png) | ![Źródła i profil](../screens/en/sources.png) |
| **Nieaktualne dane** | **Blokada podczas jazdy** |
| ![Nieaktualne dane](../screens/en/essential-stale.png) | ![Blokada podczas jazdy](../screens/en/locked-while-moving.png) |

[简体中文](../../README.zh-CN.md) · [GL](../screens/desktop-app-gl.png) · [NBT CPU](../screens/desktop-app-cpu-frames.png)

## Funkcje

- **Przegląd:** wynik z zakresem kontroli (np. 10/12), dwanaście systemów: silnik, powietrze/doładowanie, paliwo, chłodzenie, smarowanie, wydech/DPF, SCR/AdBlue, elektryka, napęd, podwozie, klimatyzacja i pojazd. Kolor, kształt i pasek rozróżniają sprawdzone, częściowe, nieaktualne, brak danych, brak monitorowania oraz problemy; brak istotnych wartości nie oznacza sprawnego układu.
- **Podstawowy:** duży obrotomierz z czerwonym polem, bieg, prędkość, temperatura płynu i oleju, napięcie, paliwo, wskaźnik regeneracji DPF.
- **Zaawansowany:** osiem wartości, miniwykresy, min/max sesji i granice orientacyjne; pięć grup silnik, Diesel, termika, elektryka, SCR; naciśnij, aby zmienić.
- **Akumulator i ładowanie** (postój): stan naładowania i zdrowia, ładowanie mierzone prądem lub oszacowane z napięcia, prąd, temperatura, obciążenie alternatora, minimalne napięcie i wykres dziesięciominutowy.
- **Diesel** (postój): obciążenie DPF z DDE lub część typowego odstępu regeneracji; regeneracje wraz z podstawą (licznik, flaga, temperatura), dostępny poziom, zasięg, temperatura, ciśnienie i redukcja NOx w SCR/AdBlue.
- **Systemy:** schemat powietrze → dolot → turbo → silnik → wydech → DPF → SCR i paliwo, chłodzenie, akumulator, olej, skrzynia/podwozie; stan i dowód wyposażenia. Nie jest rysunkiem konkretnego pojazdu.
- **Trendy i Ekspert:** wykres 10 minut, luki bez świeżych danych, granice orientacyjne, trend 5 minut. Ekspert (postój) pokazuje jednostkę, jakość (bieżąca/obliczona/przestarzała/niedostępna/nieobsługiwana/odtworzona), wiek, ścieżkę źródła (`UDS 22 F405 · DME/DDE 12`) i statystyki.
- **Pamięć błędów** (postój): OBD 03/07 i siedem sterowników UDS 19 02, opis i podstawa, status, system, wskazanie kierunku sprawdzenia, nigdy zalecenie wymiany części. Nigdy nie kasuje.
- **Podróże, historia i serwis:** podróże, sesje, regeneracje, własne znaczniki oleju/płynu hamulcowego (nie BMW CBS). Offline QR, raport Markdown, `tools/hs_report.py` generuje HTML z wykresami.
- **Źródła i profile:** `auto` bez założeń, `f1x-n57` (F10/F11 N57), `f11-n57-scr` (F11 530d xDrive z SCR zidentyfikowanym testerem warsztatowym). Wykrywanie dodaje dowody. Lokalny Companion telefonu: zakres, wartości/jakość/trendy, Diesel, akumulator, błędy z objaśnieniami i wyszukiwaniem, podróże, sesje, profil.
- Siedem języków UI, motywy BMW/MINI/Supra, jednostki metryczne/imperialne, bar/kPa/psi, dzień/noc.

## Źródła danych

- CDS `car-data`: 13 nazw, obroty, temperatury, moment, prędkość, bieg, licznik, hamulec postojowy, akumulator, paliwo/zasięg, temperatura zewnętrzna, TPMS, silnik. Bez VIN i pozycji. Format EVO niezweryfikowany w klasycznym NBT.
- `diag`, UDS `22 F4xx` lub OBD 01: obciążenie, doładowanie (MAP−baro), cel, MAF, ciśnienie rail, przepływ paliwa, EGT, ciśnienie/temperatura DPF, napięcie, MIL. Wyłącznie wartości obsługiwane wg bitmapy ECU.
- Producent `22`: dystanse regeneracji i temperatura wlotu DPF, cel doładowania (DDE 7.x/N57), olej 8HP. Eksperymentalne wg nf-gauges, jedna próba, przy odmowie rezygnuje. SCR PID `85`/`9B`: tylko bajt poziomu, gdy wspierany.
- CSV przez `files`: dodatkowe wartości SCR, IBS, DPF. Szablon `examples/definitions/scr-ibs-template.csv` z miejscami na weryfikowane identyfikatory.
- Błędy UDS `19 02 0D`, OBD `03`/`07`: DME/DDE 12, EGS 18, VTG 19, DSC 29, CAS/FEM 40, KOMBI 60, IHKA 78. Wyłącznie postój, brak niepublicznych opisów BMW.

[Źródła danych](../data-catalog.md)

## Zgodność i weryfikacja

D = desktop z symulacją, B = kompilacja docelowa, SDK `check_module.py`, podpis i `nbt-verify`, V = QNX VM/symulator NBTFoundry (licencjonowany QNX SDP 6.5; dla symulatora też Linux x86-64 i własny firmware), C = pojazd. Opiekun NBTFoundry potwierdził instalację, uruchomienie, renderowanie i zamknięcie wersji społecznościowej v0.4.1 w symulatorze NBT, NBT EVO i EntryNav2 (V, potwierdzenie zewnętrzne). Test w pojeździe (C) nadal nie został wykonany. SCR/IBS/CDS symulowane, dekodery i parser błędów przetestowane. Companion zbudowany, nie uruchomiony na sparowanym telefonie (Manager ≥0.8.0). Diagnostyka zależy od bridge runner 1.26 i drogi DME ENET/gateway lub MOST. SDK NBT nie oferuje podzielonego ekranu/paska iDrive; używa linii statusu Manager. Lokalnie 485 kontroli jednostkowych, 19 testów startu/policy/pakietu. CI skonfigurowane, jeszcze nie uruchomione. Nieznana prędkość nie oznacza postoju.

| Head unit | Package | D | B | V | C |
| --- | --- | --- | --- | --- | --- |
| NBT / iDrive 4 / x86 (`NBT_…`) | `healthstudio-0.4.1-x86.nbt` | ✅ CPU | ✅ | V (external) | — |
| NBT EVO / iDrive 6 / ARMv7 (`NBTevo_…`) | `healthstudio-0.4.1.nbt` | ✅ | ✅ | V (external) | — |
| EntryNav2 | — | — | — | V (external) | — |

[Zgodność i weryfikacja](../compatibility.md) · [Evidence](../evidence/) · [Car validation](../car-validation.md)

## Szybki start (komputer, bez pojazdu)

```sh
git clone https://github.com/yuanweize/nbt-health-studio && cd nbt-health-studio
tools/dev.sh bootstrap
tools/dev.sh image
tools/dev.sh test
tools/dev.sh shots
tools/dev.sh run demo-parked
tools/dev.sh demo
```

Bootstrap pobiera przypięte SDK/Manager i toolchain, image przygotowuje Docker Linux na macOS/Windows, test uruchamia 485 kontroli +19 testów, shots tworzy zrzuty, run uruchamia X11/XQuartz, demo tworzy filmy EN/ZH. Strzałki = wychylenie, Enter = naciśnięcie, Backspace = BACK, Tab = OPTION, Esc = zakończ. `NBT_SETTING_SOURCE` także `demo-nodata`, `demo-stale`, `demo-cardata`; `demo-std` symuluje klasyczne NBT bez definicji. Odtwarzanie `NBT_HS_REPLAY=path/to/session-0001.csv` z `demo`. Raport `python3 tools/hs_report.py <folder> -o report.html`.

## Instalacja na jednostce głównej

Wymagany działający NBT Manager ([instrukcja](https://nbtfoundry.github.io/install.html)) i włączona obsługa aplikacji. **Parkować przed instalacją.** Zwykła instalacja: podpisana społecznościowo beta v0.4.1 w zakładce Apps na telefonie, bez klucza deweloperskiego. Tylko dla niezależnej wersji deweloperskiej pobrać odpowiedni pakiet, SHA256SUMS i developer-public.pem, sprawdzić hash i dodać klucz publiczny w Car › Manage › Developer keys › Pick a key file; potwierdzić ten sam odcisk w samochodzie. Otworzyć App Manager (NBT: MENU › Multimedia › App Manager), przesłać .nbt z telefonu i zatwierdzić na ekranie. Manager sprawdza pakiet przed pokazaniem aplikacji.

```sh
shasum -a 256 -c SHA256SUMS --ignore-missing
tools/dev.sh modules && tools/dev.sh package ~/.nbt/your-key.pem
```

**Nie mieszać kanałów podpisu.** Społecznościowa v0.4.1 ma sekwencję 4001, deweloperska 5. Aktualizować przez Apps, nie pakietem deweloperskim. Odinstalowanie usuwa lokalne dane. Do powrotu do wcześniejszej wersji użyć tego samego kanału podpisu i Managera 0.55.0 lub nowszego; starszy Manager może odrzucić wcześniejszy pakiet.

## Ustawienia

Zmiany w telefonie w NBT Manager: większość od razu, źródło przy następnym starcie. `cardata` nie wysyła zapytań diagnostycznych; `auto` łączy CDS i diagnostykę. W trakcie ruchu mniejsza częstotliwość.

| Ustawienia | Opcje |
| --- | --- |
| `source` | `auto`, `cardata`, `demo`, `demo-parked`, `demo-std`, `demo-warning` |
| profile | `auto`, `f1x-n57`, `f11-n57-scr` |
| units / boost | metric / imperial; bar/kPa/psi |
| start / set | overview/essential/advanced; engine/diesel/thermal/electrical/scr |
| display | auto/day/night |
| diagnosis | gentle 2/s → 1/s; normal 4/s → 2/s |
| maintenance / history / manufacturer values / debug log | oil-service km; history; manufacturer values; debug log |

## Prywatność i bezpieczeństwo

Prywatny katalog aplikacji w jednostce, bez VIN, lokalizacji, konta czy chmury. Tylko `read` i `codes`; nigdy `clear`, `control` ani `drive`; wyłącznie `22`, `01`, `03`, `07`, `19`. Testy wymuszają ograniczenia. Mniej zapytań w ruchu, ustępuje innemu testerowi.

[Prywatność i bezpieczeństwo](../safety.md) · [Privacy](../privacy.md) · [Disclaimer](../../DISCLAIMER.md)

## FAQ

**Dodatkowy sprzęt?** CDS nie; odpowiedź DME bez ENET zależy od MOST. **Nieobsługiwane?** ECU deklaruje brak wartości. **Ekspert zablokowany?** Ruch lub nieznana prędkość. **Kasować błędy?** Nie. **Zastępuje ISTA/warsztat?** Nie, progi orientacyjne, kierować się ostrzeżeniami pojazdu. **Aktualizacja firmware?** Usunąć Manager przed aktualizacją BMW, zainstalować ponownie po.

## Dokumentacja i współtworzenie

[Architecture](../architecture.md) · [ADR](../adr/) · [Data catalog](../data-catalog.md) · [Compatibility](../compatibility.md) · [Car validation](../car-validation.md) · [Development](../development.md) · [Release](../release.md) · [Community submission](../community-submission.md) · [Engineering log](../engineering-log.md) · [Agent guide](../agent-guide.md) · [User guide](../user-guide.md)

[CHANGELOG](../../CHANGELOG.md) · [ROADMAP](../../ROADMAP.md) · [CONTRIBUTING](../../CONTRIBUTING.md) · [SECURITY](../../SECURITY.md) · [ACKNOWLEDGMENTS](../../ACKNOWLEDGMENTS.md) · [AGENTS](../../AGENTS.md)

## Licencja

Copyright (c) 2026 NBT Health Studio contributors. Mozilla Public License 2.0. Fragmenty NBTFoundry/template MPL-2.0; LVGL MIT, Montserrat/Noto Sans CJK OFL-1.1, picolibc BSD, NBT App SDK MPL-2.0 i inne zachowują własne licencje. Zachęcamy do wkładu i korekty przez rodzimych użytkowników języka.

[LICENSE](../../LICENSE) · [NOTICE](../../legal/NOTICE.txt) · [NBTFoundry/template](https://github.com/NBTFoundry/template) · [ACKNOWLEDGMENTS](../../ACKNOWLEDGMENTS.md)
