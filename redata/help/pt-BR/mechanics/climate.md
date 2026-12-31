---
title: O clima do mapa
order: 141
translation-of: 479e6f8bd754
---

# O clima do mapa <!-- #the-maps-climate -->

Com as [estações](seasons-weather.md) ligadas, um mapa pode ter um clima: quanto dura cada estação, que temperatura faz, que tempo ela traz e como os rios sobem. O clima de um mapa depende de onde ele fica (a [latitude](../ui/editor/latitude.md)) e do que há nele. A opção [Clima](../ui/frontend/skirmish/weather.md#climate) da sala permite escolher outro, ou o **Clássico**: as quatro estações iguais do próprio jogo (cerca de 12, 24, 11 e −3 °C) e o tempo delas, como descrito em [estações e tempo](seasons-weather.md).

## Os climas <!-- #the-climates -->

| Clima | O ano (primavera / verão / outono / inverno) | Média em °C | Tempo |
|---|---|---|---|
| **Temperado oceânico** (Grã-Bretanha) | partes iguais | 9 / 16 / 10 / 4 | chuva e neblina o ano todo, poucas tempestades, pouca neve |
| **Continental** | 20 / 30 / 20 / 30% | 9 / 20 / 8 / −8 | invernos frios, secos e com neve; trovoadas no verão; cheia no degelo da primavera |
| **Mediterrâneo** | 25 / 35 / 20 / 20% | 15 / 26 / 18 / 10 | verões secos e quentes, com ondas de calor e seca; invernos úmidos e amenos, quase sem neve |
| **Estepe** | 20 / 35 / 20 / 25% | 10 / 24 / 9 / −6 | seco; verões quentes, invernos frios com neve; rios baixos |
| **Deserto quente** | 25 / 40 / 20 / 15% | 24 / 34 / 26 / 16 | céu limpo, ondas de calor e seca; tempestades raras e violentas; até 48 °C |
| **Oásis fluvial** | como no deserto | como no deserto | como no deserto, mais a [cheia anual](#the-annual-flood) do rio |
| **Monções** | uma estação seca (60%) e uma estação chuvosa (40%) | 27 / 28 | a estação seca, limpa e quente; a chuvosa, com chuva forte e tempestades dia após dia |
| **Floresta tropical úmida** | uma estação mais seca (35%) e uma chuvosa (65%) | 27 / 26 | chuva, trovoadas e neblina o ano todo |
| **Subártico** | 15 / 15 / 15 / 55% | 0 / 13 / 0 / −18 | um longo inverno de neve e nevascas; um verão curto e ameno |
| **Subártico marítimo** (Islândia, Ilhas Faroé, costa da Noruega) | 20 / 20 / 25 / 35% | 2 / 10,5 / 5 / 0,5 | verões frescos; invernos em torno de 0 °C, em que chuva, chuva com neve e neve se alternam; nublado, úmido e ventoso o ano todo, com mais vendavais do que em qualquer outro lugar; o tempo muda a cada um ou dois minutos |

**Montanhas:** em um mapa de relevo alto, qualquer clima, exceto o de monções e o da floresta tropical, é também um clima de montanha: o inverno é mais longo, faz 2 °C a menos, há mais neve e neblina, e o degelo eleva mais os rios na primavera.

Quanto mais alto o mapa fica acima do mar, mais frio faz (0,65 °C a cada 100 m); quanto mais mar ele tem, mais amenas as estações, mais neblina, mais vento e mais instável o tempo; as florestas trazem um pouco mais de chuva e neblina; areia e deserto, menos chuva. O subártico marítimo já tem o mar incluído nos seus números: o mar não o torna mais ameno nem mais instável.

**O mar de onde vem o vento** também conta: o ar que chega a um mapa atravessou a terra ou o mar do lado de onde sopra o [vento](seasons-weather.md#wind) dominante. Conta como mar de um mapa o maior destes dois valores: a parte de mar aberto do mapa inteiro ou 60% da parte de mar daquele lado (quanto mais perto dessa borda, mais pesa um quadrado). O mar na borda a barlavento pesa muito mais do que o mesmo mar a sotavento.

**Uma corrente quente** ao largo da costa (como a Corrente do Golfo), que um mapa pode indicar no seu `map.json` ([o formato dos mapas](../ui/editor/map-format.md)): o mapa conta como costa (pelo menos 25% de mar) no cálculo do clima, as estações são mais amenas, como com mais mar, e ao norte ou ao sul de 40° a primavera, o outono e o inverno são mais quentes; a partir de 60°, em 1, 1,5 e 3 °C.

## Pancadas de chuva, chuva com neve e vendavais <!-- #showers-sleet-and-gales -->

Todos os climas, menos o Clássico, têm três tipos de tempo a mais:

- **Pancadas de chuva:** chuva passageira com intervalos de sol. Parte da chuva de cada clima vem em pancadas (de 30 a 50%), quase sempre depois da chuva, quando o tempo começa a abrir.
- **Chuva com neve:** chuva e neve juntas, perto de 0 °C.
- **Vendaval:** uma tempestade de vento sem chuva, mais frequente no outono e no inverno do subártico marítimo e do clima oceânico, rara no verão.

O efeito de cada um no jogo está em [estações e tempo](seasons-weather.md#weather).

## Com que rapidez o tempo muda <!-- #how-fast-the-weather-changes -->

Com um clima, um período de tempo dura o mesmo que um clássico (de 10 a 35% de uma estação, entre 45 segundos e 10 minutos) multiplicado pelo ritmo do clima naquela estação, mas no mínimo 20 segundos e no máximo 30 minutos. Em um mapa com muito mar, o tempo muda até um quarto mais depressa. A opção [Mudanças do tempo](../ui/frontend/skirmish/weather.md#weather-changes) da sala ajusta isso mais uma vez.

| Clima | Ritmo (primavera / verão / outono / inverno) | Vento (primavera / verão / outono / inverno) | Frentes |
|---|---|---|---|
| **Temperado oceânico** | 0,5 / 0,6 / 0,5 / 0,45 | 1,2 / 1 / 1,25 / 1,4 | fortes |
| **Continental** | 0,9 / 1 / 1 / 2,2 | 1 / 0,85 / 0,95 / 1 | médias |
| **Mediterrâneo** | 0,9 / 1,8 / 0,8 / 0,7 | 1 / 0,9 / 0,95 / 1,1 | médias |
| **Estepe** | 1 / 1,6 / 1,2 / 2 | 1,2 / 1 / 1,1 / 1,2 | fracas |
| **Deserto quente** | 2,2 / 2,8 / 2,2 / 2 | 1 / 1 / 0,9 / 0,9 | fracas |
| **Oásis fluvial** | como no deserto | 0,8 | fracas |
| **Monções** | seca 1,6, chuvosa 1,2 | seca 0,8, chuvosa 1,2 | fracas |
| **Floresta tropical úmida** | mais seca 0,7, chuvosa 0,6 | 0,6 | fracas |
| **Subártico** | 0,8 / 0,8 / 0,8 / 1,6 | 1 / 0,9 / 1,1 / 1,1 | médias |
| **Subártico marítimo** | 0,3 / 0,35 / 0,3 / 0,25 | 1,5 / 1,25 / 1,6 / 1,8 | as mais fortes |

- **Ritmo** abaixo de 1: períodos mais curtos, portanto o tempo muda mais vezes; acima de 1: períodos longos e estáveis (o sol de um deserto, a geada de um inverno continental).
- **Vento:** a força do vento em cada tipo de tempo é multiplicada por esse valor ([vento](seasons-weather.md#wind)); o mar acrescenta até um quarto.
- **Frentes:** com que intensidade o tempo segue a sequência das frentes (abaixo).

## O tempo em frentes <!-- #weather-in-fronts -->

Com um clima, o próximo tempo decorre do atual. Os tipos parecidos se sucedem com mais frequência: as nuvens vêm antes e depois de quase tudo; chuva, chuva forte e pancadas se alternam; uma onda de calor dá lugar a uma trovoada ou a uma seca; a neblina raramente vira vendaval. Ao longo de uma estação, cada tipo ainda aparece com a frequência prevista pelo clima.

Além disso, o tempo corre em **frentes**: céu limpo, nuvens chegando, chuva, pancadas, céu limpo de novo, mais vezes nessa ordem do que na inversa. Uma onda de calor termina em trovoada, e depois o céu abre. O quanto o tempo obedece a isso depende do clima (a tabela acima): mais no subártico marítimo e perto do oceano, pouco nos desertos e nos trópicos. Quando uma frente passa, o [vento](seasons-weather.md#wind) muda de direção e vem em rajadas. A chuva e a neve se anunciam no céu alguns minutos antes ([antes da chuva](../options/graphics/sky-weather.md#clouds)).

## A estação seca e a chuvosa <!-- #the-dry-and-the-wet-season -->

As monções e a floresta tropical não têm primavera nem inverno: o ano delas se divide em uma **estação seca** e uma **estação chuvosa**, e a [linha do tempo atmosférico](../ui/hud/top-bar.md#weather-line) as chama assim.

## Como o mapa define o seu clima <!-- #how-the-map-sets-its-climate -->

O `map.json` de um mapa pode indicar o clima ([o formato dos mapas](../ui/editor/map-format.md)) ou deixar que o jogo o calcule (**Conforme a latitude e o mapa**):

- **A latitude** dá a base: floresta tropical perto do equador, depois monções, deserto, mediterrâneo (ou estepe no interior), oceânico (ou continental no interior) e, além de 58° norte ou sul: oceânico em uma costa sem neve até 64°, subártico marítimo em uma costa mais ao norte ou com alguma neve, e subártico no interior ou com muita neve.
- **Os quadrados** decidem entre eles: muita areia ou deserto dá um deserto; muita neve, um clima continental; uma terra seca longe do mar, uma estepe; e uma terra seca com um rio que vem de fora do mapa, um oásis fluvial. No extremo norte, conta como costa um mapa com pelo menos 20% de mar, incluído o mar de onde vem o vento (acima); uma corrente quente sempre faz dele uma costa.

A [seção Clima do editor de mapas](../ui/editor/climate.md) mostra o que o mapa indica e por quê.

## A cheia anual <!-- #the-annual-flood -->

Em um oásis fluvial, o rio sobe todo ano, com a água que desce de rio acima, até 2,5 m entre o fim do verão e o outono, seja qual for o tempo no mapa, e depois baixa. Ele cobre as terras baixas ao longo das margens como uma enchente de chuva ([enchentes](seasons-weather.md#floods)). As terras de cultivo que ele cobriu rendem **25% a mais** por um ano. Os generais da IA constroem fora da área inundável.

## Degelo e florestas <!-- #snowmelt-and-forests -->

- **Degelo:** depois de um inverno com neve, os rios sobem na primavera, tanto mais quanto mais neve houve (sobretudo nos climas continental, subártico e de montanha).
- **As florestas retêm a chuva:** em um mapa com muita mata, as enchentes sobem menos e mais devagar, até metade da altura.

## Os mapas originais <!-- #the-original-maps -->

Os mapas originais têm latitudes dadas pelo wkbai: as províncias da campanha, de 37° N (Samnos) a 52° N (Anglândia), conforme o lugar delas no mapa da campanha; os mapas do multijogador, de 35° N (Batalha de Abbasid) a 62° N (Pico Nevado), conforme o nome e a aparência. Com a opção Clima da sala em **O do mapa**, eles usam o clima calculado a partir dessa latitude e dos seus quadrados (a maioria é temperada oceânica ou mediterrânea). Para as pastas de mapa do próprio wkbai sem clima no `map.json` (feitas no editor ou com as ferramentas de mapas), o clima é calculado da mesma forma, pela latitude e pelos quadrados. Outros mapas sem clima, e os jogos salvos antes de os climas existirem, mantêm as estações clássicas.

> wkbai: o jogo original não tem estações nem clima. Escolha **Clássico** na sala para ter as estações como eram antes de os climas existirem.
