---
title: Teclas
order: 70
translation-of: 3519353677ce
---

# Teclas <!-- #keys -->

Cada tecla abaixo é uma **ação de tecla**: ela tem até duas teclas, e ambas podem ser mudadas (veja [Mudar as teclas](#changing-the-keys)). As tabelas mostram o padrão, nos mesmos grupos da página **Opções > Controles > Teclado**. As teclas marcadas com *segurar* funcionam enquanto você as segura; as outras agem uma vez a cada toque.

“Onde” diz quando uma tecla funciona: **sempre** (em uma partida, em uma gravação ou nos menus sobre elas), **jogo** (jogando, não em uma gravação), **editor** ou **gravação**.

## Câmera <!-- #camera -->

| Ação | Teclas | Onde | Faz |
|---|---|---|---|
| Rolar para a frente | Seta para cima, W | sempre, *segurar* | Move a câmera na direção em que ela olha |
| Rolar para trás | Seta para baixo, S | sempre, *segurar* | Para trás |
| Rolar para a esquerda | Seta esquerda, A | sempre, *segurar* | Para a esquerda |
| Rolar para a direita | Seta direita, D | sempre, *segurar* | Para a direita |
| Rolar mais rápido | Shift esquerdo, Shift direito | sempre, *segurar* | A rolagem e os passos da roda do mouse, três vezes mais rápidos (opção) |
| Girar a câmera | 0 (teclado numérico) | sempre, *segurar* | Mova o mouse para girar, como com o botão do meio |
| Ir até a seleção | Espaço | jogo | De novo: a próxima unidade selecionada; uma formação conta como uma parada |

Veja [Câmera](camera.md).

## Seleção e ordens <!-- #selection-and-orders -->

| Ação | Teclas | Onde | Faz |
|---|---|---|---|
| Próxima ordem no cursor | E | jogo | A próxima ordem possível sob o mouse ([Cursores](../ui/hud/cursors.md#more-than-one-order)) |
| Destruir a seleção | Delete | jogo | Destrói o que está selecionado, na hora (no editor de mapas: remove, e dá para desfazer) |
| Girar a construção a ser colocada (esquerda) | [ | jogo | Um quarto de volta |
| Girar a construção a ser colocada (direita) | ] | jogo | Um quarto de volta para o outro lado |
| Selecionar uma aldeia | V | jogo | De novo: a próxima |
| Selecionar um camponês ocioso | I | jogo | De novo: o próximo |
| Selecionar um sacerdote, druida, súcubo ou sapador | X | jogo | De novo: o próximo |
| Selecionar um quartel | B | jogo | De novo: o próximo |
| Selecionar um estábulo | L | jogo | De novo: o próximo |
| Selecionar uma construção econômica | K | jogo | De novo: a próxima |
| Selecionar o solar, a torre de menagem, o castelo ou o palácio | M | jogo | De novo: o próximo |
| Selecionar uma construção em chamas | Z | jogo | De novo: a próxima |
| Selecionar um batedor ou espião | N | jogo | De novo: o próximo |
| Selecionar um carroção de suprimentos | C | jogo | De novo: o próximo |
| Selecionar um entreposto comercial | T | jogo | De novo: o próximo |
| Selecionar uma torre ou um forte | Y | jogo | De novo: o próximo |
| Selecionar um porto | U | jogo | De novo: o próximo |
| Mostrar um local de interesse | J | jogo | De novo: o próximo (a câmera vai até lá; nada é selecionado) |
| Seguir | F | jogo, *segurar* | Clique com o botão direito em uma unidade para segui-la |
| Proteger | G | jogo, *segurar* | Clique com o botão direito em uma unidade ou construção para protegê-la |
| Parar | H | jogo | Para a seleção |
| Patrulhar | R | jogo, *segurar* | Botão direito: patrulhar até ali; com Shift: mais um ponto |
| Ir ao último aviso | Home | jogo | A câmera vai até o aviso mais recente; de novo, até o anterior (até quatro) |

As teclas de seleção escolhem primeiro o que está mais perto da câmera; veja [Teclas de seleção](selection.md#selection-keys). Ordens: [Ordens](orders.md).

## Grupos de controle <!-- #control-groups -->

| Ação | Teclas | Onde |
|---|---|---|
| Salvar o grupo de controle 1 ... 9 | Ctrl+1 ... Ctrl+9, Ctrl+1 ... Ctrl+9 (teclado numérico) | jogo |
| Salvar o grupo de controle 0 | Ctrl+0 | jogo |
| Selecionar o grupo de controle 1 ... 9 (duas vezes: ir até lá) | 1 ... 9, 1 ... 9 (teclado numérico) | jogo |
| Selecionar o grupo de controle 0 (duas vezes: ir até lá) | 0 | jogo |

Cada número de grupo é uma ação própria (20 ao todo). Veja [Grupos de controle](selection.md#control-groups).

## Jogo <!-- #game -->

| Ação | Teclas | Onde | Faz |
|---|---|---|---|
| Menu do jogo | Esc | sempre | Abre o menu do jogo; pausa uma partida de um jogador |
| Opções | F10 | sempre | Abre as Opções sobre o jogo; Voltar leva ao menu do jogo. Pausa uma partida de um jogador |
| Chat | Tab, Enter | sempre | Abre a linha de chat no multijogador ([Chat](../ui/hud/chat.md)) |
| Pausa | P | jogo | Pausa ou continua. Também inicia uma partida que [começou em pausa](../ui/frontend/skirmish/settings.md#start-paused). Em uma partida multijogador, só enquanto você ainda tem [tempo de pausa](../ui/frontend/multiplayer/host.md#pause-time) |
| Jogo mais rápido | + (teclado numérico) | jogo | Dobra a velocidade (não em uma partida multijogador) |
| Jogo mais lento | − (teclado numérico) | jogo | Reduz a velocidade à metade (não em uma partida multijogador) |
| Objetivos da missão | O | jogo | Abre ou fecha a janela de objetivos, nos níveis que têm uma |
| Controle por agente: assumir o comando | Ctrl+Alt+F12 | sempre | Retoma o comando de um agente; de novo: devolve ([Controle por agente](developer-tools.md#agent-control)) |

## Janelas e ferramentas <!-- #windows-and-tools -->

| Ação | Teclas | Onde | Faz |
|---|---|---|---|
| Mostrar ou ocultar a interface | F3 | sempre | [Ocultar a interface](../ui/hud/index.md#hiding-the-interface) |
| Ajuda sobre o que está sob o cursor | F1 | sempre | [Como usar a ajuda](../using-help.md) |
| O que é isto? (depois clique em algo) | Shift+F1 | sempre | [Como usar a ajuda](../using-help.md#whats-this) |
| Estatísticas | F6 | sempre | [Estatísticas](../ui/hud/chronicle.md#statistics) |
| Linha do tempo | F7 | sempre | [Linha do tempo](../ui/hud/chronicle.md#timeline) |
| Tempos de quadro | Ctrl+F12 | sempre | [Tempos de quadro](developer-tools.md#frame-timings) |
| Editor de mapas | F8 | jogo | Abre ou fecha o editor de mapas: um jogador, só em níveis abertos para edição |

## Editor de mapas (F8) <!-- #map-editor-f8 -->

| Ação | Teclas | Onde |
|---|---|---|
| Desfazer | Ctrl+Z | editor |
| Refazer | Ctrl+Y, Ctrl+Shift+Z | editor |
| Mover os objetos selecionados | G | editor |
| Girar os objetos selecionados | R | editor |
| Girar de volta os objetos selecionados | Shift+R | editor |

Sobre o editor em si, veja [o editor de mapas](help:ui/editor).

## Gravações <!-- #replays -->

| Ação | Teclas | Onde |
|---|---|---|
| Pausar ou reproduzir | P | gravação |
| Mostrar o registro | L | gravação |
| Mais rápido | + (teclado numérico) | gravação |
| Mais devagar | − (teclado numérico) | gravação |

Veja [Controles da gravação](../ui/hud/replay-controls.md).

## Teclas de trapaça (só no modo de trapaça) <!-- #cheat-keys-cheat-mode-only -->

| Ação | Teclas | Onde |
|---|---|---|
| Janela do servidor | Ctrl+F1 | jogo, trapaças |
| Depurador | F2 | jogo, trapaças |
| Painel do ambiente | F9 | jogo, trapaças |

Só funcionam em partidas de um jogador com o modo de trapaça ligado; veja [Ferramentas de desenvolvedor e de trapaça](developer-tools.md).

## Teclas com Ctrl, Shift ou Alt <!-- #keys-with-ctrl-shift-or-alt -->

- Uma ação de tecla **pressionada uma vez** exige exatamente suas teclas modificadoras: com Shift pressionado, **E** não é “Próxima ordem no cursor” e **1** não é “Selecionar o grupo de controle 1”.
- Uma ação de tecla **segurada** (as teclas da câmera, F, G, R) exige pelo menos suas teclas modificadoras; assim, você pode rolar com Shift pressionado para ir mais rápido.
- Uma tecla modificadora sozinha (Shift esquerdo para “Rolar mais rápido”) funciona com qualquer outra tecla pressionada.
- Enquanto você digita (na linha de chat, um nome), nenhuma ação de tecla funciona.

## Mudar as teclas <!-- #changing-the-keys -->

Em **Opções > Controles > Teclado**, cada ação tem dois campos de tecla:

1. Clique em um campo; ele espera por uma tecla.
2. Pressione a tecla, com Ctrl, Shift ou Alt se quiser. Uma tecla modificadora pressionada e solta sozinha passa a ser a própria tecla. **Esc** cancela.
3. Se outra ação usa essa tecla em um lugar onde as duas funcionam, o jogo pergunta antes.

Cada ação pode voltar ao padrão; todas de uma vez também. As teclas mudadas ficam guardadas com suas configurações (em `keyBindings` no `wkconfig.json`).

> wkbai: as letras do original foram mantidas (as teclas de atalho do conjunto de regras: V, I, X, B, L, K, M, Z, N, C, T, Y, U, J, além de E, F, G, H, O, P, R, Espaço, Home). O wkbai acrescenta o resto, permite mudar todas as teclas e dá a cada ação dois campos. O Q do original (“ignorar a verificação de distância”) não existe no wkbai: não se sabe o que ele fazia.
