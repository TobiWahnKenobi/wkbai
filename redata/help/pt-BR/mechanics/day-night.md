---
title: Dia e noite
order: 130
translation-of: 9f27cdafb18e
---

# Dia e noite <!-- #day-and-night -->

> **wkbai.** O dia e a noite são do próprio wkbai. No jogo original é sempre meio-dia. Eles ficam desligados, a menos que a aba *Estações e tempo* da sala os ligue ([a aba do tempo](../ui/frontend/skirmish/weather.md)), e a campanha nunca os tem.

![Um dia e uma noite: o campo de visão e o dia dos camponeses](../../img/mechanics/day-night.svg)

## O relógio <!-- #the-clock -->

- **Duração do dia:** um dia inteiro com a noite dura de 2 a 240 minutos do tempo de jogo (20 por padrão).
- **Hora inicial:** de 0 a 23 (8 da manhã por padrão). O relógio fica parado até o mapa terminar de carregar na sua tela, demore o que demorar, de modo que uma partida nova começa na hora inicial do dia 1; uma pausa pedida durante o carregamento é mantida. Um jogo salvo continua na hora em que foi salvo.
- **O sol** nasce no leste e se põe no oeste, na altura que corresponde à latitude do mapa: a do próprio mapa ([Sol e latitude](../ui/editor/latitude.md)), a da tabela do wkbai para um mapa original ([os mapas originais](climate.md#the-original-maps)) ou, sem nenhuma delas, 47° norte; a sala pode definir outra ([Latitude](../ui/frontend/skirmish/weather.md#latitude)). Sem as estações, ele fica como no equinócio (12 horas de luz). Com as estações, um dia de verão é mais longo (cerca de 16 das 24 horas) e um de inverno, mais curto (cerca de 8): com um dia de 20 minutos, cerca de 13 e 7 minutos de luz.
- **As sombras** acompanham o sol o dia todo. Depois que escurece, janelas iluminadas brilham nas casas perto da câmera.
- A interface mostra a hora do dia ([a barra superior](../ui/hud/top-bar.md)).

## A visão à noite <!-- #night-sight -->

À noite, as unidades enxergam menos, a não ser que o lugar para onde olham esteja iluminado. A regra é a mesma para todos os jogadores, inclusive a IA.

- **Longe da luz**, o campo de visão encolhe ao anoitecer e volta a crescer ao amanhecer. O quanto depende da [lua](#the-moon): até **0,40** do alcance diurno em uma noite sem luar, e até **0,70** com a lua cheia alta em um céu limpo.
- **As nuvens** escondem a lua: com lua cheia, fica em cerca de 0,55 em uma noite nublada, e menos com o céu fechado.
- **Neblina, chuva e neve** reduzem ainda mais a visão, tanto à noite quanto de dia ([a visão com mau tempo](seasons-weather.md#sight-in-bad-weather)), e também a neblina matinal, a neblina marítima e as nuvens nas colinas, onde estiverem, quando os [tipos de neblina](seasons-weather.md#the-kinds-of-fog) da sala estão ligados. Ela nunca cai abaixo de 0,3, ou de 0,25 na neblina com os tipos de neblina ligados. Com eles desligados, uma noite de neblina desce a 0,3 sem lua e a cerca de 0,35 com lua cheia.
- **Luz:** um alvo a até 20 m de qualquer construção pronta, ou a até 40 m de uma em chamas, é visto à distância normal.
- **O alcance dos projéteis** não diminui: um arqueiro dispara tão longe quanto de dia, mas só contra o que enxerga.
- A névoa de guerra na sua tela segue a mesma regra ([névoa de guerra](fog-of-war.md)).

## A lua <!-- #the-moon -->

- **Natural** (o padrão): a lua passa por suas fases em um mês de 29,5 dias de jogo, a partir da fase que tinha no primeiro dia da estação inicial.
- **Uma fase fixa:** uma das oito fases durante a partida inteira.
- **A luz dela** cai sobre a terra e aumenta a [visão à noite](#night-sight): quanto mais do disco está iluminado e quanto mais alta ela está, mais longe todos enxergam. Uma lua nova, uma lua que ainda não nasceu ou já se pôs e uma lua atrás de nuvens densas não dão quase nada.

## O que a noite muda no jogo <!-- #what-night-does-to-play -->

- **Os camponeses dormem** em casa à noite, se essa opção estiver ligada, e não trazem nada até o amanhecer: veja [os camponeses à noite e no inverno](peasant-lodging.md).
- **Os saques** ficam mais fáceis: os inimigos enxergam menos do que se aproxima, sobretudo em uma noite sem lua ou com neblina, e os campos de uma cidade adormecida ficam vazios.
- **A IA** conhece a noite: a IA do wkbai pode segurar suas ondas de ataque até escurecer ou enviá-las justamente então.

![A mesma cidade ao meio-dia e à meia-noite, sob a lua cheia](shot:mech-night-town)
