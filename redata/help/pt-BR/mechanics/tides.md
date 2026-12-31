---
title: Marés
order: 106
translation-of: 3d4056041a30
---

# Marés <!-- #ebb-and-tide -->

Com as [marés](../ui/frontend/skirmish/wind.md#ebb-and-tide) da sala ligadas (como no início), o mar aberto desce e sobe duas vezes por dia de jogo, igual para todos os jogadores. A água do mapa, como o autor a desenhou, é o ponto mais alto a que a maré chega: ela só desce abaixo dele, por isso a terra, as construções e os portos da costa nunca alagam.

## O dia e o mês da maré <!-- #the-tides-day-and-month -->

- **Duas preamares e duas baixa-mares por dia de jogo.** Com o dia de 20 minutos, há uma preamar a cada 10 minutos, mais ou menos. A lua nasce um pouco mais tarde a cada dia, e as preamares se atrasam um pouco com ela.
- **Sizígia e quadratura:** na lua nova e na lua cheia, a maré é máxima (sizígia): da linha da água do mapa até a amplitude total. Nos quartos da lua, é mínima (quadratura): cerca de um terço da amplitude (37%), de modo que até a preamar fica um pouco abaixo da linha.
- A [linha do tempo atmosférico](../ui/hud/top-bar.md#weather-line) mostra a maré, por exemplo “Maré enchente, preamar em 1,5 h (sizígia)” (horas de jogo).

## Onde há maré <!-- #where-the-tide-runs -->

- **Só o mar aberto** tem maré: o mar que chega à borda do mapa. Lagos, rios e águas fechadas não têm. Na foz de um rio, a maré se desfaz ao longo de alguns quadrados, para que a água não forme um degrau.
- **A amplitude** (da preamar à baixa-mar na sizígia) é de cerca de 1,5 m numa costa aberta. Plataformas rasas e baías têm mais, até 3 m; um mar quase todo cercado de terra tem menos, até um quarto de metro.
- Um mapa pode definir as próprias amplitudes e a hora da preamar para cada região do mar ([o painel Marés do editor](../ui/editor/tides.md)).
- A maré termina na borda do mapa: o mar desenhado além dela fica na linha do mapa.

## Baixios e travessias <!-- #flats-and-crossings -->

- As unidades atravessam a pé água do mar de até 1,5 m de profundidade, como fazem nos vaus. Na maré baixa, os baixios e os bancos de areia perto da costa ficam livres: as unidades andam por eles, e os caminhos passam por ali quando são mais curtos.
- Na maré alta, os baixios voltam a ser mar. Enquanto a maré sobe, os caminhos evitam os baixios; enquanto desce, passam por eles.

## Isolados pela maré <!-- #cut-off-by-the-flood -->

Uma unidade que ainda está nos baixios quando a água volta a passar de 1 m (para os mortos-vivos, 0,5 m) está em água funda. Ela perde 5% dos pontos de vida por segundo (os mortos-vivos, 10%; máquinas de cerco afundam) e nada até a terra mais próxima em que possa ficar de pé, como numa [enchente](seasons-weather.md). Recolha suas unidades antes que a maré vire.

## Barcos encalhados <!-- #boats-aground -->

Um barco precisa de 0,8 m de água. Onde a maré vazante deixa menos que isso, ele encalha: não pode se mover até a água voltar (a 0,9 m) e, enquanto isso, é um alvo fácil. Os caminhos dos barcos evitam água rasa demais. Na maré baixa, um porto em água rasa pode ficar fora do alcance de um barco por algum tempo ([navios](naval.md)).

## Os generais da IA <!-- #the-ai-generals -->

A IA conhece a maré: tira suas unidades dos baixios antes que a água volte, adia um ataque pelos baixios até a vazante (no máximo 4 minutos) e só desembarca tropas onde a água continuará funda o bastante.

## Aparência <!-- #how-it-looks -->

- A superfície do mar baixa com a maré, e o fundo e os baixios aparecem.
- O solo que a água deixou é escuro e molhado, com poças nas depressões e um brilho de céu e sol; a faixa logo acima da água que desce é a mais molhada.
- Quando há neve, ela vai até a água, na altura em que a maré está: os baixios que a vazante descobre ficam brancos como a terra, não escuros.

> wkbai: o jogo original não tem marés. Com as marés desligadas, ou num mapa sem mar aberto, o mar fica na linha do mapa. Jogos salvos e gravações guardam as configurações da maré; o nível em si vem do relógio da partida, por isso todos os computadores veem a mesma maré.
