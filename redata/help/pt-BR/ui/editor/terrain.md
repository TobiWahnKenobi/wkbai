---
title: Terreno
order: 10
translation-of: 0eb738fafb71
---

# Terreno <!-- #terrain -->

O modo **Terreno** dá forma ao solo: colinas, vales, rampas, planaltos e as depressões que os lagos enchem.

Escolha uma ferramenta, segure o botão esquerdo do mouse sobre o solo e mova o mouse. O pincel é redondo. Ele age com mais força no centro e vai perdendo efeito em direção à borda, por isso as colinas saem arredondadas.

## Elevar <!-- #raise -->

Ergue o solo sob o pincel, um pouco mais a cada instante em que você segura o botão.

## Abaixar <!-- #lower -->

Afunda o solo sob o pincel. Abaixe o solo para fazer a depressão de um lago ([Água](water.md)).

## Suavizar <!-- #smooth -->

Aproxima cada ponto do solo da altura dos vizinhos. Use para arredondar bordas vivas, amenizar uma encosta que as unidades devam subir ou integrar uma área elevada ao terreno em volta.

## Nivelar <!-- #flatten -->

Leva o solo sob o pincel à altura do ponto onde você começou a pincelada. Comece no topo de uma colina e pinte para fora para fazer um planalto, ou comece em um vale para abrir um caminho plano. Construções e fazendas pedem solo plano.

## Raio (m) <!-- #radius-m -->

O tamanho do pincel: de 5 a 100 metros (20 no início). Um quadrado tem 5 m de largura, então um raio de 20 m cobre cerca de 8 quadrados de um lado a outro.

## Intensidade <!-- #strength -->

A rapidez com que o pincel age: de 1 a 100 (20 no início). Em **Elevar** e **Abaixar**, é o número de degraus de altura por segundo no centro do pincel. Em **Suavizar** e **Nivelar**, é a rapidez com que o solo se aproxima da altura desejada.

## Alturas finas <!-- #fine-heights -->

Ligado no início. O solo pode então ter qualquer altura entre os degraus do mapa, o que dá encostas suaves.

- **Desligado:** o pincel trabalha em degraus inteiros, como nos mapas do jogo original.
- **Onde ficam guardadas:** a parte fina de cada altura vai para um arquivo do próprio wkbai ao lado do mapa (`.wkbmap`). O jogo original lê só os degraus inteiros do mapa, então vê as suas colinas um pouco arredondadas para baixo.

## O que acontece depois de uma pincelada <!-- #what-happens-after-a-stroke -->

- **A água se redistribui:** os lagos inundam o novo solo. Uma depressão cavada ao lado de um lago se enche se ficar mais baixa que a água.
- **Os objetos se apoiam no novo solo:** construções, unidades e árvores na área que você mudou sobem ou descem com ele.
- **Desfazer** desfaz a pincelada inteira ([Desfazer e refazer](index.md#undo-and-redo)).

## Dicas <!-- #tips -->

- **As alturas são degraus:** o mapa tem 256 degraus inteiros. A escala do mapa define a altura de um degrau, então a mesma intensidade faz colinas mais altas em alguns mapas do que em outros.
- **Encostas íngremes param as unidades:** elas ficam presas em solo muito inclinado. Deixe rampas para todo planalto que você quer que os exércitos alcancem e use [Verificar](saving.md#check) para ter certeza de que de cada posição inicial se chega às outras por terra.
- **A altura conta na batalha:** unidades em solo mais alto enxergam mais longe, o que dá mais alcance aos arqueiros. Vale a pena lutar por uma colina perto do centro.
- **A faixa da borda:** os pincéis também alcançam a faixa de terra em volta da área jogável. Ninguém joga ali; é o pano de fundo. Com [Estender o mapa](help:option/extendMap) ligado, o wkbai continua as terras além da borda a partir dessa faixa.
