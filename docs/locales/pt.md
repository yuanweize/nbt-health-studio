<!-- SPDX-License-Identifier: MPL-2.0 -->
<p align="center"><img src="../../release/icon.png" alt="" width="96"></p>

# NBT Health Studio — Português

[English](../../README.md) · [简体中文](../../README.zh-CN.md) · [Deutsch](de.md) · [Français](fr.md) · [Italiano](it.md) · [Español](es.md) · [日本語](ja.md) · [Čeština](cs.md) · [Português](pt.md) · [한국어](ko.md) · [Polski](pl.md) · [Русский](ru.md) · [繁體中文](zh-TW.md)

NBT Health Studio é uma aplicação independente e de código aberto (MPL-2.0) para NBT Manager. Mostra no ecrã iDrive o estado do veículo, valores e tendências, a bateria, o pós-tratamento de gases de escape diesel e a memória de avarias. O diagnóstico é estritamente de leitura; as vistas detalhadas e a leitura de avarias só estão disponíveis com o veículo estacionado. Apenas são apresentados dados realmente fornecidos pelas fontes do veículo.

Este guia está em português europeu. O idioma está disponível na versão candidata 0.5.0 ainda não publicada, com NBT Manager 0.56.0 ou posterior; as versões 0.4.x publicadas mantêm sete idiomas.

> A instalação é por conta e risco do utilizador: modificar a unidade principal pode torná-la inutilizável. A versão 0.3.0 foi compilada para NBT clássico (x86) e NBT EVO (ARMv7) e verificada em computador com dados simulados. Ainda não foi testada numa máquina virtual QNX ou num veículo real.


README completo localizado da v0.3.0, tradução a rever. **A interface portuguesa está na candidata v0.5.0 e não na versão v0.4.x publicada**; consulte a tabela de idiomas. Inglês e chinês simplificado são as referências mantidas. Não é um produto BMW, nem tem afiliação ou aprovação da BMW AG ou NBTFoundry. BMW, iDrive e NBT são marcas da BMW AG.

[Transferir (pré-lançamento)](https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1) · [Idiomas](README.md)

> v0.4.0: novos instrumentos desportivos e diagnóstico de desenvolvimento opcional só de leitura para o passageiro, ativado com o veículo parado. Sem pedidos adicionais. A galeria e o vídeo seguintes são de v0.3.0.
> v0.4.1: mantém os 256 registos válidos mais recentes de cada CSV de resumo; os anteriores são removidos na migração. Interface e permissões inalteradas.
> [Developer pre-release v0.4.1](https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.4.1) · [NBTFoundry community beta v0.4.1](https://github.com/NBTFoundry/community-apps/releases/tag/healthstudio-v0.4.1) · [Installation / 安装](../user-guide.md)

> [v0.4.0](https://github.com/yuanweize/nbt-health-studio/releases/tag/v0.4.0) · [SDK screenshots](../screens/v0.4.0/en/essential-motorway.png) · [EN/ZH release details](../../README.md#whats-new-in-v040)

[▶ v0.4.0 demo — English / 简体中文](https://github.com/yuanweize/nbt-health-studio/issues/1#issuecomment-8042517871)

## Vídeo e galeria

Gravação da aplicação real de computador em inglês (2:16), dados simulados, não é um ensaio no carro. As imagens são capturas reais em inglês, não maquetes; as chinesas estão no README chinês. As vistas detalhadas só podem ser usadas com o carro estacionado.

https://github.com/user-attachments/assets/3b640143-1fd9-45dc-8e45-911816c11bd5

[English MP4](https://github.com/yuanweize/nbt-health-studio/releases/download/v0.3.0/healthstudio-0.3.0-demo-en.mp4) · [中文 MP4](https://github.com/yuanweize/nbt-health-studio/releases/download/v0.3.0/healthstudio-0.3.0-demo-zh.mp4) · [EN/ZH](https://github.com/yuanweize/nbt-health-studio/issues/1)

![NBT Health Studio](../screens/en/overview.png)

| **Visão geral e cobertura** | **Ocorrências** |
| --- | --- |
| ![Visão geral e cobertura](../screens/en/overview-standard.png) | ![Ocorrências](../screens/en/overview-warning.png) |
| **Bateria e carregamento** | **Pós-tratamento diesel** |
| ![Bateria e carregamento](../screens/en/battery.png) | ![Pós-tratamento diesel](../screens/en/diesel.png) |
| **Regeneração do DPF** | **Sistemas** |
| ![Regeneração do DPF](../screens/en/essential-regen.png) | ![Sistemas](../screens/en/systems-standard.png) |
| **Parâmetros diesel avançados** | **Tendências e referências** |
| ![Parâmetros diesel avançados](../screens/en/advanced-diesel-regen.png) | ![Tendências e referências](../screens/en/trends.png) |
| **Explicação da avaria** | **Fontes e perfil** |
| ![Explicação da avaria](../screens/en/faults-explain.png) | ![Fontes e perfil](../screens/en/sources.png) |
| **Dados desatualizados** | **Bloqueio em movimento** |
| ![Dados desatualizados](../screens/en/essential-stale.png) | ![Bloqueio em movimento](../screens/en/locked-while-moving.png) |

[简体中文](../../README.zh-CN.md) · [GL](../screens/desktop-app-gl.png) · [NBT CPU](../screens/desktop-app-cpu-frames.png)

## Funcionalidades

- **Visão geral:** resultado com cobertura (ex. 10/12) dos doze sistemas: motor, ar/sobrealimentação, combustível, arrefecimento, lubrificação, escape/DPF, SCR/AdBlue, elétrico, transmissão, chassis, climatização, veículo. Cor, forma e barra distinguem verificado, parcial, desatualizado, sem dados, não monitorizado e ocorrências. Valores essenciais em falta nunca são apresentados como verificados.
- **Essencial:** conta-rotações com zona vermelha, mudança, velocidade, temperatura do líquido e óleo, tensão, combustível e indicação de regeneração DPF, em tamanho legível.
- **Avançado:** oito valores, minigráficos, mínimo/máximo de sessão e referências; cinco grupos motor, diesel, térmico, elétrico e SCR. Premir para mudar.
- **Bateria e carregamento** (estacionado): carga e saúde, carga medida por sensor de corrente ou estimada por tensão, corrente, temperatura, carga alternador, tensão mínima e gráfico de dez minutos.
- **Diesel** (estacionado): carga DPF da DDE ou fração do intervalo habitual de regenerações, histórico com prova (contador, indicador ou temperatura); nível, autonomia, temperatura, pressão, redução NOx SCR/AdBlue quando disponíveis.
- **Sistemas:** esquema ar exterior → admissão → turbo → motor → escape → DPF → SCR e combustível, arrefecimento, bateria, óleo, transmissão/chassis; estado e prova de equipamento, não desenho específico do veículo.
- **Tendências e Especialista:** dez minutos, intervalos sem dados recentes, limites indicativos e tendência de cinco minutos. Especialista (estacionado) mostra unidades, qualidade (direto/calculado/desatualizado/indisponível/não suportado/reprodução), idade, caminho exato (`UDS 22 F405 · DME/DDE 12`), estatísticas.
- **Memória de avarias** (estacionado): OBD 03/07 e sete unidades UDS 19 02, explicação, estado, sistema e direção da verificação, nunca instrução de trocar peças. Não apaga avarias.
- **Viagens, histórico e manutenção:** sessões, viagens, regenerações, lembretes próprios de óleo e líquido dos travões (não BMW CBS). QR e Markdown offline, relatório HTML com gráficos `tools/hs_report.py`.
- **Fontes e perfis:** `auto` sem suposições, `f1x-n57` (F10/F11 N57), `f11-n57-scr` (F11 530d xDrive com SCR identificado em ferramenta de oficina). Descoberta acrescenta provas. Companion local no telefone: cobertura, valores/qualidade/tendências, diesel, bateria, busca e explicações de avarias, viagens, sessões e perfil.
- Sete idiomas de UI, temas BMW/MINI/Supra, unidades métricas/imperiais, bar/kPa/psi, dia/noite.

## Fontes de dados

- CDS `car-data`: 13 nomes, rpm, temperaturas, binário, velocidade, mudança, odómetro, travão de estacionamento, bateria, combustível/autonomia, temperatura exterior, TPMS, motor. Sem VIN ou localização; formatos EVO não verificados no NBT clássico.
- `diag` UDS `22 F4xx` ou OBD 01: carga, sobrealimentação (MAP−baro), objetivo, MAF, pressão rail, combustível, EGT, pressão/temperaturas DPF, tensão, MIL. Só valores indicados no mapa de suporte ECU.
- Fabricante `22`: distâncias de regeneração e temperatura entrada DPF, alvo de sobrealimentação (DDE 7.x/N57), óleo 8HP. Experimental segundo nf-gauges: tenta uma vez, abandona se recusado. SCR PID `85`/`9B`: apenas byte de nível quando suportado.
- CSV `files`: outros valores SCR, IBS e DPF. Modelo `examples/definitions/scr-ibs-template.csv` com identificadores que o proprietário deve verificar.
- Memória UDS `19 02 0D` e OBD `03`/`07`: DME/DDE 12, EGS 18, VTG 19, DSC 29, CAS/FEM 40, KOMBI 60, IHKA 78. Só estacionado, textos proprietários BMW não incluídos.

[Fontes de dados](../data-catalog.md)

## Compatibilidade e verificação

D = computador simulado; B = compilado para destino, SDK `check_module.py`, assinatura e `nbt-verify`; V = QNX VM/simulador NBTFoundry (QNX SDP 6.5 licenciado; simulador requer ainda Linux x86-64 e firmware próprio); C = carro. O responsável pelo NBTFoundry confirmou instalação, arranque, apresentação e encerramento da versão comunitária v0.4.1 no simulador NBT, NBT EVO e EntryNav2 (V, confirmação externa). Falta a verificação num veículo real (C). SCR/IBS/CDS simulados, descodificadores e parser de falhas verificados. Companion compilado mas não testado com telefone emparelhado (Manager ≥0.8.0). Diagnóstico depende de bridge runner 1.26 e caminho DME ENET/gateway ou MOST. Sem split-screen/barra iDrive no SDK NBT; linha de estado Manager. 485 controlos unitários,19 testes locais de arranque/política/pacote; CI configurada, ainda não executada. Velocidade desconhecida não significa estacionado.

| Head unit | Package | D | B | V | C |
| --- | --- | --- | --- | --- | --- |
| NBT / iDrive 4 / x86 (`NBT_…`) | `healthstudio-0.4.1-x86.nbt` | ✅ CPU | ✅ | V (external) | — |
| NBT EVO / iDrive 6 / ARMv7 (`NBTevo_…`) | `healthstudio-0.4.1.nbt` | ✅ | ✅ | V (external) | — |
| EntryNav2 | — | — | — | V (external) | — |

[Compatibilidade e verificação](../compatibility.md) · [Evidence](../evidence/) · [Car validation](../car-validation.md)

## Início rápido (computador, sem carro)

```sh
git clone https://github.com/yuanweize/nbt-health-studio && cd nbt-health-studio
tools/dev.sh bootstrap
tools/dev.sh image
tools/dev.sh test
tools/dev.sh shots
tools/dev.sh run demo-parked
tools/dev.sh demo
```

Bootstrap obtém SDK/Manager e toolchain fixados, image prepara Docker Linux em macOS/Windows, test = 485 controlos +19 testes, shots gera imagens, run usa X11/XQuartz, demo cria vídeos EN/ZH. Setas = inclinar, Enter = premir, Backspace = BACK, Tab = OPTION, Esc = sair. `NBT_SETTING_SOURCE` também aceita `demo-nodata`, `demo-stale`, `demo-cardata`; `demo-std` simula NBT clássico sem definições. Reprodução `NBT_HS_REPLAY=path/to/session-0001.csv` com `demo`; relatório `python3 tools/hs_report.py <folder> -o report.html`.

## Instalação na unidade principal

NBT Manager instalado e funcional ([guia](https://nbtfoundry.github.io/install.html)), aplicações autorizadas. **Estacione antes de instalar.** Na utilização normal, instale a beta v0.4.1 assinada pela comunidade no separador Apps do telefone; não é necessária chave de programador. Só para a versão independente de programador, obtenha o pacote adequado, SHA256SUMS e developer-public.pem, verifique o hash e adicione a chave pública em Car › Manage › Developer keys › Pick a key file; confirme a mesma impressão digital no veículo. Abra App Manager (NBT: MENU › Multimedia › App Manager), envie .nbt do telefone e confirme no ecrã. Manager verifica o pacote antes de apresentar a aplicação.

```sh
shasum -a 256 -c SHA256SUMS --ignore-missing
tools/dev.sh modules && tools/dev.sh package ~/.nbt/your-key.pem
```

**Não misture canais de assinatura.** A v0.4.1 comunitária tem sequência 4001, a versão de programador 5. Atualize a versão comunitária através de Apps, não com o pacote de programador. A remoção elimina dados locais. Para regressar a uma versão anterior, mantenha o mesmo canal de assinatura e utilize Manager 0.55.0 ou posterior; versões anteriores podem recusar pacotes antigos.

## Definições

Alterar no NBT Manager do telefone; a maioria aplica imediatamente, fonte no próximo arranque. `cardata` não envia pedidos de diagnóstico; `auto` combina CDS e diagnóstico. Menor frequência em movimento.

| Definições | Opções |
| --- | --- |
| `source` | `auto`, `cardata`, `demo`, `demo-parked`, `demo-std`, `demo-warning` |
| profile | `auto`, `f1x-n57`, `f11-n57-scr` |
| units / boost | metric / imperial; bar/kPa/psi |
| start / set | overview/essential/advanced; engine/diesel/thermal/electrical/scr |
| display | auto/day/night |
| diagnosis | gentle 2/s → 1/s; normal 4/s → 2/s |
| maintenance / history / manufacturer values / debug log | oil-service km; history; manufacturer values; debug log |

## Privacidade e segurança

Pasta privada na unidade, sem VIN, posição, conta ou cloud. Apenas `read` e `codes`, nunca `clear`, `control` ou `drive`; pedidos `22`, `01`, `03`, `07`, `19`. Testes impõem os limites. Reduz frequência em movimento, recua perante outro aparelho de diagnóstico.

[Privacidade e segurança](../safety.md) · [Privacy](../privacy.md) · [Disclaimer](../../DISCLAIMER.md)

## FAQ

**Hardware adicional?** CDS não; DME sem ENET depende de MOST. **Não suportado?** A ECU declarou ausência. **Especialista bloqueado?** Em movimento ou velocidade desconhecida. **Apagar avarias?** Não. **Substitui ISTA/oficina?** Não, referências genéricas, siga avisos do veículo. **Atualização firmware?** Remover Manager antes de atualização BMW, reinstalar depois.

## Documentação e contribuição

[Architecture](../architecture.md) · [ADR](../adr/) · [Data catalog](../data-catalog.md) · [Compatibility](../compatibility.md) · [Car validation](../car-validation.md) · [Development](../development.md) · [Release](../release.md) · [Community submission](../community-submission.md) · [Engineering log](../engineering-log.md) · [Agent guide](../agent-guide.md) · [User guide](../user-guide.md)

[CHANGELOG](../../CHANGELOG.md) · [ROADMAP](../../ROADMAP.md) · [CONTRIBUTING](../../CONTRIBUTING.md) · [SECURITY](../../SECURITY.md) · [ACKNOWLEDGMENTS](../../ACKNOWLEDGMENTS.md) · [AGENTS](../../AGENTS.md)

## Licença

Copyright (c) 2026 NBT Health Studio contributors. Mozilla Public License 2.0. Partes NBTFoundry/template MPL-2.0; LVGL MIT, Montserrat/Noto Sans CJK OFL-1.1, picolibc BSD, NBT App SDK MPL-2.0 e outros mantêm licenças próprias. Contribuições e revisão de falantes nativos são bem-vindas.

[LICENSE](../../LICENSE) · [NOTICE](../../legal/NOTICE.txt) · [NBTFoundry/template](https://github.com/NBTFoundry/template) · [ACKNOWLEDGMENTS](../../ACKNOWLEDGMENTS.md)
