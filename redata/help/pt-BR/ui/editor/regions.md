---
title: Regiões
order: 80
translation-of: 5b900bdf7544
---

# Regiões <!-- #regions -->

A [linha do tempo (F7)](../hud/chronicle.md#timeline) dá aos acontecimentos o nome do lugar em que ocorrem: “Batalha de Ergor”. Esses lugares são as **regiões** do mapa. O wkbai as calcula sozinho na primeira vez que um mapa é jogado, a partir do solo: floresta, colinas, água e assim por diante. No modo **Regiões**, você mesmo pode mudá-las e dar nome a elas.

Uma região é feita de **células** de 8 por 8 quadrados (40 m de lado). As divisas das células são desenhadas sobre o mapa: linhas brancas fortes entre as regiões, fracas dentro de uma região. A região escolhida é preenchida com a cor dela, e o nome de cada região fica no centro.

## Pintar células e Escolher uma região <!-- #paint-cells-and-pick-a-region -->

- **Pintar células:** segure o botão esquerdo do mouse sobre o solo: as células sob o pincel passam para a região escolhida.
- **Escolher uma região:** clique no mapa para escolher a região daquele lugar.

## Raio (m) <!-- #radius-m -->

O tamanho do pincel: de 2,5 a 150 metros.

## A lista de regiões <!-- #the-region-list -->

As regiões do mapa, cada uma com o nome, o tipo e o número de células. Clique em uma para escolhê-la.

## Nome <!-- #name -->

O nome da região escolhida, como a linha do tempo o mostra.

## Tipo <!-- #kind -->

O que a região é: planície, prados, floresta, colinas, montanhas, pântano, deserto, costa, água ou mar.

## Excluir região <!-- #delete-region -->

Remove a região escolhida. As células dela passam para a região vizinha. A última região não pode ser excluída.

## Nova região <!-- #new-region -->

Escolha um tipo na caixa antes do botão e clique em **Nova região**. Ela recebe um nome desse tipo e já fica escolhida, pronta para pintar.

## Salvar regiões <!-- #save-regions -->

Guarda as suas regiões deste mapa na sua pasta de usuário (`saved\Regions\<map>.json`).

- As regiões salvas continuam valendo quando o mapa é editado, desde que ele conserve o tamanho.
- **Salvar mapa** também salva as regiões editadas, com o novo nome do seu mapa.
- As mudanças nas regiões podem ser desfeitas.

> wkbai: o jogo original não tem linha do tempo nem regiões.
