---
title: Seleção
order: 30
translation-of: f289b9a1ba96
---

# Seleção <!-- #selecting -->

O que você seleciona recebe suas ordens. O [painel de seleção](../ui/hud/selection-panel.md) e os [botões de comando](../ui/hud/command-panel.md) correspondentes aparecem embaixo, à esquerda.

## Clicar <!-- #clicking -->

- **Clique** em uma unidade ou construção sua: só ela fica selecionada.
- **Shift + clique:** acrescenta à seleção. (Clicar com Shift em algo já selecionado o mantém.)
- **Clique no solo:** nada mais fica selecionado.
- Apontar para algo que você não pode selecionar (um inimigo, uma árvore) ainda o mostra no painel de seleção, desde que nada esteja selecionado.

## Todas do mesmo tipo <!-- #all-of-a-kind -->

Escolha todas as unidades de um tipo **a até 25 m** daquela em que você clica:

- **Clique duplo** em uma unidade: todas do mesmo tipo por perto.
- **Alguns soldados** (onde o conjunto de regras determina) funcionam ao contrário: **um** clique pega todos do mesmo tipo por perto; um clique duplo, só aquele.
- **Um clique seleciona todas as unidades** ([opção](help:option/singleClickSelectsAll), ligada no início): desligue-a, e um clique é sempre uma só unidade; um clique duplo, sempre todas do mesmo tipo.

> wkbai: o original fala em “unidades próximas”; para o wkbai, isso são 25 m em volta da unidade clicada, na tela ou não.

## Seleção com caixa <!-- #box-selection -->

![Uma caixa de seleção em volta de um grupo de arqueiros](shot:controls-box-select)

Pressione o botão esquerdo no solo e arraste: uma caixa branca segue o mouse. Quando você solta, tudo o que é seu e tem o centro dentro da caixa é **acrescentado**. Sem Shift, a seleção já foi esvaziada quando você pressionou o botão; por isso, você fica só com o conteúdo da caixa. Com Shift, a caixa se soma ao que você já tinha.

## O que pode ser selecionado junto <!-- #what-can-be-selected-together -->

O jogo arruma a seleção o tempo todo:

- só ficam **suas próprias** unidades e construções; inimigos e coisas neutras não podem ser selecionados;
- com qualquer unidade selecionada, **as construções saem**: uma caixa sobre uma cidade e seus camponeses seleciona os camponeses;
- um soldado em uma **formação** representa a formação dele: ela é selecionada no lugar dele;
- **não há limite** de quantidade.

## Grupos de controle <!-- #control-groups -->

| Teclas | Faz |
|---|---|
| **Ctrl + 1 ... 9, 0** (ou Ctrl + 1 ... 9 no teclado numérico) | Salva a seleção como esse grupo, no lugar do que ele continha |
| **1 ... 9, 0** (ou 1 ... 9 no teclado numérico) | Seleciona esse grupo de novo |
| O mesmo número **duas vezes** em até 0,4 segundos | Também leva a câmera até o meio do grupo |

As unidades perdidas desde então ficam de fora. O 0 do teclado numérico não é um grupo: ele gira a câmera.

## Teclas de seleção <!-- #selection-keys -->

Uma tecla para cada tipo de coisa; pressione de novo para ir à próxima, começando pela mais próxima da câmera. A câmera vai até lá, e um anel branco marca o lugar no minimapa. Pressionar outra tecla no meio recomeça a volta.

| Tecla | Seleciona |
|---|---|
| **V** | Uma aldeia |
| **I** | Um camponês ocioso |
| **X** | Um sacerdote, bispo, inquisidor, druida, súcubo, suma sacerdotisa ou sapador |
| **B** | Um quartel (ou salão dos guerreiros) |
| **L** | Um estábulo |
| **K** | Uma construção econômica |
| **M** | Seu solar, torre de menagem, castelo ou palácio |
| **Z** | Uma construção em chamas |
| **N** | Um batedor ou espião |
| **C** | Um carroção de suprimentos |
| **T** | Um entreposto comercial |
| **Y** | Uma torre ou um forte |
| **U** | Um porto |
| **J** | Um local de interesse (só mostrado, não selecionado) |

As listas vêm do conjunto de regras (dos localizadores “Hot Key” dele); por isso, um mod pode mudar o que cada tecla escolhe.

## Por atividade <!-- #by-activity -->

Os tubos da [atividade dos camponeses](../ui/hud/peasant-activity.md) selecionam todos os camponeses que fazem um mesmo trabalho: clique no ícone da fazenda, e todos os seus lavradores ficam selecionados.

> wkbai: as unidades do original respondem com uma voz quando selecionadas; o wkbai ainda não reproduz isso.
