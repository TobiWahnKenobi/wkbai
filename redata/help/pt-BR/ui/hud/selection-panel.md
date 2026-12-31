---
title: Painel de seleção
order: 30
translation-of: 23a471581f1c
---

# Painel de seleção <!-- #selection-panel -->

![O painel de seleção com um lanceiro selecionado](shot:hud-selection-panel-soldier)

O painel redondo no canto inferior esquerdo mostra a **primeira** unidade ou construção **selecionada**. Uma formação sua selecionada ocupa a janela com o [seletor de formação](command-panel.md#formation-buttons) e suas quatro formas, como no jogo original; com ele aparece só a linha da formação [acima do painel](#over-the-panel). Em uma gravação, em que o seletor não aceita ordens, e no caso da formação de outro jogador, uma formação de um só tipo mostra um de seus membros (a imagem, os pontos de vida e os valores dele), e uma formação de vários tipos mostra uma figura de cada tipo, lado a lado e um pouco sobrepostas, todas girando. Sem nada selecionado, o painel mostra **o que estiver sob o mouse**, seja seu ou do inimigo; assim, você pode avaliar um soldado inimigo colocando o mouse sobre ele.

Os [botões de comando](command-panel.md#knuckle-buttons) da seleção ficam ao redor da borda do painel.

## O retrato <!-- #the-portrait -->

A janela do painel mostra a unidade ou construção como um pequeno modelo 3D que gira devagar (uma volta a cada 12 segundos), no meio da rosácea de vidro. Um soldado fica centralizado pelo corpo; assim, uma lança comprida ou um estandarte não o empurra para o lado. A própria janela é desenhada como um vitral.

> wkbai: o retrato e o vidro precisam dos gráficos aprimorados; com o renderizador básico, a janela mostra só a arte do painel.

## Pontos de vida <!-- #hit-points -->

Abaixo do coração: **pontos de vida atuais / máximo de pontos de vida**, por exemplo “45/60”. Em uma construção, é a solidez dela, que cai conforme ela é danificada e queima.

## Nome, idade e abates <!-- #name-age-and-kills -->

O wkbai dá nome aos soldados cuja história registra:

- **o nome** abaixo da imagem da unidade na janela, com uma sombra para ser lido sobre o vidro. Um **herói** tem o nome em dourado, com “nome de origem: …” abaixo, seguido do nome de nascimento;
- abaixo dos pontos de vida, **a idade e os abates**: “Idade: 4:12, 7 abates +2”. A idade é contada em minutos de jogo, em dias quando dia e noite estão ligados, ou em anos (a partir de 25) com as estações. “+2” conta as construções que ele destruiu.

A idade é sempre a idade inteira da unidade: um jogo salvo a conserva. Para uma unidade de um jogo salvo antes de o wkbai registrar essas histórias, conta como nascimento o começo da partida.

Os camponeses não têm história. Veja [História das unidades e heróis](help:mechanic/unit-history).

## Experiência <!-- #experience -->

A experiência de um soldado preenche um **arco de 16 segmentos luminosos** no lado direito da janela. Cada segmento equivale a um dezesseis avos da experiência máxima que ele pode ganhar.

## As linhas de valores <!-- #the-stat-rows -->

As linhas à esquerda, cada uma com um ícone e um número, dependem do que é mostrado:

| Mostrado | Linhas |
|---|---|
| **Um soldado** | Escudo: a armadura frontal. Espada: o dano corpo a corpo (ausente em uma unidade que só atira). Arco: o dano dos projéteis, quando atira. |
| **Um mercador** | As mercadorias e o ouro que leva. |
| **Um camponês ou uma carroça** | A comida, a madeira, o ouro e a pedra que leva. |
| **Uma construção** | Só os pontos de vida. |

**Melhorias:** quando a sua pesquisa de armaduras ou armas aumenta o valor de um soldado, o número mostra a parte dela: “8+2” são 8 próprios e 2 da melhoria.

## Acima do painel <!-- #over-the-panel -->

Uma linha curta logo acima do painel:

- **uma formação** (ou um de seus membros): “Formação: 212 abates · herói: Sigurd o Valente”;
- **várias unidades selecionadas:** a que tem mais abates, “Destaque: Sigurd o Valente, 64 abates”.

## O que ele não mostra <!-- #what-it-doesnt-show -->

Um inimigo disfarçado (um espião vestido como um dos seus camponeses) não mostra nada: o painel o denunciaria.

![O painel com um camponês que leva madeira](shot:hud-selection-panel-peasant)
