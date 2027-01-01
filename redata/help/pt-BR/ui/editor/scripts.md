---
title: Scripts
order: 70
translation-of: 1b8c1e8feba3
---

# Scripts <!-- #scripts -->

O modo **Scripts** liga o mapa aos scripts de uma missão. Um mapa de escaramuça não precisa disso.

Um nível não tem gatilhos próprios. Ele indica um **arquivo do conjunto de regras**, e esse arquivo contém os gatilhos da missão. Os gatilhos encontram os objetos do nível por meio de **aliases**: listas de objetos com nome, que o conjunto de regras declara e o nível preenche.

O editor não escreve gatilhos. Você os escreve no arquivo do conjunto de regras, fora do jogo.

## Arquivo do conjunto de regras <!-- #game-set-file -->

O arquivo com que o nível é salvo. Para mudá-lo, digite o novo arquivo e clique em **Usar no nível salvo**. O conjunto de regras em uso não muda agora: o novo é carregado na próxima vez que o nível salvo for carregado.

## Aliases <!-- #aliases -->

“Aliases (31 declarados pelo conjunto de regras)”: todos os aliases que o conjunto de regras declara, cada um com o número de objetos que contém. **Filtro de aliases** encurta a lista. Clique em um alias para escolhê-lo; a linha abaixo diz quantos objetos ele contém e quantos estão selecionados.

Selecione antes os objetos, com a ferramenta **Selecionar, mover, girar** do modo [Objetos](objects.md#select-move-turn) ou clicando neles no mapa.

## Adicionar a seleção e Retirar a seleção <!-- #add-the-selection-and-take-the-selection-out -->

Colocam os objetos selecionados no alias escolhido ou os retiram dele.

## Selecionar os objetos dele <!-- #select-its-objects -->

Seleciona os objetos do alias, para que você possa vê-los.

## Esvaziar <!-- #empty-it -->

Retira todos os objetos do alias escolhido.

As mudanças nos aliases podem ser desfeitas e são salvas com o mapa.
