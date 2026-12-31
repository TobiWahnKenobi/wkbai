---
title: Aba Vento e marés
order: 35
translation-of: b91387bd8501
---

# Vento e marés <!-- #wind--tides -->

Do próprio wkbai: um vento que sopra sobre o mapa inteiro e as marés do mar, iguais para todos os jogadores. A metade esquerda da aba define o vento e as marés; a direita lista o que o vento faz no jogo.

![A aba Vento e marés com o vento ligado](shot:frontend-skirmish-wind)

## Vento <!-- #wind -->

Ligado de início. O vento tem uma direção e uma força, e as duas mudam ao longo da partida. As nuvens, a chuva e a neve, a fumaça e as chamas, as ondas do mar, a grama, os estandartes e as árvores se movem com ele. Desligado: tudo tem o aspecto de antes, com uma brisa leve e constante, e o vento não muda nada no jogo.

As configurações abaixo aparecem quando ele está ligado.

## Direção <!-- #from -->

De onde o vento vem. Um clique passa para a próxima opção, dando a volta na bússola.

- **Aleatório (em geral, oeste)** (de início): sorteado de novo em cada partida, em algum ponto do lado oeste da bússola (de su-sudeste até nor-noroeste, passando pelo oeste), como os ventos de oeste sobre a Europa. Já com as estações e um [clima](../../../mechanics/climate.md), cada período de tempo traz seu próprio vento, em geral o que predomina na latitude do mapa (os alísios, os ventos de oeste ou os ventos polares de leste) e, de vez em quando, de qualquer lado ([vento](../../../mechanics/seasons-weather.md#wind)).
- **Norte**, **Nor-nordeste**, **Nordeste**, **És-nordeste**, **Leste** e assim por diante pela bússola, os 16 pontos até **Nor-noroeste**: desse lado a partida inteira. O norte é o alto do minimapa.

## Força <!-- #strength -->

A força com que o vento sopra. Um clique passa para a próxima opção.

- **Conforme o tempo** (de início): o tempo decide. Calmaria na neblina, vento fraco em uma onda de calor, brisa com céu limpo ou nublado, vento fresco na chuva, na chuva com neve, nas pancadas de chuva e nas secas, forte na chuva forte, vendaval nas trovoadas, nas nevascas e nos vendavais. Um clima o deixa mais ventoso ou mais calmo, e as frentes trazem rajadas. Quando o tempo muda, o vento aumenta ou diminui para acompanhá-lo em cerca de 40 segundos, mais depressa quando chega uma tempestade. Sem as estações, quem decide é o céu escolhido na [aba Estações e tempo](weather.md#clouds).
- **Calmaria**, **Fraco**, **Brisa**, **Forte**, **Vendaval**: mais ou menos essa força a partida inteira.

Em qualquer caso, ele aumenta e diminui um pouco com o tempo e tem rajadas.

## Muda de direção <!-- #changes-direction -->

Ligado de início. O vento gira devagar, até 35 graus para cada lado da direção de onde vem, e mais depressa nas tempestades. Desligado: mantém a direção a partida inteira, só que, com um clima, uma frente que passa ainda o desvia por alguns minutos.

## Efeitos no jogo <!-- #effects-on-the-game -->

Ligado de início. Desligado: o vento é só visual. Ligado, ele faz o seguinte:

- **Incêndios florestais:** com as [estações](weather.md#seasons-and-weather), em uma onda de calor ou uma seca, os incêndios no campo começam com mais frequência quando venta. Eles se espalham mais depressa e mais longe, em geral a favor do vento, queimam com mais calor, acabam mais cedo e incendeiam construções com mais frequência. Com vento forte, lançam brasas bem à frente das chamas.
- **Sensação de frio:** com as estações, o vento torna o frio mais cortante: cerca de 1,5 grau a menos com uma brisa suave, 5 em um vendaval. As unidades ao ar livre congelam mais cedo, sobretudo em uma nevasca. No calor, ele as refresca um pouco.
- **Barcos:** navegam mais rápido com o vento a favor e mais devagar contra ele ([navios](../../../mechanics/naval.md#sailing-and-the-wind)).

O vento também levanta as ondas do mar: mais altas e mais longas quanto mais forte ele sopra e quanto mais água aberta há do lado de onde vem, baixas em um lago, nenhuma na calmaria, e sempre no sentido em que ele sopra. A arrebentação quebra nas costas que as ondas atingem; em uma costa abrigada do vento, a água só marulha. Sem o vento, as ondas são como no original.

## Marés <!-- #ebb-and-tide -->

Ligado de início. O mar aberto desce e sobe duas vezes por dia de jogo: mais na lua nova e na lua cheia (sizígia), menos nas meias-luas (quadratura). Na maré baixa, as unidades atravessam a pé os baixios; a água que sobe isola quem ainda está lá; os barcos encalham. Lagos e rios não têm maré, e a linha d'água do mapa é o ponto mais alto a que a maré chega. Funciona com ou sem o vento. Veja [Marés](../../../mechanics/tides.md). Desligado: o mar fica na linha do mapa.

O movimento das árvores e da grama ao vento é uma configuração gráfica só sua: Opções, Terreno e grama, [Árvores ao vento](help:option/windTrees) e [Grama ao vento](help:option/grassWind). O [indicador de vento](../../hud/top-bar.md#wind-gauge) mostra o vento durante a partida.

> wkbai: o jogo original não tem vento nem marés. Com os dois desligados, o jogo é como antes. A campanha não tem nenhum dos dois.
