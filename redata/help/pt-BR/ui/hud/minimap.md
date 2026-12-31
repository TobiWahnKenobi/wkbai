---
title: Minimapa
order: 50
translation-of: a2500c757276
---

# Minimapa <!-- #minimap -->

![O painel do minimapa, com os quatro botões em arco e um ponto vermelho de alerta](shot:hud-minimap)

O painel redondo no canto inferior direito contém um mapa de toda a área jogável, com o norte no alto.

## O que ele mostra <!-- #what-it-shows -->

- **O terreno:** a imagem do próprio mapa. Com o tempo ligado, a neve e o gelo também aparecem nele.
- **A névoa de guerra:** onde nenhuma unidade sua enxerga, o mapa fica mais escuro (com a névoa de guerra ligada; veja [Névoa de guerra](help:mechanic/fog-of-war)).
- **Unidades e construções** como quadradinhos na cor do jogador; os das construções são maiores. Árvores e outros recursos neutros aparecem em verde-escuro; uma floresta aparece como uma mancha verde-escura, um ponto para cada ponto do minimapa, branca quando as árvores estão cobertas de neve.
- **Inimigos na névoa:** as unidades inimigas que você não vê não aparecem; as construções inimigas aparecem onde você as viu pela última vez.
- **Um inimigo disfarçado** aparece na sua própria cor, tal como parece a você.

Um mapa que não é quadrado fica no meio do quadrado, com faixas escuras nas laterais, como no original.

## O marcador da câmera <!-- #the-camera-marker -->

Uma seta branca fica onde está a câmera e aponta para onde ela olha.

## Mover a câmera <!-- #moving-the-camera -->

- **Clique** no minimapa: a câmera vai até esse ponto. Ela desliza até lá em cerca de um terço de segundo; com **Encaixe da câmera** ligado ([opção](help:option/cameraSnapping)), salta para lá na hora.
- **Segure e arraste** no minimapa: a câmera acompanha o mouse.
- Um clique nas faixas escuras de um mapa que não é quadrado vai até a borda mais próxima.

Um clique no minimapa nunca seleciona nem ordena nada.

## Os quatro botões <!-- #the-four-buttons -->

Quatro arcos ao redor do mapa são botões. Um arco com **borda verde** está ligado.

| Arco | Botão | O que faz |
|---|---|---|
| Esquerda | **Unidades militares** | Mostra ou oculta os soldados no mapa. |
| Embaixo | **Unidades civis** | Mostra ou oculta os camponeses e os outros civis. |
| Direita | **Recursos** | Mostra ou oculta as árvores, as minas e os outros recursos. |
| Em cima | **Atividades dos camponeses** | Abre os tubos de [atividades dos camponeses](peasant-activity.md) acima do minimapa. Cada clique avança um passo: fechado, o tubo dos camponeses ociosos, os cinco tubos, fechado. |

É o conjunto de regras que define a que grupo cada coisa pertence. Ocultar um grupo só deixa o mapa mais limpo; nada muda no jogo.

## Sinais <!-- #pings -->

Um **anel branco que se fecha** sobre um lugar por um segundo e meio mostra aonde uma tecla acabou de levar você: uma [tecla de seleção](../../controls/selection.md#selection-keys) (V, I, B, …) ou **Home** (o último aviso).

## Alertas <!-- #alerts -->

O conjunto de regras avisa você no minimapa:

- **um quadrado que pisca:** algo está acontecendo naquele lugar por alguns segundos, por exemplo, uma unidade sua sob ataque (vermelho);
- **círculos que se fecham:** anéis que encolhem sobre um lugar, um após o outro, por exemplo, uma construção em chamas (laranja) ou algo avistado por um batedor ou uma torre (verde).

A cor é escolhida pelo script: vermelho, laranja, verde, amarelo, branco, azul ou a cor de um jogador. **Home** leva a câmera aos últimos quatro lugares de aviso, um por vez, a começar pelo mais recente.

> wkbai: os dois alertas de script do original foram mantidos; o tamanho e a velocidade exatos deles no minimapa do original não foram medidos.

## Marcadores de objetivo <!-- #objective-markers -->

Nos tutoriais e em alguns níveis da campanha, um **anel dourado que pulsa** marca o lugar de que trata um objetivo ou acompanha a unidade de que ele trata.

## Em uma gravação <!-- #in-a-replay -->

Uma gravação marca seus acontecimentos no minimapa por algum tempo, com os ícones do próprio jogo: espadas cruzadas para uma batalha, uma máquina de cerco, uma espada para uma incursão, uma construção para um novo povoado, um fogo que tremula para uma construção destruída, uma cruz vermelha que pisca para um jogador derrotado. O ícone de um combate pulsa enquanto ele dura. Veja [Controles da gravação](replay-controls.md).
