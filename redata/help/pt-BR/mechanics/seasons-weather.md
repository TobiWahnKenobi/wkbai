---
title: Estações e tempo
order: 140
translation-of: 531e121ee4e1
---

# Estações e tempo <!-- #seasons-and-weather -->

> **wkbai.** Estações, temperatura e tempo são do próprio wkbai; o jogo original não tem nada disso. Ficam desligados, a menos que a aba *Estações e tempo* da sala os ligue ([a aba do tempo](../ui/frontend/skirmish/weather.md)). Sem eles, uma partida é exatamente como no original. A campanha nunca os tem. As durações, as temperaturas e o tempo das estações descritos abaixo são os do **clássico**; o [clima](climate.md) de um mapa os altera.

## O ano <!-- #the-year -->

- **Duração da estação:** definida na sala (30 minutos por padrão). Com o dia e a noite também ligados, uma estação dura pelo menos um dia.
- **Estação inicial:** primavera, verão, outono ou inverno.
- **Rigor de cada estação:** ameno, normal, rigoroso ou aleatório (sorteado de novo a cada ano; é o padrão).
- **A temperatura** acompanha a estação (clássico: cerca de 12 °C no meio da primavera, 24 °C no verão, 11 °C no outono, −3 °C no inverno), oscila ao longo do dia e é influenciada pelo tempo. O rigor aumenta os extremos: um inverno rigoroso tem em média cerca de −9 °C, e a onda de calor de um verão rigoroso chega a 40 °C. A interface do jogo mostra a temperatura em °C, °F ou K, como você escolher.

## Tempo <!-- #weather -->

Cada estação tem a sua mistura (clássico; um [clima](climate.md) tem a dele): a primavera divide-se por igual entre céu limpo, nublado e chuva, com algumas tempestades e neblina; o verão tem quase sempre céu limpo, com trovoadas, ondas de calor e secas; o outono traz nuvens, chuva e neblina, muitas vezes chuva forte; o inverno, sobretudo neve, com nuvens, neblina e algumas nevascas. As estações rigorosas trazem com mais frequência o tempo severo (chuva forte, trovoadas, nevascas, ondas de calor, secas e vendavais); as amenas, com menos frequência.

- **Chuva ou neve** depende da temperatura: neve abaixo de cerca de 0,5 °C, chuva acima de 2,5 °C, chuva com neve entre as duas. Com um clima, o próprio tempo muda com a temperatura, mesmo no meio de um período: chuva acima de cerca de 2 °C, **Chuva com neve** entre 0 e 2 °C, **Neve** a 0 °C ou menos; a chuva forte vira chuva com neve ou nevasca da mesma forma, e as pancadas caem como neve abaixo de 0 °C. O que está caindo se mantém por mais meio grau, para que a chuva não fique alternando com a chuva com neve.
- **A frequência das mudanças** (*Mudanças do tempo* na sala): frequentes (1 a 4 minutos), normal (3 a 10), raras (8 a 20), aleatório (uma parte da estação; é o padrão) ou personalizado, com os seus tempos e os tipos de tempo permitidos. Uma estação sem nenhum dos tipos permitidos fica com céu limpo. Um clima tem ritmo próprio: o subártico marítimo muda a cada minuto ou dois, um deserto mantém o tempo por longos períodos ([a rapidez com que o tempo muda](climate.md#how-fast-the-weather-changes)), e o tempo chega em frentes: céu limpo, nuvens, chuva, pancadas, céu limpo de novo ([o tempo em frentes](climate.md#weather-in-fronts)).
- **O solo** reage: fica molhado na chuva e seca com sol e calor; a neve se acumula abaixo de 1 °C e derrete acima disso; a água congela abaixo de 0 °C; as árvores acompanham as estações, com as folhosas nuas no inverno e os abetos cobertos de neve; rios e lagos sobem com a chuva (até 1,5 m com chuva forte) e baixam no calor e na seca.

Os [climas](climate.md#showers-sleet-and-gales) têm mais três tipos de tempo, que a barra superior chama de **Pancadas de chuva**, **Chuva com neve** e **Vendaval**. O clássico nunca os tem.

- **Pancadas de chuva** (com intervalos de sol): vem uma pancada a cada minuto ou dois, com sol e nuvens esparsas entre elas. Enquanto chove, a pancada molha o solo e apaga incêndios, e faz os rios subirem menos do que a chuva (cerca de 0,3 m contra 0,5 m). O vento é fresco e sopra em rajadas (cerca de 8 m/s).
- **Chuva com neve:** chuva e neve juntas, perto de 0 °C. Metade cai como chuva e molha o solo; metade, como neve, que se acumula abaixo de 1 °C. As unidades sentem mais o frio, como na neve e em solo molhado. Os rios sobem tanto quanto com as pancadas; o vento é uma brisa cortante (cerca de 7 m/s).
- **Vendaval:** uma tempestade seca de vento sob nuvens rasgadas e velozes: cerca de 19 m/s, o vento mais forte de todos os tipos de tempo (o de uma nevasca é de 17). Sem chuva nem raios, mas com uma [sensação térmica](#wind) cruel; os barcos correm com ele por trás, e as ondas do mar ficam altas. Conta como tempo severo: as estações rigorosas o trazem com mais frequência.

## Efeitos no jogo <!-- #effects-on-play -->

- **Marcha lenta.** Solo molhado ou com neve atrasa todos a pé e a cavalo, até 0,55 da velocidade em neve funda. Os barcos não perdem velocidade.
- **Frio.** Abaixo de cerca de 2 °C (o frio é maior numa nevasca, na neve, em solo molhado ou no [vento](#wind)), as unidades se resfriam, mais depressa quando marcham. Quando estão completamente congeladas, perdem pontos de vida: devagar a −8 °C, mais rápido com mais frio (cerca de dois minutos até a morte a −12 °C).
- **Calor.** Acima de 30 °C (33 °C numa seca), as unidades sofrem da mesma forma e perdem pontos de vida acima de cerca de 34 °C.
- **Abrigo** contra o frio e o calor: a até 45 m de um solar, uma torre de menagem, um castelo, um palácio ou uma aldeia já concluídos, seus ou de um aliado, ou dentro de uma construção. Carroças, máquinas de cerco, barcos e elementais não sentem o tempo.
- **A visão** é mais curta com neblina, chuva e neve, de dia e de noite ([abaixo](#sight-in-bad-weather)).

### Visão com mau tempo <!-- #sight-in-bad-weather -->

O mau tempo encurta o alcance de visão de todos os jogadores, inclusive da IA, e com ele a parte iluminada da névoa de guerra. De dia, quando o tempo já se instalou por completo, uma unidade enxerga mais ou menos esta fração do alcance normal:

| Tempo | Visão de dia |
|---|---|
| Céu limpo, nublado, onda de calor, seca, vendaval | total |
| Chuva, uma pancada | 0,9 |
| Trovoada, chuva com neve | 0,8 |
| Chuva forte, neve | 0,75 |
| Neblina | 0,6 (0,85 a 0,25 com os [tipos de neblina](#the-kinds-of-fog)) |
| Nevasca | 0,5 |

- **À noite,** soma-se a escuridão, até no mínimo 0,3, ou 0,25 numa neblina com os [tipos de neblina](#the-kinds-of-fog) ligados ([visão noturna](day-night.md#night-sight)).
- **Perto de construções e incêndios** nada se perde: o que está a até 20 m de uma construção concluída, ou a até 40 m de uma em chamas, é visto com o alcance total.
- **O alcance dos projéteis** continua o mesmo, mas um arqueiro só atira no que vê.

### Neblina <!-- #fog -->

- **A visão** cai para cerca de 0,6 de dia (veja a tabela acima). É o efeito principal: um exército pode chegar muito mais perto antes de ser visto.
- **O vento** quase para, com cerca de 1 m/s, quando a sala o deixa acompanhar o tempo: ele pouco ajuda ou atrapalha os barcos, e quase não há sensação térmica.
- **Os incêndios florestais** se espalham com cerca de metade da velocidade no ar úmido, e ainda mais devagar sem vento. A neblina não os apaga.
- **Temperatura:** cerca de 1 °C mais baixa nas estações clássicas, e a diferença entre dia e noite é menor.
- **Ela não** atrasa, fere nem congela ninguém. (A neblina gelada do bispo, sim: [Desencadear Fimbulvetr](../commands/inflict-fimblewinter.md).)
- **Como ela vem:** fica densa e se dissipa em cerca de meio minuto e tem sempre a mesma densidade (a menos que os [tipos de neblina](#the-kinds-of-fog) estejam ligados na sala). É mais densa no terreno baixo e fica mais rala com a altura. É mais comum no outono e no inverno e, com um clima, junto ao mar, nas florestas e nas montanhas.

### Os tipos de neblina <!-- #the-kinds-of-fog -->

O botão [Tipos de neblina](../ui/frontend/skirmish/weather.md#kinds-of-fog) da sala, desligado no início, faz a neblina variar e acrescenta três neblinas que ficam só em certos lugares:

- **O tempo de neblina** traz uma neblina diferente a cada vez: de uma névoa que deixa cerca de 0,85 da visão de uma unidade de dia até uma neblina densa que deixa só 0,25. A do outono é a mais densa, a do verão é a mais rala, e um clima tem a sua. Ela vem com menos frequência do que com o botão desligado, já que as outras neblinas vêm além dela.
- **A neblina matinal** fica nos vales, nas baixadas e perto da água depois de uma noite calma, limpa ou nublada. Forma-se a partir de cerca de três horas antes do nascer do sol, é mais densa ao nascer do sol e some cerca de três horas depois. O outono é a estação em que ela mais aparece. Exige dia e noite ligados.
- **A neblina marítima** entra pela costa com um vento fraco do mar aberto, até cerca de 350 m terra adentro, sobretudo na primavera e no verão. O sol do meio-dia a enfraquece e a empurra de volta para a costa; um vento forte ou a chuva acaba com ela.
- **As nuvens nas colinas** cobrem os topos num mapa com colinas altas, com chuva, neve e tempo úmido. Quanto mais forte a chuva, mais baixas elas ficam.

**A visão** é mais curta para uma unidade dentro de uma dessas neblinas e também em direção ao que está dentro de uma: de dia, cai para 0,6 ou 0,65 numa neblina média, para 0,4 numa forte e para 0,25 na mais densa, que é também o mínimo quando se somam noite, chuva e neve. Conta a mais densa das duas: a neblina em volta de quem olha ou a neblina em volta de quem é olhado. Um banco que fica só entre os dois não importa. Assim, um batedor numa colina limpa enxerga longe no terreno aberto, mas não dentro de um vale com neblina, e um exército na neblina é visto tarde e ele mesmo vê pouco. O que está perto de construções concluídas e de incêndios é visto com o alcance total, como à noite. A visão da IA é reduzida da mesma forma.

Essas três neblinas só mudam a visão: o vento, a temperatura e os incêndios florestais seguem o tempo. A [linha do tempo atmosférico](../ui/hud/top-bar.md#weather-line) as menciona, por exemplo “Céu limpo, neblina matinal”, quando estão em algum lugar do mapa, não só onde você está olhando.

A [neblina à distância](../options/graphics/view-fog.md) e a [bruma do tempo](../options/graphics/shadows-light.md#weather-haze-air-fog) das opções gráficas são só visuais: não mudam nada no que uma unidade enxerga.

### Os campos no inverno <!-- #fields-in-winter -->

- **Os campos ficam em pousio.** Os lavradores trabalham, mas não trazem nada durante todo o inverno.
- **O suprimento de comida** por lavrador diminui: metade num inverno ameno, um quarto num normal, nada num rigoroso ([suprimento de comida](population-and-food.md#the-food-support)). Seu exército passa então a comer da sua reserva.
- **Os lavradores podem passar o inverno em casa** e, enquanto isso, dão um pequeno bônus à madeira e ao ouro ([camponeses à noite e no inverno](peasant-lodging.md#winter)).

### Trovoadas <!-- #thunderstorms -->

Cai um raio a cada 5 a 20 segundos (com menos frequência no ameno, com mais no rigoroso). Ele pode cair em qualquer ponto do mapa, sobre o mar aberto um terço mais vezes do que sobre a terra. O que estiver perto o bastante o recebe: uma árvore, uma casa ou torre, um trecho de muro ou uma unidade. Quanto mais alto, maior é o alcance dessa atração; por isso, uma torre atrai o raio de mais longe do que um homem, e um bosque, mais do que uma árvore isolada. Se não houver nada, ele atinge o chão ou o mar. Uma construção atingida perde 6% da solidez e pega fogo; uma unidade atingida perde 400 pontos de vida, e quem está a até 12 m se fere; uma árvore atingida fica carbonizada e põe fogo no terreno ao pé dela, um incêndio que se espalha como qualquer outro ([incêndios florestais](#wildfires)); na chuva da trovoada, ele se apaga mais cedo e se espalha pouco. Depois, a chuva da trovoada combate o fogo ([abaixo](#rain-and-snow-on-burning-buildings)).

Cada raio aparece como um traço irregular que sai da base da nuvem de tempestade e desce até onde cai. A maioria se bifurca, com alguns ramos mais finos que descem e se abrem no ar; um em cada quatro desce num canal único. O raio pisca com uma a três descargas pelo mesmo canal. O clarão branco-azulado ilumina a terra, as construções, a bruma, a chuva e a água, muito mais à noite do que de dia, e a nuvem se acende por dentro, até o alto da sua torre. Entre um raio e outro, as nuvens em volta relampejam por dentro, sem descarga, a cada 3 a 11 segundos; cerca de um terço desses clarões é seguido de um trovão distante. Eles existem só para os olhos e os ouvidos e não atingem nada. O trovão do raio chega depois, à velocidade do som ([Ambiente](../options/ambience.md#thunder)).

### Enchentes <!-- #floods -->

A chuva forte faz rios e lagos subirem. As terras baixas perto da água (a até 50 m dela e menos de 4 m acima) podem alagar:
- construções dentro da enchente perdem solidez aos poucos, mais quanto mais funda a água (até 2 m);
- unidades em mais de 1 m de água de enchente se afogam e perdem 5% dos pontos de vida por segundo.

Com a [correnteza dos rios](water-and-currents.md) ligada, a água da enchente também arrasta as unidades e as fere em água mais rasa.

Nos mapas do jogo, as cidades ficam acima das enchentes; elas importam sobretudo nas margens e em mapas personalizados. Um [clima](climate.md#snowmelt-and-forests) acrescenta o degelo na primavera, a cheia anual do oásis fluvial e florestas que seguram as enchentes.

### Gelo <!-- #ice -->

Com frio intenso, rios e lagos congelam. Quando o gelo fica grosso, as unidades terrestres podem andar sobre água de qualquer profundidade, e os barcos ficam presos. No degelo, quem ainda estiver sobre água funda cai e se afoga depressa.

### Quebrar o gelo <!-- #breaking-the-ice -->

> **wkbai.** Ligado por padrão numa escaramuça com estações; a sala não tem botão para isso.

Os tiros de artilharia que caem no gelo, ou acertam uma unidade sobre ele, abrem um buraco. O raio, do meio até a borda: a pedra de um [trabuco](../units/trebuchet.md), 5,5 m (cerca de 11 m de um lado a outro); a bala de uma [bombarda](../units/bombard.md), 4 m; a pedra de uma [manganela](../units/mangonel.md), 3,5 m (a de uma nau também); o foguete de um [lança-foguetes](../units/rocket-launcher.md), 2,5 m. Flechas, balas de mosquete, dardos e bolas de fogo não quebram nada, nem um tiro que acerta mais de 4 m acima do gelo (uma unidade numa torre).

- **Cair na água:** cada unidade sobre água funda dentro do buraco (mais de 1,5 m) cai e perde na hora um décimo da vida e depois 6% por segundo enquanto fica na água gelada (os mortos-vivos, 12%). As máquinas de guerra perdem 25% por segundo e afundam. Em água rasa dentro de um buraco, as unidades só andam pela água.
- **Sair a nado:** uma unidade que sabe nadar nada com metade da velocidade até o gelo ou a margem mais próxima em que possa ficar de pé. As que não sabem se afogam onde estão, e as criaturas enormes não conseguem sair a nado. Os membros de uma formação se ferem, mas ficam com ela. O Arcanjo e Abadom andam ilesos pelo fundo.
- **Afogados:** uma unidade que morre no buraco conta como abate de quem disparou, se os jogadores forem inimigos, e como afogada nas estatísticas.
- **Buracos no mapa:** quem anda a pé os contorna, e um barco dentro de um buraco pode se mover.
- **Congelar de novo:** enquanto a temperatura está negativa, um buraco se fecha a partir das bordas, mais rápido quanto mais forte o frio: o de uma bombarda, em cerca de um minuto e meio a -10 °C e em cerca de 13 minutos a -1 °C. Acima de 0 °C, ele fica aberto; quando o gelo derrete, os buracos somem com ele. Um tiro num buraco que está congelando quebra de novo o gelo recente.
- **Aparência** de gelo quebrado: a borda segue as placas do gelo, as placas em volta ficam afundadas e inclinadas, com rachaduras abertas entre elas, e blocos de gelo boiam na água escura ([qualidade do gelo](../options/graphics/sky-weather.md#ice-quality)). Depois que um buraco se fecha, o gelo novo aparece mais escuro e fino por algum tempo. Os jogos salvos guardam os buracos.

### Incêndios florestais <!-- #wildfires -->

Numa onda de calor ou seca, podem surgir incêndios em terra seca, a partir de construções em chamas ou de flechas incendiárias, fogo grego e projéteis de trabucos de fogo que caem no chão. O fogo se espalha por grama, campos e solo de floresta, mas não por rocha, areia, neve, estradas ou água. Unidades a até 4,5 m das chamas perdem 4% dos pontos de vida por segundo; construções ao lado delas podem pegar fogo. Árvores queimadas ficam carbonizadas, mas a madeira continua lá. Com qualquer tempo, uma árvore atingida por um [raio](#thunderstorms) também começa um incêndio e queima na hora.

O fogo só salta de uma árvore para outra que ainda não queimou, mais ou menos durante o primeiro minuto do fogo de cada árvore, e não na chuva. Árvores atingidas juntas se inflamam uma após a outra, em cerca de 6 segundos. O chão sob uma árvore em chamas continua perigoso por cerca de 80 segundos, menos na chuva, mesmo depois que a grama em volta já se consumiu. Um bosque queimado não queima de novo, por isso detém o próximo incêndio como um aceiro. Até 100 trechos de solo queimam ao mesmo tempo. As chamas são baixas na grama aberta e altas sob as árvores. Elas deixam o solo enegrecido; a marca some em cerca de 15 minutos, e a neve a esconde.

Com [vento](#wind), os incêndios florestais são piores: surgem com mais frequência, espalham-se mais rápido e mais longe, sobretudo a favor do vento, queimam com mais calor e se apagam mais cedo e põem fogo em construções com mais frequência. Com vento forte, lançam brasas à frente do fogo.

### Chuva e neve em construções em chamas <!-- #rain-and-snow-on-burning-buildings -->

- **A chuva apaga construções em chamas.** O fogo diminui sozinho na chuva: uma construção totalmente em chamas se apaga depois de cerca de 2,5 minutos de chuva, ou cerca de um minuto de chuva forte. A chuva de uma trovoada fica entre as duas. As chamas encolhem enquanto o fogo se apaga.
- **Neve no telhado freia o fogo.** Com o telhado todo coberto de neve, uma construção queima no máximo com metade da intensidade e pega fogo das vizinhas com menos frequência (uma casa, cerca de 1 vez em 20 em vez de 1 em 5). O fogo derrete a neve do próprio telhado, e a neve que cai volta a cobri-lo.

## Vento <!-- #wind -->

Com o [vento](../ui/frontend/skirmish/wind.md) da sala ligado (como no início), um vento sopra sobre o mapa, igual para todos os jogadores. Funciona com ou sem as estações, mas a maioria dos seus efeitos precisa delas.

- **A direção** é definida na sala ou sorteada, na maioria das vezes de oeste. Ela gira devagar, até 35 graus para cada lado, mais depressa nas tempestades, a menos que a sala a mantenha fixa.
- **A força** acompanha o tempo ou é fixada na sala. Mais ou menos: neblina 1 m/s, onda de calor 3, céu limpo 3,5, neve 5, nublado 5,5, chuva 7, chuva com neve 7, seca 7,5, pancadas 8, chuva forte 10, trovoada 14, nevasca 17, vendaval 19. Ela oscila devagar em torno desse valor e tem rajadas.
- **Com um clima** ([o clima do mapa](climate.md)), o vento predominante vem de onde a latitude manda: do nordeste até 25° N (os alísios), do oés-sudoeste entre 35° e 63° N (os ventos de oeste) e do lés-nordeste além de 73° N (os ventos polares de leste), girando aos poucos nas faixas intermediárias. Ao sul do equador: do sudeste, do oés-noroeste e do lés-sudeste. A estação chuvosa das monções sopra do sudoeste (do noroeste ao sul do equador). Com a direção aleatória da sala, cada período de tempo traz o seu vento: na maioria das vezes o predominante, de vez em quando de qualquer lado e, em alguns climas, um segundo preferido (os ventos de leste da Grã-Bretanha e da Islândia). A chuva vem sobretudo com o vento predominante; períodos de céu limpo, neblina e calor vêm com mais frequência de outros lados. Muitas vezes, um vento se mantém no período seguinte enquanto o tempo continua úmido ou seco. Um vento do lado oposto traz o ar de lá: num inverno oceânico, o vento de leste é alguns graus mais frio que o de oeste. Uma direção escolhida na sala é mantida, embora a passagem de uma frente ainda a desvie por algum tempo (veja abaixo).
- **Ventania:** com um clima e a força conforme o tempo, o clima deixa o vento mais forte ou mais fraco: de 0,6 vez a força normal na floresta tropical úmida a 1,8 vez num inverno subártico marítimo, e até um quarto a mais perto do mar ([a tabela](climate.md#how-fast-the-weather-changes)).
- **As frentes** o desviam ([o tempo em frentes](climate.md#weather-in-fronts)). Quando a chuva termina atrás de uma frente fria, o vento gira 30 a 60 graus (no sentido horário no norte, no contrário no sul) e sopra em rajadas, com até metade a mais de força. Quando a chuva chega à frente de uma frente quente, ele gira 20 a 40 graus para o outro lado e aumenta um pouco, de modo mais constante. Uma trovoada o desvia até 30 graus para qualquer lado, com rajadas fortes; um vendaval o gira 15 a 35 graus. O desvio se desfaz em cerca de quatro minutos; as rajadas, em cerca de dois.
- **Os incêndios florestais** se espalham com ele (veja acima).
- **Sensação térmica:** o vento torna o frio mais duro, cerca de 1,5 °C a menos com 5 m/s, 3 °C com 11 m/s e quase 5 °C com 17 m/s. Unidades ao relento congelam mais cedo, sobretudo numa nevasca. No calor, o vento as refresca um pouco. Com os generais da IA é igual.
- **Barcos** navegam mais rápido com o vento por trás e mais devagar contra ele, mesmo sem as estações ([navios](naval.md#sailing-and-the-wind)).
- **Aparência:** nuvens, chuva e neve, fumaça e chamas, as ondas do mar, estandartes, árvores e grama se movem com o vento. As ondas crescem com a força do vento e com a extensão de água aberta de onde ele sopra (as de um lago continuam pequenas), ficam mais longas com vento forte e correm na direção dele; formam-se em segundos, e o mar de uma tempestade se acalma devagar. As ondas quebram nas praias em que chegam. O [indicador de vento](../ui/hud/top-bar.md#wind-gauge) mostra o vento.

Com **Efeitos no jogo** desligado na sala, o vento é só visual. As marés do mar ficam na mesma aba: [Marés](tides.md).


### Os mortos-vivos <!-- #the-undead -->

A legião de mortos-vivos e a horda balbuciante não sentem frio nem calor, mas a lama as atrasa muito mais do que aos vivos (até um quarto da velocidade), e a água as afoga duas vezes mais rápido.

![Uma cidade num inverno rigoroso: neve nos telhados, campos em pousio, o rio congelado](shot:mech-weather-winter)

![Chuva sobre um rio que transborda, com a temperatura e o tempo na barra superior](shot:mech-weather-flood)

> **wkbai.** Os generais da IA levam o tempo em conta: abrigam-se do frio, guardam comida para o inverno, mandam camponeses apagar os incêndios causados por raios e tiram as unidades das enchentes e do gelo que derrete.
