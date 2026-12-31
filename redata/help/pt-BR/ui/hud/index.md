---
title: A tela de jogo
order: 10
translation-of: b824286c97cd
---

# A tela de jogo <!-- #the-in-game-screen -->

![A tela inteira em uma escaramuça, com um camponês selecionado](shot:hud-overview)

O campo de batalha ocupa a janela inteira. A interface fica nas bordas, para deixar o meio livre.

## As partes <!-- #the-parts -->

| Onde | O quê | Página |
|---|---|---|
| Ao longo do alto | **A barra superior.** À esquerda: Configurações, Objetivos da missão, Diplomacia global, Diplomacia e Tributos. À direita: sua cor, população, comida, madeira e ouro. | [Barra superior](top-bar.md) |
| Abaixo da barra superior, à esquerda | **A linha de velocidade:** a velocidade do jogo ou “Em pausa”. | [Barra superior](top-bar.md#game-speed-line) |
| Abaixo da barra superior, à direita | **A linha do tempo atmosférico:** hora do dia, estação, tempo e temperatura, quando estão ligados. | [Barra superior](top-bar.md#weather-line) |
| No alto à direita, abaixo dos recursos | **O indicador de vento:** de onde o vento vem e com que força, quando a partida tem vento. | [Barra superior](top-bar.md#wind-gauge) |
| Abaixo da barra superior, no meio | **Avisos:** notícias da diplomacia e tributos, na cor do jogador de quem se trata. | [Bate-papo e avisos](chat.md#notices) |
| No alto à esquerda | **O menu de construção** (com um construtor selecionado) ou **os botões de treinamento e pesquisa** (com uma construção selecionada). | [Botões de comando](command-panel.md) |
| Embaixo à esquerda | **O painel de seleção:** a unidade ou construção selecionada girando na janela dele, os pontos de vida, o nome e os valores, com os botões de comando ao redor da borda. | [Painel de seleção](selection-panel.md) |
| Embaixo à esquerda, no painel de seleção | **O seletor de formação** (com uma formação selecionada). | [Botões de comando](command-panel.md#formation-buttons) |
| Embaixo à direita | **O minimapa** com seus quatro botões e, acima dele, os tubos de **atividades dos camponeses**. | [Minimapa](minimap.md), [Atividades dos camponeses](peasant-activity.md) |
| À esquerda, a um décimo da altura da tela | **As linhas do bate-papo** (multijogador). | [Bate-papo e avisos](chat.md) |
| No campo de batalha | Anéis de vida, barras de vida das construções, nomes dos heróis, círculos de alcance, bandeiras de ordem. | [No campo de batalha](world-markers.md) |
| Em qualquer lugar | **Janelas:** textos e instruções do jogo, objetivos da missão, as janelas de diplomacia, estatísticas e a linha do tempo. | [Janelas de texto](text-windows.md), [Janelas de diplomacia](diplomacy-window.md), [Estatísticas e linha do tempo](chronicle.md) |

O próprio ponteiro do mouse muda conforme o que um clique com o botão direito faria: veja [Cursores](cursors.md).

## Dicas de tela <!-- #tooltips -->

Deixe o mouse por um instante sobre qualquer botão, e uma dica mostra o nome dele. Os botões de comando dizem por que não podem ser usados agora (por exemplo, por falta de ouro), nas palavras do próprio conjunto de regras.

## Ocultar a interface <!-- #hiding-the-interface -->

**F3** (ação de teclado [Mostrar ou ocultar a interface](../../controls/keys.md#windows-and-tools)) oculta a barra superior, os dois painéis de baixo, o minimapa, os botões de comando, as barras de vida e os nomes dos heróis. Pressione de novo para trazê-los de volta. As janelas abertas, como a de estatísticas, continuam. Use isso para capturas de tela ou para assistir a uma batalha.

## Quando a interface está bloqueada <!-- #when-the-interface-is-locked -->

Durante algumas cenas da campanha e dos tutoriais (uma introdução, um final), o script do nível desliga a interface:

- a barra superior e os painéis somem;
- o jogo não aceita cliques nem teclas; por isso, você não pode selecionar, dar ordens nem mover a câmera;
- **Esc** ainda abre o menu do jogo, e a janela da própria cena continua recebendo cliques; assim, o botão OK dela devolve a interface.

Uma gravação nunca é bloqueada.

## Quadros por segundo <!-- #frames-per-second -->

Com **Mostrar FPS** ligado ([opção](help:option/showFps)), uma pequena caixa escura abaixo da linha de velocidade mostra a taxa de quadros e o tempo de quadro (“60 FPS 16,40 ms (p99 18,20)”). O segundo número é o tempo médio por quadro; p99 é o tempo dos quadros mais lentos.

## Controle por agente <!-- #agent-control -->

Quando um jogador tem o controle por agente ligado, todos os jogadores veem uma faixa dourada no alto, no centro: “[AGENT] Controle por agente ligado para:” e os nomes. Veja [Ferramentas de desenvolvimento e de trapaça](../../controls/developer-tools.md#agent-control).

## Tamanho da tela <!-- #screen-size -->

A interface é pensada para uma janela com 1024 pixels de largura ou mais. Em uma janela mais estreita, a barra superior encolhe para caber. **Tamanho da interface**, nas opções, muda a escala da interface inteira para telas de alta resolução.

> wkbai: a disposição do original foi mantida, com acréscimos do próprio wkbai: as linhas de velocidade e do tempo atmosférico, os nomes das unidades e a contagem de abates, o retrato giratório, as barras de vida das construções e a contagem das atividades dos camponeses em cores.
