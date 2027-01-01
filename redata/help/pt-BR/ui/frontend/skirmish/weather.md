---
title: Aba Estações e tempo
order: 30
translation-of: 80b6e5be6239
---

# Aba Estações e tempo <!-- #seasons--weather-tab -->

Do próprio wkbai: um dia que passa, estações que mudam e um tempo que faz diferença. Tudo vem desligado de início; por isso, a partida é como no original até você ligar algo. A metade esquerda define o dia e as estações; a direita, o tempo de cada estação.

![A aba Estações e tempo com as duas opções ligadas](shot:frontend-skirmish-weather)

## Dia e noite <!-- #day-and-night -->

Ligado: o sol cruza o céu, e as sombras o acompanham; à noite, fica escuro. De noite, o campo de visão e a névoa de guerra se fecham, exceto perto de construções iluminadas e de fogo. As configurações abaixo aparecem quando a opção está ligada.

## Dia (min) <!-- #day-min -->

Quanto dura um dia inteiro com a noite, em minutos de jogo: de 2 a 240, de início 20.

## Hora inicial <!-- #start-hour -->

A hora em que a partida começa, de 0 a 23; de início, 8 da manhã. O relógio espera até que o mapa esteja carregado na tela de todos os jogadores; assim, um carregamento demorado não faz ninguém perder a manhã.

## Lua <!-- #moon -->

A fase da lua, que define a claridade das noites, até onde as unidades enxergam nelas ([visão noturna](../../../mechanics/day-night.md#night-sight)) e a intensidade das sombras do luar. **Natural** (de início) começa com a lua como estava no ano 1000, no primeiro dia da estação inicial, e a deixa crescer e minguar dia após dia; as outras oito opções (de Lua nova a Lua minguante) mantêm uma só fase a partida inteira. Um clique passa para a próxima.

## Estações e tempo <!-- #seasons-and-weather -->

Ligado: o ano passa por primavera, verão, outono e inverno, com suas temperaturas e seu tempo: chuva, tempestades, neblina, neve, ondas de calor e secas. O tempo afeta o jogo:

- As unidades ao ar livre sofrem com o frio (marchar na neve é pior) e podem morrer de sede no calor intenso. Elas estão a salvo nas próprias aldeias e nos próprios solares, ou nos dos aliados.
- Neblina, chuva e neve encurtam a visão de todos, de dia e de noite.
- O solo molhado ou nevado deixa as unidades mais lentas.
- Os raios atingem unidades e incendeiam construções. A chuva apaga construções em chamas, e a neve no telhado retarda o fogo.
- Os rios sobem na primavera e congelam abaixo de zero no inverno; as enchentes danificam construções e afogam unidades em água funda.

Veja as regras em [estações e tempo](help:mechanic/seasons-weather). O vento tem uma aba própria ([Vento e marés](wind.md)).

## Estação (min) <!-- #season-min -->

Quanto dura cada estação, em minutos: até 600, de início 30. Com dia e noite ligados, uma estação dura pelo menos um dia.

## Estação inicial <!-- #first-season -->

A estação em que a partida começa: **Primavera** (de início), **Verão**, **Outono** ou **Inverno**.

## Temperatura <!-- #temperature -->

A escala em que as temperaturas aparecem durante o jogo: **Celsius** (de início), **Fahrenheit** ou **Kelvin**.

## Mudanças do tempo <!-- #weather-changes -->

Com que frequência o tempo muda:

- **Frequentes:** um novo tempo a cada 1 a 4 minutos.
- **Normal:** a cada 3 a 10 minutos.
- **Raras:** a cada 8 a 20 minutos.
- **Aleatório** (de início): cada tempo dura de 10 a 35% de uma estação, entre 45 segundos e 10 minutos.
- **Personalizado:** você define o tempo mais curto e o mais longo entre as mudanças, **Mín. (min)** e **Máx. (min)**, de 1 a 120 minutos cada (de início, 3 e 10). O mais curto não pode ser maior que o mais longo. Com esta opção, você também escolhe quais tipos de tempo podem ocorrer (abaixo).

Com um [clima](#climate) diferente do Clássico, é o clima que dita o ritmo ([com que rapidez o tempo muda](../../../mechanics/climate.md#how-fast-the-weather-changes)), e esta configuração o ajusta: **Frequentes** faz cada período durar só 0,4 do tempo normal; **Raras**, o dobro; **Normal** e **Aleatório** mantêm o ritmo do próprio clima. **Personalizado** mantém os seus próprios minutos.

## Tempo que pode ocorrer <!-- #weather-that-may-come -->

Só com Personalizado: um botão para cada um dos dez tipos de tempo (Céu limpo, Nublado, Chuva, Chuva forte, Trovoada, Neblina, Neve, Nevasca, Onda de calor, Seca). Os tipos próprios dos climas entram nestes: Pancadas de chuva em Chuva, Chuva com neve em Neve, Vendaval em Trovoada. As estações continuam decidindo quando cada um pode ocorrer: neve só no inverno, ondas de calor só no verão e assim por diante. Uma estação em que nenhum dos tipos escolhidos pode ocorrer fica com o céu limpo, e a aba diz qual é.

## Nuvens <!-- #clouds -->

Com as estações desligadas: as nuvens do céu, que ficam como escolhidas a partida inteira. **Conforme a nebulosidade** (de início) mostra nuvens de tempo bom sobre a parte do céu indicada em **Cobertura**; as outras opções mostram o céu de um só tipo de tempo (Céu limpo, Nublado, Chuva e assim por diante). É só a aparência do céu; a chuva, a neve e seus efeitos só vêm com as estações.

## Cobertura <!-- #cover -->

Com Nuvens em Conforme a nebulosidade: quanto do céu fica coberto, de 0 a 100%, de início 45%.

## Clima <!-- #climate -->

Com as estações ligadas. O clima que as estações seguem: a duração, as temperaturas e o tempo delas ([o clima do mapa](../../../mechanics/climate.md)). Um clique passa para a próxima opção.

- **O do mapa** (de início): o clima que o mapa indica; em um mapa original ou em uma pasta de mapa do wkbai sem clima, o que resulta da latitude e dos quadrados dele; qualquer outro mapa sem clima usa o Clássico.
- **Conforme a latitude e o mapa:** calculado a partir da latitude e dos quadrados do mapa, em qualquer mapa.
- **Clássico (o do próprio jogo):** quatro estações iguais e o tempo descrito nesta página.
- **Temperado oceânico**, **Continental**, **Mediterrâneo**, **Estepe**, **Deserto quente**, **Oásis fluvial (cheia anual)**, **Monções (seca e chuvas)**, **Floresta tropical úmida**, **Subártico**, **Subártico marítimo:** esse clima, em qualquer mapa.

## Latitude <!-- #latitude -->

Com as estações ligadas. A que distância ao norte ou ao sul fica o mapa, o que define o caminho do sol, a duração dos dias e, com um clima calculado, o clima. **A do mapa** (de início): a latitude do próprio mapa ([Sol e latitude](../../editor/latitude.md)). **−** e **+** definem outra, de 75 S a 75 N, em passos de 1 grau, ou de 10 com Shift pressionado; abaixo de 75 S, volta à do mapa.

## O tempo de cada estação <!-- #each-seasons-weather -->

Com as estações ligadas, um botão para cada estação: o rigor do tempo dela.

- **Ameno:** estações mais suaves, tempestades raras.
- **Normal.**
- **Rigoroso:** invernos mais frios, verões mais quentes, mais tempestades, enchentes e secas.
- **Aleatório** (de início): sorteado de novo a cada ano.

Abaixo de cada estação, a aba lista o que ela traz: no inverno, neve, nevascas e geada; na primavera, chuva, tempestades e rios que sobem; no verão, ondas de calor, secas e trovoadas; no outono, chuva, chuva forte e neblina. Com um clima, as estações trazem o tempo desse clima.

## Camponeses dormem à noite <!-- #peasants-sleep-at-night -->

Com dia e noite ligados; ligado de início. À noite, os camponeses se recolhem às casas, às aldeias, aos solares e aos castelos e saem de novo de manhã. Um inimigo perto de uma construção acorda quem dorme nela, mas ninguém trabalha antes do amanhecer ([camponeses à noite](../../../mechanics/peasant-lodging.md#woken-by-the-enemy)).

## Lavradores passam o inverno em casa <!-- #farmers-winter-indoors -->

Com as estações ligadas; ligado de início. Os lavradores passam o inverno abrigados, quando nada cresce.

## Correnteza dos rios <!-- #river-currents -->

Com as estações ligadas; ligado de início. A água em movimento arrasta rio abaixo as unidades que estão nela e, onde é funda ou rápida, as fere. Elas nadam até a margem. A chuva e as enchentes deixam a água mais rápida. Veja [água, correnteza e natação](help:mechanic/river-currents).

## Tipos de neblina <!-- #kinds-of-fog -->

Ao lado do botão Estações e tempo, com as estações ligadas; desligado de início. Desligado: há um só tipo de neblina, o tempo de neblina, sempre com a mesma densidade e igual no mapa inteiro. Ligado: o tempo de neblina vai de uma névoa fina a uma neblina densa, e surgem três neblinas que cobrem só alguns lugares: a neblina matinal nos vales, a neblina marítima no litoral e as nuvens no topo das colinas. Elas encurtam a visão onde estão. A neblina matinal exige também dia e noite ligados. As três surgem mesmo com Neblina desligada em [Tempo que pode ocorrer](#weather-that-may-come), que só trata do tempo de neblina. No multijogador, a escolha do anfitrião vale para todos. Veja [os tipos de neblina](../../../mechanics/seasons-weather.md#the-kinds-of-fog).

## Modo de trapaça <!-- #cheat-mode -->

Só na escaramuça, nunca no multijogador; desligado de início. Ligado: **F9** durante o jogo abre um painel para definir à vontade a hora do dia, a estação e o tempo. Também libera as outras [teclas de trapaça](help:key/serverWindow).

> wkbai: nada disso existe no jogo original, em que a luz e o tempo nunca mudam. Com tudo desligado aqui, o wkbai se joga como o original.
