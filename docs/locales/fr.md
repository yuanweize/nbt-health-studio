<!-- SPDX-License-Identifier: MPL-2.0 -->
<p align="center"><img src="../../release/icon.png" alt="" width="96"></p>

# NBT Health Studio — Français

[English](../../README.md) · [简体中文](../../README.zh-CN.md) · [Deutsch](de.md) · [Français](fr.md) · [Italiano](it.md) · [Español](es.md) · [日本語](ja.md) · [Čeština](cs.md) · [Português](pt.md) · [한국어](ko.md) · [Polski](pl.md) · [Русский](ru.md) · [繁體中文](zh-TW.md)

NBT Health Studio est une application indépendante et open source (MPL-2.0) pour NBT Manager. Elle affiche l’état du véhicule, les mesures et leurs tendances, la batterie, le traitement des gaz d’échappement diesel et la mémoire des défauts sur l’écran iDrive. Le diagnostic reste strictement en lecture seule ; les vues détaillées et les lectures de défauts sont disponibles uniquement à l’arrêt. Seules les données réellement fournies par les sources du véhicule sont affichées.

L’interface est disponible en français. Ce texte et les libellés français sont des traductions à relire par des locuteurs natifs.

> L’installation se fait à vos risques : une modification du système multimédia peut le rendre inutilisable. La version 0.3.0 a été compilée pour NBT classique (x86) et NBT EVO (ARMv7), et testée sur ordinateur avec des données simulées. Aucun essai en machine virtuelle QNX ou sur un véhicule réel pour le moment.


Documentation complète localisée pour v0.3.0, à relire par des francophones. Les références maintenues sont en anglais et chinois simplifié. Ce n’est pas un produit BMW ; aucune affiliation ni approbation par BMW AG ou NBTFoundry. BMW, iDrive et NBT sont des marques de BMW AG.

[Télécharger (préversion)](https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1) · [Langues](README.md)

> v0.4.0 : nouveaux instruments sportifs et diagnostic développeur facultatif en lecture seule pour le passager, activé à l’arrêt. Aucune requête supplémentaire. La galerie et la vidéo ci-dessous restent celles de v0.3.0.
> v0.4.1 : conserve les 256 dernières entrées valides de chaque CSV récapitulatif ; les anciennes sont supprimées lors de la migration. Interface et permissions inchangées.
> [Developer pre-release v0.4.1](https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.4.1) · [NBTFoundry community beta v0.4.1](https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1) · [Installation / 安装](../user-guide.md)

> [v0.4.0](https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.4.0) · [SDK screenshots](../screens/v0.4.0/en/essential-motorway.png) · [EN/ZH release details](../../README.md#whats-new-in-v040)

[▶ v0.4.0 demo — English / 简体中文](https://github.com/yuanweize/nbt-health-studio/issues/1#issuecomment-8042517871)

## Démo et galerie

Enregistrement réel de l’application sur ordinateur, anglais, 2 min 16, avec des données simulées ; aucun essai en voiture. Captures anglaises produites par l’application, non des maquettes. Les captures chinoises sont dans le README chinois. Détails uniquement à l’arrêt.

https://github.com/user-attachments/assets/3b640143-1fd9-45dc-8e45-911816c11bd5

[English MP4](https://github.com/yuanweize/nbt-health-studio/releases/download/v0.3.0/healthstudio-0.3.0-demo-en.mp4) · [中文 MP4](https://github.com/yuanweize/nbt-health-studio/releases/download/v0.3.0/healthstudio-0.3.0-demo-zh.mp4) · [EN/ZH](https://github.com/yuanweize/nbt-health-studio/issues/1)

![NBT Health Studio](../screens/en/overview.png)

| **Vue d’ensemble et couverture** | **Anomalies** |
| --- | --- |
| ![Vue d’ensemble et couverture](../screens/en/overview-standard.png) | ![Anomalies](../screens/en/overview-warning.png) |
| **Batterie et charge** | **Post-traitement diesel** |
| ![Batterie et charge](../screens/en/battery.png) | ![Post-traitement diesel](../screens/en/diesel.png) |
| **Régénération du FAP** | **Systèmes** |
| ![Régénération du FAP](../screens/en/essential-regen.png) | ![Systèmes](../screens/en/systems-standard.png) |
| **Paramètres diesel avancés** | **Tendances et repères** |
| ![Paramètres diesel avancés](../screens/en/advanced-diesel-regen.png) | ![Tendances et repères](../screens/en/trends.png) |
| **Explication des défauts** | **Sources et profil** |
| ![Explication des défauts](../screens/en/faults-explain.png) | ![Sources et profil](../screens/en/sources.png) |
| **Données périmées** | **Verrouillage en mouvement** |
| ![Données périmées](../screens/en/essential-stale.png) | ![Verrouillage en mouvement](../screens/en/locked-while-moving.png) |

[简体中文](../../README.zh-CN.md) · [GL](../screens/desktop-app-gl.png) · [NBT CPU](../screens/desktop-app-cpu-frames.png)

## Fonctionnalités

- **Vue d’ensemble :** un bilan avec couverture (p. ex. 10/12) des douze systèmes : moteur, air/suralimentation, carburant, refroidissement, lubrification, échappement/FAP, SCR/AdBlue, électrique, transmission, châssis, climatisation et véhicule. Couleur, forme et barre différencient vérifié, partiel, périmé, absent, non surveillé, anomalie. Un manque de données n’est jamais considéré comme normal.
- **Essentiel :** grands chiffres, compte-tours avec zone rouge, rapport, vitesse, liquide de refroidissement, huile, tension, carburant, indicateur de régénération du FAP.
- **Avancé :** huit valeurs, mini-courbes, min/max de session, repères ; cinq groupes moteur, diesel, thermique, électrique, SCR ; appui pour changer.
- **Batterie et charge** (à l’arrêt) : charge et santé, état de recharge mesuré via le courant ou estimé via la tension, courant, température, alternateur, tension minimale et graphique de dix minutes.
- **Diesel** (à l’arrêt) : charge du FAP DDE ou proportion de l’intervalle habituel, régénérations et preuves (compteur, indicateur, estimation de température) ; niveau, autonomie, température, pression et réduction NOx du SCR selon les données.
- **Systèmes :** schéma d’air extérieur → admission → turbo → moteur → échappement → FAP → SCR et circuits carburant, refroidissement, batterie, huile, transmission/châssis ; détail et preuves d’équipement, pas un plan exact de la voiture.
- **Tendances et Expert :** dix minutes, lacunes sans données fraîches, seuils indicatifs, tendance de cinq minutes. Expert à l’arrêt : unité, qualité (direct/calculé/périmé/indisponible/non pris en charge/rejoué), âge, source exacte (`UDS 22 F405 · DME/DDE 12`), statistiques.
- **Défauts** (à l’arrêt) : OBD 03/07 et sept calculateurs UDS 19 02 ; explication, état, système et orientation des vérifications, jamais remplacement prescrit. Ne les efface jamais.
- **Trajets, historique, entretien :** trajets, sessions et régénérations, repères personnels d’huile et de liquide de frein (pas le CBS BMW). Rapport Markdown et QR hors ligne, HTML avec graphiques via `tools/hs_report.py`.
- **Sources et profils :** `auto` sans hypothèses ; `f1x-n57` (F10/F11 N57), `f11-n57-scr` (F11 530d xDrive identifié SCR par outil d’atelier) ; découverte ajoute des preuves. Companion : couverture, paramètres, qualité, tendances, diesel, batterie, défauts expliqués/recherche, trajets, sessions, profil ; local.
- Sept langues UI, thèmes BMW/MINI/Supra, unités métriques/impériales, bar/kPa/psi, jour/nuit.

## Sources de données

- CDS via `car-data` : 13 noms, régime, températures, couple, vitesse, rapport, kilométrage, frein de stationnement, charge batterie, carburant/autonomie, température extérieure, TPMS, moteur. Ni VIN ni position ; formats issus d’EVO non vérifiés sur NBT classique.
- `diag`, UDS `22 F4xx`/OBD 01 : charge, suralimentation (MAP−baro), cible, MAF, pression rail, débit carburant, EGT, pression/température FAP, tension, MIL. Uniquement les valeurs indiquées par le bitmap de prise en charge.
- Valeurs constructeur `22` : distances de régénération, température entrée FAP, cible turbo (DDE 7.x/N57), température huile 8HP. Expérimental selon nf-gauges, essai unique puis abandon si refus. SCR PID `85`/`9B` : seul octet niveau si pris en charge.
- CSV via `files` : valeurs SCR, IBS et FAP supplémentaires ; modèle `examples/definitions/scr-ibs-template.csv`, identifiants à vérifier.
- Défauts UDS `19 02 0D`, OBD `03`/`07` : DME/DDE 12, EGS 18, VTG 19, DSC 29, CAS/FEM 40, KOMBI 60, IHKA 78. À l’arrêt ; textes BMW non inclus.

[Sources de données](../data-catalog.md)

## Compatibilité et vérification

D = ordinateur et simulation ; B = compilation cible, `check_module.py`, signature, `nbt-verify` ; V = VM QNX/simulateur NBTFoundry (QNX SDP 6.5 sous licence, Linux x86-64 et propre firmware pour le simulateur) ; C = voiture. Le mainteneur NBTFoundry a confirmé l’installation, le démarrage, l’affichage et la fermeture de la version communautaire v0.4.1 dans son simulateur NBT, NBT EVO et EntryNav2 (V, confirmation externe). La vérification sur un véhicule (C) reste à faire. SCR/IBS/CDS simulés ; decodeurs et analyse de défauts testés. Companion compilé, non testé sur téléphone associé (Manager ≥0.8.0). Diagnostic via bridge runner 1.26 et chemin DME (ENET/Gateway ou MOST). Pas de split-screen/barre iDrive sur NBT ; ligne d’état Manager. 485 contrôles unitaires, 19 tests démarrage/politique/paquet locaux ; CI présente, pas encore exécutée. Vitesse inconnue ≠ véhicule stationné.

| Head unit | Package | D | B | V | C |
| --- | --- | --- | --- | --- | --- |
| NBT / iDrive 4 / x86 (`NBT_…`) | `healthstudio-0.4.1-x86.nbt` | ✅ CPU | ✅ | V (external) | — |
| NBT EVO / iDrive 6 / ARMv7 (`NBTevo_…`) | `healthstudio-0.4.1.nbt` | ✅ | ✅ | V (external) | — |
| EntryNav2 | — | — | — | V (external) | — |

[Compatibilité et vérification](../compatibility.md) · [Evidence](../evidence/) · [Car validation](../car-validation.md)

## Démarrage rapide (ordinateur sans voiture)

```sh
git clone https://github.com/yuanweize/nbt-health-studio && cd nbt-health-studio
tools/dev.sh bootstrap
tools/dev.sh image
tools/dev.sh test
tools/dev.sh shots
tools/dev.sh run demo-parked
tools/dev.sh demo
```

Bootstrap récupère SDK/Manager et toolchain aux commits figés ; image Docker sous macOS/Windows ; test = 485 contrôles +19 tests ; shots = captures ; run via X11/XQuartz ; demo rend les vidéos EN/ZH. Clavier : flèches, Entrée (appui), Retour arrière (BACK), Tab (OPTION), Échap (quitter). `NBT_SETTING_SOURCE` inclut les sources de test `demo-nodata`, `demo-stale`, `demo-cardata`; `demo-std` simule NBT classique sans définitions. Relecture : `NBT_HS_REPLAY=path/to/session-0001.csv` avec `demo`. Rapport : `python3 tools/hs_report.py <folder> -o report.html`.

## Installation sur l’unité multimédia

NBT Manager installé et opérationnel ([guide](https://nbtfoundry.github.io/install.html)), applications autorisées. **Stationner avant l’installation.** Pour l’usage normal, installer la bêta communautaire signée v0.4.1 depuis l’onglet Apps du téléphone, sans clé développeur. Uniquement pour la version développeur indépendante, télécharger le paquet adapté, SHA256SUMS et developer-public.pem, vérifier le hash et importer la clé publique depuis Car › Manage › Developer keys › Pick a key file ; vérifier l’empreinte sur la voiture. Ouvrir App Manager (NBT : MENU › Multimedia › App Manager), envoyer le .nbt depuis le téléphone et approuver sur l’écran. Manager vérifie le paquet puis affiche l’application.

```sh
shasum -a 256 -c SHA256SUMS --ignore-missing
tools/dev.sh modules && tools/dev.sh package ~/.nbt/your-key.pem
```

**Ne pas mélanger les canaux de signature.** La v0.4.1 communautaire a la séquence 4001, la version développeur 5. Mettre à jour la version communautaire depuis Apps et non avec le paquet développeur. Une désinstallation efface les données locales. Pour revenir en arrière, conserver le même canal de signature et utiliser Manager 0.55.0 ou ultérieur ; les anciens Manager peuvent refuser un paquet antérieur.

## Réglages

Depuis l’application NBT Manager sur téléphone ; la plupart prennent effet immédiatement, source au prochain démarrage. `cardata` n’envoie aucune requête de diagnostic ; `auto` combine CDS et diagnostic. Fréquence réduite en mouvement.

| Réglages | Options |
| --- | --- |
| `source` | `auto`, `cardata`, `demo`, `demo-parked`, `demo-std`, `demo-warning` |
| profile | `auto`, `f1x-n57`, `f11-n57-scr` |
| units / boost | metric / imperial; bar/kPa/psi |
| start / set | overview/essential/advanced; engine/diesel/thermal/electrical/scr |
| display | auto/day/night |
| diagnosis | gentle 2/s → 1/s; normal 4/s → 2/s |
| maintenance / history / manufacturer values / debug log | oil-service km; history; manufacturer values; debug log |

## Confidentialité et sécurité

Données dans le dossier privé de l’application sur l’unité, ni VIN, ni position, compte ou cloud. Classes `read`, `codes` uniquement, jamais `clear`, `control`, `drive`. Requêtes `22`, `01`, `03`, `07`, `19` seulement ; tests imposent ces limites. Repli si un autre outil est présent, fréquence réduite en mouvement. Les seuils ne sont pas des spécifications BMW.

[Confidentialité et sécurité](../safety.md) · [Privacy](../privacy.md) · [Disclaimer](../../DISCLAIMER.md)

## FAQ

**Matériel supplémentaire ?** CDS non ; réponse DME sans ENET dépend du tunnel MOST. **Non pris en charge ?** Le calculateur le signale. **Expert verrouillé ?** Véhicule en mouvement ou vitesse inconnue. **Effacer les défauts ?** Non. **Remplacer ISTA/atelier ?** Non, suivre les avertissements du véhicule. **Mise à jour de firmware ?** Retirer Manager avant mise à jour BMW, réinstaller ensuite.

## Documentation et contribution

[Architecture](../architecture.md) · [ADR](../adr/) · [Data catalog](../data-catalog.md) · [Compatibility](../compatibility.md) · [Car validation](../car-validation.md) · [Development](../development.md) · [Release](../release.md) · [Community submission](../community-submission.md) · [Engineering log](../engineering-log.md) · [Agent guide](../agent-guide.md) · [User guide](../user-guide.md)

[CHANGELOG](../../CHANGELOG.md) · [ROADMAP](../../ROADMAP.md) · [CONTRIBUTING](../../CONTRIBUTING.md) · [SECURITY](../../SECURITY.md) · [ACKNOWLEDGMENTS](../../ACKNOWLEDGMENTS.md) · [AGENTS](../../AGENTS.md)

## Licence

Copyright (c) 2026 NBT Health Studio contributors. Mozilla Public License 2.0. Parties de NBTFoundry/template (MPL-2.0) ; LVGL MIT, Montserrat/Noto Sans CJK OFL-1.1, picolibc BSD, NBT App SDK MPL-2.0 et autres conservent leurs licences. Contributions et relectures natives bienvenues.

[LICENSE](../../LICENSE) · [NOTICE](../../legal/NOTICE.txt) · [NBTFoundry/template](https://github.com/NBTFoundry/template) · [ACKNOWLEDGMENTS](../../ACKNOWLEDGMENTS.md)
