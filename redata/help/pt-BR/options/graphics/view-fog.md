---
title: Visão e neblina
order: 10
translation-of: be9c88d402b3
---

# Visão e neblina <!-- #view-and-fog -->

Até onde você enxerga, a neblina ao longe e a largura da vista da câmera. As distâncias estão nas unidades do jogo (um quadrado do mapa tem 5 unidades).

A [qualidade gráfica](quality.md) define a distância de visão e a neblina; depois você pode mudá-las aqui sem sair do nível.

![Gráficos > Visão e neblina](shot:options-view)

## Distância de visão: mapa inteiro <!-- #view-distance-whole-map -->

Ligado: tudo o que há no mapa é desenhado, por mais longe que esteja. Desligado (o padrão): vale a Distância de visão abaixo.

- **Custo:** com a câmera no alto sobre um mapa grande, muito mais coisa é desenhada. Nos computadores atuais, costuma pesar pouco.

## Distância de visão <!-- #view-distance -->

Até que distância da câmera a paisagem e tudo o que há nela são desenhados: 100 a 50.000, padrão 350 (a do original). A neblina ao longe cresce junto; assim, o limite se dissolve em vez de acabar de repente. Fica cinza enquanto Distância de visão: mapa inteiro está ligado.

- **Custo:** quanto mais longe, mais para desenhar; só se nota com a câmera bem alta.

## Sem neblina <!-- #fog-off -->

Ligado: nenhuma neblina ao longe; a paisagem fica nítida até a distância de visão, e a chuva, a neve e a névoa também não encurtam a visão ([Bruma do tempo](shadows-light.md#weather-haze-air-fog)). Desligado por padrão e em todas as qualidades; o Ultra já não tem neblina ao longe no mapa, só a bruma do tempo.

## Distâncias próprias da neblina <!-- #own-fog-distances -->

Ligado: a neblina usa as duas distâncias abaixo em vez de seguir a distância de visão. Desligado por padrão. Fica cinza enquanto Sem neblina está ligado.

## Início da neblina <!-- #fog-near -->

Com Distâncias próprias da neblina: onde a neblina começa, 1 a 50.000. Padrão 166.

## Fim da neblina (opaca) <!-- #fog-far-opaque -->

Com Distâncias próprias da neblina: onde a neblina já esconde tudo, 1 a 50.000. Padrão 332. Mantenha dentro da distância de visão; senão, a paisagem acaba antes da neblina.

## Início da neblina (fração do fim) <!-- #fog-start-of-fog-end -->

Sem Distâncias próprias da neblina: onde a neblina começa, como fração da distância em que termina: 0 a 0,99, padrão 0,5 (na metade). Valores menores dão uma bruma longa e suave; maiores, uma faixa curta perto do fim. Em uma partida com [dia e noite ou estações](../../ui/frontend/skirmish/weather.md) ligados na sala, a [Bruma do tempo](shadows-light.md#weather-haze-air-fog) toma o lugar dessa neblina: a neblina ao longe é então só uma faixa curta antes do fim da visão, e esta configuração não tem efeito e fica cinza.

## Cor própria da neblina <!-- #own-fog-colour -->

Ligado: a neblina tem a cor definida abaixo, e não a do próprio mapa. Desligado por padrão.

## Cor da neblina: vermelho <!-- #fog-colour-red -->

Com Cor própria da neblina: a parte vermelha da cor da neblina, 0 a 1. Padrão 0,62.

## Cor da neblina: verde <!-- #fog-colour-green -->

Com Cor própria da neblina: a parte verde, 0 a 1. Padrão 0,77.

## Cor da neblina: azul <!-- #fog-colour-blue -->

Com Cor própria da neblina: a parte azul, 0 a 1. Padrão 0,90. Uma amostra depois deste controle deslizante mostra a cor que as três formam.

## Neblina na borda do mapa <!-- #map-edge-fog -->

Ligado (o padrão): a terra fora da área jogável se perde na neblina antes que a malha do mapa acabe; assim, você nunca vê o corte na borda. Com [Estender o mapa](terrain-grass.md#extend-map) ligado, a terra desenhada vai mais além do mapa.

## Neblina da borda: início <!-- #edge-fog-starts -->

Com Neblina na borda do mapa: onde a neblina começa, medido ao longo da faixa entre a borda da área jogável (0) e o fim da malha do mapa (1). -1 a 0,95, padrão -0,25: um pouco dentro da área jogável.

## Neblina da borda: opaca em <!-- #edge-fog-opaque-at -->

Com Neblina na borda do mapa: onde ela esconde tudo, na mesma escala, 0 a 0,95. Padrão 0,5, no meio da faixa.

## Campo de visão <!-- #field-of-view -->

A abertura da vista da câmera, de cima a baixo, em graus: 20 a 100, padrão 52. Valores estreitos lembram uma teleobjetiva; os largos mostram mais do que há em volta.

> wkbai: o original tem distância de visão e neblina fixas. Todas estas opções são próprias do wkbai; os valores padrão e a qualidade Original reproduzem os do original.
