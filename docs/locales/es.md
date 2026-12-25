<!-- SPDX-License-Identifier: MPL-2.0 -->
<p align="center"><img src="../../release/icon.png" alt="" width="96"></p>

# NBT Health Studio — Español

[English](../../README.md) · [简体中文](../../README.zh-CN.md) · [Deutsch](de.md) · [Français](fr.md) · [Italiano](it.md) · [Español](es.md) · [日本語](ja.md) · [Čeština](cs.md) · [Português](pt.md) · [한국어](ko.md) · [Polski](pl.md) · [Русский](ru.md) · [繁體中文](zh-TW.md)

NBT Health Studio es una aplicación independiente de código abierto (MPL-2.0) para NBT Manager. Muestra en iDrive el estado del vehículo, valores y tendencias, batería, postratamiento diésel y memoria de averías. El diagnóstico es estrictamente de solo lectura; las vistas detalladas y la lectura de averías solo están disponibles con el vehículo estacionado. Solo presenta los datos realmente proporcionados por las fuentes del vehículo.

La interfaz está disponible en español. Esta guía y las cadenas de texto españolas son borradores que agradecen la revisión de hablantes nativos.

> La instalación corre por cuenta y riesgo del usuario: modificar la unidad multimedia puede dejarla inutilizable. La versión 0.3.0 se compiló para NBT clásico (x86) y NBT EVO (ARMv7), y se verificó en el escritorio con datos simulados. Aún no se ha probado en una máquina virtual QNX ni en un vehículo real.


Documentación completa localizada para v0.3.0; las referencias mantenidas son inglés y chino simplificado. No es un producto BMW ni está afiliado o avalado por BMW AG o NBTFoundry. BMW, iDrive y NBT son marcas de BMW AG.

[Descargar (versión preliminar)](https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1) · [Idiomas](README.md)

> v0.4.0: cuadro deportivo y diagnóstico de desarrollo opcional y de solo lectura para el pasajero, activado en parado. Sin nuevas solicitudes. La galería y el vídeo siguientes siguen siendo v0.3.0.
> v0.4.1: conserva las últimas 256 entradas válidas de cada CSV de resumen; las anteriores se eliminan al migrar. La interfaz y los permisos no cambian.
> [Developer pre-release v0.4.1](https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.4.1) · [NBTFoundry community beta v0.4.1](https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1) · [Installation / 安装](../user-guide.md)

> [v0.4.0](https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.4.0) · [SDK screenshots](../screens/v0.4.0/en/essential-motorway.png) · [EN/ZH release details](../../README.md#whats-new-in-v040)

[▶ v0.4.0 demo — English / 简体中文](https://github.com/yuanweize/nbt-health-studio/issues/1#issuecomment-8042517871)

## Vídeo y galería

Grabación de la aplicación real de escritorio, en inglés (2:16), con datos simulados; no es una prueba en un vehículo. Capturas reales en inglés, no maquetas. El README chino contiene las capturas chinas. Las vistas detalladas solo se permiten con el vehículo estacionado.

https://github.com/user-attachments/assets/3b640143-1fd9-45dc-8e45-911816c11bd5

[English MP4](https://github.com/yuanweize/nbt-health-studio/releases/download/v0.3.0/healthstudio-0.3.0-demo-en.mp4) · [中文 MP4](https://github.com/yuanweize/nbt-health-studio/releases/download/v0.3.0/healthstudio-0.3.0-demo-zh.mp4) · [EN/ZH](https://github.com/yuanweize/nbt-health-studio/issues/1)

![NBT Health Studio](../screens/en/overview.png)

| **Vista general y cobertura** | **Hallazgos** |
| --- | --- |
| ![Vista general y cobertura](../screens/en/overview-standard.png) | ![Hallazgos](../screens/en/overview-warning.png) |
| **Batería y carga** | **Postratamiento diésel** |
| ![Batería y carga](../screens/en/battery.png) | ![Postratamiento diésel](../screens/en/diesel.png) |
| **Regeneración del DPF** | **Sistemas** |
| ![Regeneración del DPF](../screens/en/essential-regen.png) | ![Sistemas](../screens/en/systems-standard.png) |
| **Parámetros diésel avanzados** | **Tendencias** |
| ![Parámetros diésel avanzados](../screens/en/advanced-diesel-regen.png) | ![Tendencias](../screens/en/trends.png) |
| **Explicación de averías** | **Fuentes y perfil** |
| ![Explicación de averías](../screens/en/faults-explain.png) | ![Fuentes y perfil](../screens/en/sources.png) |
| **Datos obsoletos** | **Bloqueo en marcha** |
| ![Datos obsoletos](../screens/en/essential-stale.png) | ![Bloqueo en marcha](../screens/en/locked-while-moving.png) |

[简体中文](../../README.zh-CN.md) · [GL](../screens/desktop-app-gl.png) · [NBT CPU](../screens/desktop-app-cpu-frames.png)

## Funciones

- **Resumen:** estado con cobertura (p. ej. 10/12) de doce sistemas: motor, admisión/sobrealimentación, combustible, refrigeración, lubricación, escape/DPF, SCR/AdBlue, eléctrico, transmisión, chasis, climatización y vehículo. Color y forma separan comprobado, parcial, obsoleto, sin datos, sin monitorizar y hallazgos; nunca marca como comprobados valores clave ausentes.
- **Esencial:** tacómetro con zona roja, marcha y velocidad, refrigerante, aceite, voltaje, combustible y aviso de regeneración del DPF, grandes y legibles.
- **Avanzado:** ocho valores, minigráficas, mínimo/máximo de sesión y referencias; cinco grupos motor, diésel, térmico, eléctrico y SCR; pulsar para cambiar.
- **Batería y carga** (estacionado): estado de carga y salud, carga medida por sensor de corriente o estimada por voltaje, corriente, temperatura, carga alternador, mínimo de tensión y curva de diez minutos.
- **Diésel** (estacionado): carga del DPF propia de DDE o estimación por intervalo habitual; regeneraciones con evidencia (contador, bandera o temperatura), SCR/AdBlue nivel, autonomía, temperatura, presión y reducción NOx según fuente.
- **Sistemas:** esquema de aire → admisión → turbo → motor → escape → DPF → SCR y combustible, refrigeración, batería, aceite, transmisión/chasis; estado y evidencia del equipamiento, no un plano del vehículo.
- **Tendencias y Experto:** diez minutos con huecos sin datos recientes, límites orientativos, tendencia de cinco minutos. Experto (estacionado): unidad, calidad (en vivo/calculado/obsoleto/no disponible/no admitido/reproducción), edad, ruta exacta (`UDS 22 F405 · DME/DDE 12`) y estadísticas.
- **Memoria de averías** (estacionado): OBD 03/07 y siete unidades UDS 19 02, explicación, estado, sistema y orientación de comprobaciones, nunca orden de sustituir piezas. No borra códigos.
- **Trayectos, historial y mantenimiento:** trayectos, sesiones, regeneraciones, marcas propias de aceite y líquido de frenos (no son CBS de BMW). QR y Markdown sin conexión; HTML con gráficas mediante `tools/hs_report.py`.
- **Fuentes y perfiles:** `auto` sin suposiciones; `f1x-n57` (F10/F11 N57); `f11-n57-scr` (F11 530d xDrive con SCR identificado por herramienta de taller). La detección añade evidencia. Companion local del teléfono: cobertura, valores/calidad/tendencia, diésel, batería, búsqueda y explicación de averías, trayectos, sesiones y perfil.
- Siete idiomas de interfaz, temas BMW/MINI/Supra, unidades métricas/imperiales, bar/kPa/psi, modo día/noche.

## Fuentes de datos

- CDS mediante `car-data`: 13 nombres de datos, rpm, temperatura refrigerante/aceite, par, velocidad, marcha, odómetro, freno, batería, combustible/autonomía, temperatura exterior, TPMS y motor. Sin VIN o ubicación; formatos EVO sin verificar en NBT clásico.
- `diag` UDS `22 F4xx` u OBD 01: carga, sobrealimentación (MAP−baro), objetivo, MAF, presión rail, caudal combustible, EGT, presión/temperaturas DPF, tensión, MIL. Solo valores que admite el mapa de bits de la ECU.
- Fabricante `22`: distancias y temperatura de regeneración DPF, objetivo turbo (DDE 7.x/N57), aceite de 8HP. Experimental según nf-gauges, una consulta y se abandona al ser rechazada. SCR PID `85`/`9B`: solo byte de nivel si está admitido.
- CSV `files`: parámetros adicionales SCR, IBS y carga DPF; plantilla `examples/definitions/scr-ibs-template.csv` con identificadores que debe verificar el propietario.
- Memoria de averías: UDS `19 02 0D`, OBD `03`/`07`, DME/DDE 12, EGS 18, VTG 19, DSC 29, CAS/FEM 40, KOMBI 60, IHKA 78. Solo estacionado; textos propietarios BMW no incluidos.

[Fuentes de datos](../data-catalog.md)

## Compatibilidad y verificación

D = escritorio con simulación; B = compilado para destino, comprobación SDK `check_module.py`, firmado y `nbt-verify`; V = VM QNX/simulador NBTFoundry (requieren licencia QNX SDP 6.5; simulador además Linux x86-64 y firmware propio); C = vehículo. El mantenedor de NBTFoundry confirmó instalación, inicio, representación y cierre de la versión comunitaria v0.4.1 en su simulador para NBT, NBT EVO y EntryNav2 (V, confirmación externa). La prueba en un vehículo (C) sigue pendiente. SCR/IBS/CDS simulados, decodificadores y parser de averías probados. Companion compilado, no ejecutado con teléfono asociado (Manager ≥0.8.0). Diagnóstico depende de bridge runner 1.26 y ruta DME mediante ENET/gateway o MOST. SDK NBT no ofrece pantalla dividida/barra iDrive; usa línea de estado Manager. 485 comprobaciones unitarias,17 pruebas inicio/política/paquetes locales; CI configurada, no ejecutada. Velocidad desconocida no equivale a estacionado.

| Head unit | Package | D | B | V | C |
| --- | --- | --- | --- | --- | --- |
| NBT / iDrive 4 / x86 (`NBT_…`) | `healthstudio-0.4.1-x86.nbt` | ✅ CPU | ✅ | V (external) | — |
| NBT EVO / iDrive 6 / ARMv7 (`NBTevo_…`) | `healthstudio-0.4.1.nbt` | ✅ | ✅ | V (external) | — |
| EntryNav2 | — | — | — | V (external) | — |

[Compatibilidad y verificación](../compatibility.md) · [Evidence](../evidence/) · [Car validation](../car-validation.md)

## Inicio rápido (escritorio, sin vehículo)

```sh
git clone https://github.com/yuanweize/nbt-health-studio && cd nbt-health-studio
tools/dev.sh bootstrap
tools/dev.sh image
tools/dev.sh test
tools/dev.sh shots
tools/dev.sh run demo-parked
tools/dev.sh demo
```

Bootstrap obtiene SDK/Manager y toolchain fijados; image prepara Docker Linux en macOS/Windows; test incluye 485 comprobaciones +19 pruebas; shots genera capturas; run usa X11/XQuartz; demo genera vídeos EN/ZH. Flechas = inclinar, Enter = pulsar, Retroceso = BACK, Tab = OPTION, Esc = salir. `NBT_SETTING_SOURCE` incluye `demo-nodata`, `demo-stale`, `demo-cardata`; `demo-std` simula NBT clásico sin definiciones. Repetir sesión: `NBT_HS_REPLAY=path/to/session-0001.csv` con `demo`. Informe: `python3 tools/hs_report.py <folder> -o report.html`.

## Instalar en la unidad multimedia

NBT Manager debe estar instalado y funcional ([guía](https://nbtfoundry.github.io/install.html)) y las aplicaciones habilitadas. **Estacione antes de instalar.** Para el uso normal, instale la beta comunitaria v0.4.1 desde Apps en el teléfono: no hace falta clave de desarrollador. Solo para la compilación independiente de desarrollador descargue el paquete adecuado, SHA256SUMS y developer-public.pem; compruebe el hash e importe la clave pública desde Car › Manage › Developer keys › Pick a key file; confirme la misma huella en la unidad. Abra App Manager (NBT: MENU › Multimedia › App Manager), envíe el .nbt desde el teléfono y apruebe en pantalla. Manager comprueba el paquete antes de mostrar la aplicación.

```sh
shasum -a 256 -c SHA256SUMS --ignore-missing
tools/dev.sh modules && tools/dev.sh package ~/.nbt/your-key.pem
```

**No mezcle canales de firma.** La v0.4.1 comunitaria tiene secuencia 4001, la de desarrollador 5. Actualice la versión comunitaria desde Apps, no con el paquete de desarrollador. Desinstalar elimina los datos locales. Para volver atrás, mantenga el mismo canal de firma y use Manager 0.55.0 o posterior; versiones anteriores pueden rechazar paquetes antiguos.

## Ajustes

Cambiar desde NBT Manager en el teléfono; casi todo se aplica al momento, fuente al reiniciar. `cardata` no envía peticiones diagnósticas, `auto` combina CDS y diagnóstico. Ritmo reducido en marcha.

| Ajustes | Opciones |
| --- | --- |
| `source` | `auto`, `cardata`, `demo`, `demo-parked`, `demo-std`, `demo-warning` |
| profile | `auto`, `f1x-n57`, `f11-n57-scr` |
| units / boost | metric / imperial; bar/kPa/psi |
| start / set | overview/essential/advanced; engine/diesel/thermal/electrical/scr |
| display | auto/day/night |
| diagnosis | gentle 2/s → 1/s; normal 4/s → 2/s |
| maintenance / history / manufacturer values / debug log | oil-service km; history; manufacturer values; debug log |

## Privacidad y seguridad

Datos locales en carpeta privada, sin VIN, posición, cuentas ni nube. Solo clases `read`/`codes`, nunca `clear`/`control`/`drive`; únicamente peticiones `22`, `01`, `03`, `07`, `19`. Pruebas imponen ambas restricciones. Reduce ritmo en marcha y cede ante otro equipo.

[Privacidad y seguridad](../safety.md) · [Privacy](../privacy.md) · [Disclaimer](../../DISCLAIMER.md)

## FAQ

**Hardware adicional?** CDS no; la respuesta DME sin ENET depende del túnel MOST. **No admitido?** La ECU indica que no lo ofrece. **Experto bloqueado?** Vehículo en marcha o velocidad desconocida. **Borrar averías?** No. **Sustituye ISTA/taller?** No; umbrales orientativos, siga avisos del vehículo. **Actualizar firmware?** Retirar Manager antes del firmware BMW y reinstalar después.

## Documentación y contribución

[Architecture](../architecture.md) · [ADR](../adr/) · [Data catalog](../data-catalog.md) · [Compatibility](../compatibility.md) · [Car validation](../car-validation.md) · [Development](../development.md) · [Release](../release.md) · [Community submission](../community-submission.md) · [Engineering log](../engineering-log.md) · [Agent guide](../agent-guide.md) · [User guide](../user-guide.md)

[CHANGELOG](../../CHANGELOG.md) · [ROADMAP](../../ROADMAP.md) · [CONTRIBUTING](../../CONTRIBUTING.md) · [SECURITY](../../SECURITY.md) · [ACKNOWLEDGMENTS](../../ACKNOWLEDGMENTS.md) · [AGENTS](../../AGENTS.md)

## Licencia

Copyright (c) 2026 NBT Health Studio contributors. Mozilla Public License 2.0. Partes de NBTFoundry/template MPL-2.0; LVGL MIT, Montserrat/Noto Sans CJK OFL-1.1, picolibc BSD, NBT App SDK MPL-2.0 y demás conservan sus licencias. Se agradecen correcciones de hablantes nativos.

[LICENSE](../../LICENSE) · [NOTICE](../../legal/NOTICE.txt) · [NBTFoundry/template](https://github.com/NBTFoundry/template) · [ACKNOWLEDGMENTS](../../ACKNOWLEDGMENTS.md)
