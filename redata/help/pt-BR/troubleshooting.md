---
title: Solução de problemas
order: 910
translation-of: 1d550d0ce6fb
---

# Solução de problemas <!-- #troubleshooting -->

O que fazer quando o wkbai não abre, tem algo errado na imagem, roda devagar ou trava.

## O wkbai não abre <!-- #wkbai-doesnt-start -->

- **“O arquivo ‘data.bcp’ não foi encontrado”:** o wkbai não sabe onde está o jogo. Defina `gamePath` em `wkconfig.json` ([instalar o wkbai](install.md#when-wkbai-cant-find-the-game)).
- **“Não foi possível ler o arquivo de configurações wkconfig.json:”** o arquivo de configurações tem um erro, muitas vezes uma vírgula, aspas ou uma chave que ficou faltando depois que você o editou. A mensagem diz onde. Corrija-o ou exclua `wkconfig.json`: o wkbai abre então com as configurações padrão e grava um arquivo novo. Você perde as suas configurações e teclas, e o wkbai procura o jogo de novo.
- **Ele fecha logo, sem nenhuma mensagem:** olhe o [registro](#the-log) na janela de texto e veja se há erros em `wkconfig.json`, como acima.
- **Ele abre na placa de vídeo errada** ou não abre desde que você mudou o [Renderizador](options/system.md#renderer): abra `wkconfig.json` e defina `"diligentBackend": "d3d12"` (ou `"vulkan"`) para escolher o renderizador e `adapterIndex` para escolher a placa ([configurações sem menu](options/config-file.md#adapterindex)).

## Problemas gráficos <!-- #graphics-problems -->

- **“Placa de vídeo perdida”:** a placa de vídeo parou (o driver foi reiniciado ou a placa travou), e o wkbai não consegue continuar desenhando. Por isso, ele avisa e fecha, em vez de travar. O registro informa o motivo dado pelo Windows. Se acontecer de novo, reduza as configurações gráficas ou atualize o driver de vídeo. (Direct3D 12.)
- **Problemas com um dos renderizadores** (áreas pretas, imagem piscando, uma falha ao carregar um mapa): alterne entre Direct3D 12 e Vulkan em [Opções > Sistema](options/system.md#renderer) e reinicie. Atualize também o driver de vídeo.
- **Texturas do solo pretas ou erradas:** o wkbai pode estar confundindo o jogo com o *Warrior Kings* original. Defina `"gameVersion": 2` em `wkconfig.json` ([gameVersion](options/config-file.md#gameversion)).
- **Imagem borrada numa tela de alta resolução:** ligue [Resolução total da tela (DPI alto)](options/system.md#full-display-resolution-high-dpi) e ajuste [Tamanho da interface](options/system.md#interface-size), se a interface ficar pequena demais.
- **Imagem cortada em faixas:** ligue [V-sync](options/system.md#v-sync).
- **Algo está diferente do original:** com [enhancedGraphics](options/config-file.md#enhancedgraphics) definido como `false`, o jogo é desenhado como no original, sem os efeitos do wkbai.

## O jogo está lento <!-- #the-game-runs-slowly -->

- Ligue [Mostrar FPS](options/system.md#show-fps) para ver a taxa de quadros.
- Reduza primeiro as configurações gráficas mais pesadas: [em um computador mais lento](options/graphics/index.md#on-a-slower-computer) as lista em ordem. O [upscaling](options/graphics/anti-aliasing.md#upscaling-amd-fsr) é o que mais ajuda pelo menor custo.
- **A primeira inicialização e o primeiro carregamento de um mapa são lentos:** o wkbai prepara os shaders para a sua placa de vídeo uma vez, e de novo depois de uma atualização do driver ou de uma nova versão do wkbai; com a água no Ultra, isso pode levar vários minutos. Nas próximas vezes, ele abre muito mais rápido.
- **Um mapa demora para carregar:** [Estender o mapa](options/graphics/terrain-grass.md#extend-map) cria a terra além da borda do mapa, o que leva até cerca de 12 segundos no Ultra. [Guardar as terras distantes no disco](options/graphics/terrain-grass.md#keep-the-far-land-on-disk) acelera o próximo carregamento do mesmo mapa.
- **O jogo em si anda devagar** (as unidades se movem lentamente, a linha de velocidade mostra menos do que a velocidade que você escolheu): o computador não dá conta da simulação. Isso é raro, mesmo com oito jogadores; ajuda ter menos generais da IA.

## Quando o wkbai trava <!-- #when-wkbai-crashes -->

O wkbai grava um relatório da falha e diz onde ele está: um arquivo `crash-<date>-<time>.dmp` na pasta `crashes` da sua pasta pessoal, `%APPDATA%\wkbai\crashes` ([arquivos e pastas](files.md#your-own-folder)).

Para relatar uma falha:

1. Anote o que você estava fazendo: o mapa, a tela, a última ordem.
2. Anexe o arquivo `.dmp` e o [registro](#the-log).
3. Envie-os ao projeto do wkbai; `SOURCE.txt`, ao lado de `wkbai.exe`, diz onde ele fica.

O relatório contém o estado do programa no momento da falha, para o depurador de um programador. Não contém nenhum arquivo do jogo.

## O registro <!-- #the-log -->

A janela de texto que se abre com o wkbai mostra o registro: o que ele carrega, que pasta do jogo e que mods usa, as mensagens da busca de partidas e os erros. Fechar essa janela fecha o wkbai.

Para guardar o registro inteiro num arquivo, inicie o wkbai a partir de um prompt de comando na pasta dele:

```
wkbai.exe > wkbai-log.txt
```

O registro vai então para `wkbai-log.txt` em vez da janela, até o momento de uma falha.

## Outros problemas <!-- #other-problems -->

- **Um mod causa problemas:** desligue-o na [tela Mods](ui/frontend/mods.md) ou volte para a **Ordem original**.
- **As teclas não fazem o que deveriam:** use [Restaurar todos os padrões](options/controls/keyboard.md#reset-all-to-defaults) na página Teclado.
- **Você não consegue clicar nem mover a câmera durante uma cena da campanha:** o nível bloqueou a interface para a cena ([quando a interface está bloqueada](ui/hud/index.md#when-the-interface-is-locked)). O botão da janela da cena a libera; Esc continua abrindo o menu.
- **Os convidados não conseguem entrar na sua partida:** uma partida hospedada usa a porta de rede 1234, UDP ([hostPort](options/config-file.md#hostport)). O seu firewall precisa deixar o wkbai passar. Pela internet, sem um serviço de busca de partidas, a porta precisa chegar ao seu computador, o que pode exigir um redirecionamento no roteador. Veja [Multijogador](ui/frontend/multiplayer/index.md) e as opções [Online](options/online.md).
- **Um convidado cai da sala:** o anfitrião só vê a conexão do convidado terminar. O [registro](#the-log) no computador do convidado diz o motivo, numa linha que começa com `Lobby: left it:` (o botão Voltar, o mapa do anfitrião não baixado, a entrada recusada).
- **A ajuda mostra quadros vazios em vez de capturas de tela:** elas ainda não foram feitas no seu computador ([usar a ajuda](using-help.md#the-help-window)).
