<!-- SPDX-License-Identifier: MPL-2.0 -->
<p align="center"><img src="../../release/icon.png" alt="" width="96"></p>

# NBT Health Studio — Italiano

[English](../../README.md) · [简体中文](../../README.zh-CN.md) · [Deutsch](de.md) · [Français](fr.md) · [Italiano](it.md) · [Español](es.md) · [日本語](ja.md) · [Čeština](cs.md) · [Português](pt.md) · [한국어](ko.md) · [Polski](pl.md) · [Русский](ru.md) · [繁體中文](zh-TW.md)

NBT Health Studio è un’applicazione indipendente e open source (MPL-2.0) per NBT Manager. Mostra sullo schermo iDrive lo stato del veicolo, le misure e i grafici, la batteria, il post-trattamento diesel e la memoria guasti. La diagnostica è rigorosamente in sola lettura; i dettagli e la lettura dei guasti sono disponibili esclusivamente a veicolo fermo. Sono mostrati solo i dati effettivamente forniti dalle sorgenti del veicolo.

L’interfaccia è disponibile in italiano. Questa guida e i testi italiani sono bozze; sono benvenute le correzioni di madrelingua.

> L’installazione è a proprio rischio: modificare l’unità principale può renderla inutilizzabile. La versione 0.3.0 è stata compilata per NBT classico (x86) e NBT EVO (ARMv7), e verificata su desktop usando dati simulati. Non è stata ancora provata in una VM QNX o su un veicolo reale.


README completo localizzato per v0.3.0; inglese e cinese semplificato restano le versioni di riferimento. Non è un prodotto BMW e non è affiliato o approvato da BMW AG o NBTFoundry. BMW, iDrive e NBT sono marchi di BMW AG.

[Scarica (pre-release)](https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1) · [Lingue](README.md)

> v0.4.0: nuova strumentazione sportiva e diagnostica sviluppatore in sola lettura facoltativa per il passeggero, attivata da fermi. Nessuna richiesta aggiuntiva. Galleria e video seguenti restano v0.3.0.
> v0.4.1: conserva le ultime 256 voci valide per ogni CSV riepilogativo; quelle precedenti vengono rimosse durante la migrazione. Interfaccia e permessi invariati.
> [Developer pre-release v0.4.1](https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.4.1) · [NBTFoundry community beta v0.4.1](https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1) · [Installation / 安装](../user-guide.md)

> [v0.4.0](https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.4.0) · [SDK screenshots](../screens/v0.4.0/en/essential-motorway.png) · [EN/ZH release details](../../README.md#whats-new-in-v040)

[▶ v0.4.0 demo — English / 简体中文](https://github.com/yuanweize/nbt-health-studio/issues/1#issuecomment-8042517871)

## Video e galleria

Registrazione dell’applicazione desktop reale, in inglese (2:16), con dati simulati; nessun test in auto. Le immagini sono schermate effettive inglesi, non bozzetti; schermate cinesi nel README cinese. I dettagli sono disponibili solo in sosta.

https://github.com/user-attachments/assets/3b640143-1fd9-45dc-8e45-911816c11bd5

[English MP4](https://github.com/yuanweize/nbt-health-studio/releases/download/v0.3.0/healthstudio-0.3.0-demo-en.mp4) · [中文 MP4](https://github.com/yuanweize/nbt-health-studio/releases/download/v0.3.0/healthstudio-0.3.0-demo-zh.mp4) · [EN/ZH](https://github.com/yuanweize/nbt-health-studio/issues/1)

![NBT Health Studio](../screens/en/overview.png)

| **Panoramica e copertura** | **Anomalie rilevate** |
| --- | --- |
| ![Panoramica e copertura](../screens/en/overview-standard.png) | ![Anomalie rilevate](../screens/en/overview-warning.png) |
| **Batteria e ricarica** | **Post-trattamento diesel** |
| ![Batteria e ricarica](../screens/en/battery.png) | ![Post-trattamento diesel](../screens/en/diesel.png) |
| **Rigenerazione DPF** | **Sistemi** |
| ![Rigenerazione DPF](../screens/en/essential-regen.png) | ![Sistemi](../screens/en/systems-standard.png) |
| **Parametri diesel avanzati** | **Andamento e riferimenti** |
| ![Parametri diesel avanzati](../screens/en/advanced-diesel-regen.png) | ![Andamento e riferimenti](../screens/en/trends.png) |
| **Spiegazione del guasto** | **Sorgenti e profilo** |
| ![Spiegazione del guasto](../screens/en/faults-explain.png) | ![Sorgenti e profilo](../screens/en/sources.png) |
| **Dati obsoleti** | **Blocco in marcia** |
| ![Dati obsoleti](../screens/en/essential-stale.png) | ![Blocco in marcia](../screens/en/locked-while-moving.png) |

[简体中文](../../README.zh-CN.md) · [GL](../screens/desktop-app-gl.png) · [NBT CPU](../screens/desktop-app-cpu-frames.png)

## Funzionalità

- **Panoramica:** valutazione con copertura esplicita, ad esempio 10/12. Dodici sistemi: motore, aria/sovralimentazione, carburante, raffreddamento, lubrificazione, scarico/DPF, SCR/AdBlue, elettrico, trasmissione, telaio, climatizzazione, veicolo. Colori, forme e barre distinguono verificato, parziale, obsoleto, dati assenti, non monitorato e anomalie; mai confermare sistemi con dati essenziali mancanti.
- **Essenziale:** contagiri con zona rossa, marcia e velocità, temperature liquido e olio, tensione, carburante, indicatore di rigenerazione DPF, leggibili a colpo d’occhio.
- **Avanzato:** otto valori, minigrafici, min/max sessione e riferimenti; cinque gruppi (motore, diesel, termico, elettrico, SCR). Premere per cambiare.
- **Batteria e ricarica** (in sosta): stato di carica e salute, ricarica misurata dalla corrente o stimata dalla tensione, corrente, temperatura, alternatore, tensione minima, curva di dieci minuti.
- **Diesel** (in sosta): carico DPF DDE o quota dell’intervallo di rigenerazione abituale; rigenerazioni e prove (contatore, flag o temperatura), livello, autonomia, temperatura, pressione e riduzione NOx SCR in base alle fonti.
- **Sistemi:** schema aria → aspirazione → turbo → motore → scarico → DPF → SCR e carburante, raffreddamento, batteria, olio, trasmissione/telaio con stato ed evidenza dell’equipaggiamento. Non è un disegno dell’auto.
- **Tendenze ed Esperto:** dieci minuti, lacune in assenza di dati freschi, limiti indicativi e andamento a cinque minuti; Esperto in sosta mostra unità, qualità (live/calcolato/obsoleto/non disponibile/non supportato/riprodotto), età, percorso esatto (`UDS 22 F405 · DME/DDE 12`) e statistiche.
- **Memoria guasti** (in sosta): OBD 03/07 e sette centraline UDS 19 02, spiegazione, stato, sistema e direzione delle verifiche, mai prescrizione di ricambi. Non cancella mai.
- **Viaggi, cronologia, manutenzione:** viaggi, sessioni e rigenerazioni; promemoria personali di olio e liquido freni, non BMW CBS; QR e Markdown offline, rapporto HTML con grafici tramite `tools/hs_report.py`.
- **Fonti e profili:** `auto` senza ipotesi, `f1x-n57` (F10/F11 N57), `f11-n57-scr` (F11 530d xDrive con SCR rilevato da strumento d’officina); discovery aggiunge prove. Companion sul telefono: copertura, valori, qualità e trend, diesel, batteria, ricerca e spiegazioni guasti, viaggi/sessioni, profilo; locale.
- Sette lingue UI, temi BMW/MINI/Supra, unità metriche/imperiali, bar/kPa/psi, giorno/notte.

## Sorgenti dati

- CDS `car-data`: 13 nomi, regime, temperature, coppia, velocità, marcia, contachilometri, freno, batteria, carburante/autonomia, temperatura esterna, TPMS, motore. Niente VIN o posizione; formati EVO non verificati su NBT classico.
- `diag`: UDS `22 F4xx` o OBD 01; carico, pressione turbo (MAP−baro), obiettivo, MAF, pressione rail, consumo, EGT, pressione/temperature DPF, tensione e MIL. Solo valori dichiarati supportati dalla centralina.
- Costruttore `22`: distanze rigenerazione, temperatura ingresso DPF, pressione turbo obiettivo (DDE 7.x/N57), olio 8HP. Sperimentale secondo nf-gauges, una richiesta poi abbandono se rifiutata. SCR PID `85`/`9B`: solo byte livello se supportato.
- CSV `files`: altri parametri SCR, IBS e DPF; modello `examples/definitions/scr-ibs-template.csv` con identificatori da verificare.
- Guasti UDS `19 02 0D` e OBD `03`/`07`: DME/DDE 12, EGS 18, VTG 19, DSC 29, CAS/FEM 40, KOMBI 60, IHKA 78. Solo sosta; testi proprietari BMW non inclusi.

[Sorgenti dati](../data-catalog.md)

## Compatibilità e verifica

D = desktop con simulazione, B = build per destinazione + SDK `check_module.py`, firma e `nbt-verify`; V = VM QNX o simulatore NBTFoundry (QNX SDP 6.5 con licenza; simulatore anche Linux x86-64 e firmware proprio); C = auto. Il maintainer NBTFoundry ha confermato installazione, avvio, rendering e chiusura della versione comunitaria v0.4.1 nel simulatore per NBT, NBT EVO e EntryNav2 (V, conferma esterna). Resta da verificare su un’auto reale (C). SCR/IBS/CDS simulati, decoder e parser guasti testati. Companion compilato ma non provato con telefono abbinato (Manager ≥0.8.0). Diagnosi via bridge runner 1.26 e percorso DME ENET/gateway o MOST. SDK NBT non offre split screen/barra iDrive; linea stato Manager. 485 verifiche unitarie, 19 test locali di avvio/policy/pacchetto; CI presente non ancora eseguita. Velocità ignota non equivale a sosta.

| Head unit | Package | D | B | V | C |
| --- | --- | --- | --- | --- | --- |
| NBT / iDrive 4 / x86 (`NBT_…`) | `healthstudio-0.4.1-x86.nbt` | ✅ CPU | ✅ | V (external) | — |
| NBT EVO / iDrive 6 / ARMv7 (`NBTevo_…`) | `healthstudio-0.4.1.nbt` | ✅ | ✅ | V (external) | — |
| EntryNav2 | — | — | — | V (external) | — |

[Compatibilità e verifica](../compatibility.md) · [Evidence](../evidence/) · [Car validation](../car-validation.md)

## Avvio rapido (computer, senza auto)

```sh
git clone https://github.com/yuanweize/nbt-health-studio && cd nbt-health-studio
tools/dev.sh bootstrap
tools/dev.sh image
tools/dev.sh test
tools/dev.sh shots
tools/dev.sh run demo-parked
tools/dev.sh demo
```

Bootstrap ottiene SDK/Manager e toolchain ai commit fissati, image prepara Docker Linux su macOS/Windows, test = 485 controlli +19 test, shots genera immagini, run usa X11/XQuartz, demo produce EN/ZH. Frecce = inclinazione, Invio = pressione, Backspace = BACK, Tab = OPTION, Esc = esci. `NBT_SETTING_SOURCE` include `demo-nodata`, `demo-stale`, `demo-cardata`; `demo-std` simula NBT classico senza definizioni. Riproduzione `NBT_HS_REPLAY=path/to/session-0001.csv` con `demo`; rapporto `python3 tools/hs_report.py <folder> -o report.html`.

## Installazione sull’unità principale

Serve NBT Manager funzionante ([guida](https://nbtfoundry.github.io/install.html)) e abilitazione app. **Installare solo in sosta.** Per l’uso normale installare la beta comunitaria firmata v0.4.1 dalla scheda Apps sul telefono; non serve la chiave sviluppatore. Solo per la versione indipendente dello sviluppatore scaricare pacchetto corretto, SHA256SUMS e developer-public.pem, verificare l’hash e aggiungere la chiave pubblica in Car › Manage › Developer keys › Pick a key file; confermare la stessa impronta sull’auto. App Manager (NBT: MENU › Multimedia › App Manager), inviare .nbt da telefono e approvare sullo schermo. Manager verifica il pacchetto e poi mostra l’app.

```sh
shasum -a 256 -c SHA256SUMS --ignore-missing
tools/dev.sh modules && tools/dev.sh package ~/.nbt/your-key.pem
```

**Non mescolare i canali di firma.** La versione comunitaria v0.4.1 ha sequenza 4001, quella sviluppatore 5. Aggiornare la versione comunitaria tramite Apps, non con il pacchetto sviluppatore. La disinstallazione cancella i dati locali. Per tornare indietro mantenere lo stesso canale di firma e usare Manager 0.55.0 o successivo; versioni precedenti possono rifiutare i pacchetti più vecchi.

## Impostazioni

Modificare in NBT Manager sul telefono; quasi tutte immediate, sorgente al prossimo avvio. `cardata` non invia diagnosi, `auto` combina CDS e diagnosi; frequenza ridotta in marcia.

| Impostazioni | Opzioni |
| --- | --- |
| `source` | `auto`, `cardata`, `demo`, `demo-parked`, `demo-std`, `demo-warning` |
| profile | `auto`, `f1x-n57`, `f11-n57-scr` |
| units / boost | metric / imperial; bar/kPa/psi |
| start / set | overview/essential/advanced; engine/diesel/thermal/electrical/scr |
| display | auto/day/night |
| diagnosis | gentle 2/s → 1/s; normal 4/s → 2/s |
| maintenance / history / manufacturer values / debug log | oil-service km; history; manufacturer values; debug log |

## Privacy e sicurezza

Dati nella cartella privata, niente VIN/posizione/account/cloud. Classi `read` e `codes`, mai `clear`, `control`, `drive`; sole richieste `22`, `01`, `03`, `07`, `19`. Test impongono i limiti, frequenza ridotta in movimento e sospensione con altro tester.

[Privacy e sicurezza](../safety.md) · [Privacy](../privacy.md) · [Disclaimer](../../DISCLAIMER.md)

## FAQ

**Hardware extra?** CDS no; risposta DME senza ENET dipende dal tunnel MOST. **Non supportato?** La centralina lo dichiara. **Esperto bloccato?** In movimento o velocità ignota. **Cancellare guasti?** No. **Sostituisce ISTA/officina?** No, soglie generiche: seguire gli avvisi del veicolo. **Aggiornare firmware?** Rimuovere Manager prima del firmware BMW, reinstallarlo dopo.

## Documentazione e contributi

[Architecture](../architecture.md) · [ADR](../adr/) · [Data catalog](../data-catalog.md) · [Compatibility](../compatibility.md) · [Car validation](../car-validation.md) · [Development](../development.md) · [Release](../release.md) · [Community submission](../community-submission.md) · [Engineering log](../engineering-log.md) · [Agent guide](../agent-guide.md) · [User guide](../user-guide.md)

[CHANGELOG](../../CHANGELOG.md) · [ROADMAP](../../ROADMAP.md) · [CONTRIBUTING](../../CONTRIBUTING.md) · [SECURITY](../../SECURITY.md) · [ACKNOWLEDGMENTS](../../ACKNOWLEDGMENTS.md) · [AGENTS](../../AGENTS.md)

## Licenza

Copyright (c) 2026 NBT Health Studio contributors. Mozilla Public License 2.0. Parti NBTFoundry/template MPL-2.0; LVGL MIT, Montserrat/Noto Sans CJK OFL-1.1, picolibc BSD, NBT App SDK MPL-2.0 e altri mantengono le licenze. Contributi e revisioni madrelingua benvenuti.

[LICENSE](../../LICENSE) · [NOTICE](../../legal/NOTICE.txt) · [NBTFoundry/template](https://github.com/NBTFoundry/template) · [ACKNOWLEDGMENTS](../../ACKNOWLEDGMENTS.md)
