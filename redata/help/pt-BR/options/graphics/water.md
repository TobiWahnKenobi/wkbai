---
title: Água
order: 40
translation-of: 52b1f4ee4c04
---

# Água <!-- #water -->

Mares, lagos e rios, e as cachoeiras e quedas-d’água onde os rios descem.

![Gráficos > Água](shot:options-water)

## Água <!-- #water -->

Como a água é desenhada. Cada clique passa ao nível seguinte.

- **Original:** a água do original: duas camadas da textura de água do mapa deslizando uma sobre a outra.
- **Desligado:** uma cor lisa.
- **Muito baixo:** a textura da água com pequenas ondulações e o reflexo do sol.
- **Baixo:** também o céu refletido nela (com [nuvens volumétricas](sky-weather.md#clouds), também as formas das próprias nuvens e das células de tempestade, nos lagos, no mar e no gelo; desligue isso em [Nuvens na água](#clouds-in-the-water)), água mais funda mais escura, sombras de nuvens, espuma nas margens, aparências diferentes para rios e mar e reflexos curtos da terra.
- **Médio:** o mar aberto com o visual do Alto, em uma superfície plana, com reflexos mais longos.
- **Alto** (o padrão): a própria superfície se move com as ondas, com espuma nas cristas e na arrebentação. Precisa de uma placa de vídeo com suporte a tesselação; sem ela, fica como no Médio.

  Os carneirinhos de espuma dependem do vento: nenhum até uma brisa leve, mais quanto mais forte ele sopra, mais nos últimos 150 m antes de uma costa onde as ondas batem e menos em alto-mar. Uma crista que quebra é branca no meio, com uma teia de fios de espuma rasgados atrás. O brilho dela acompanha a luz e, por isso, não reluz à noite.
- **Muito alto:** entre o Alto e o Ultra.
- **Ultra:** ondas mais finas até mais longe e os reflexos mais longos. Doze ondas de comprimentos sem relação entre si correm em torno da direção do vento; assim, nenhum padrão se repete.

**Custo:** em uma vista com um rio grande e uma cachoeira, o Original levou 4,8 ms por quadro, o Alto 5,4 e o Ultra 5,7 (água e cachoeiras juntas, Radeon RX 6900 XT); desde então, as ondas do Ultra ficaram cerca de um terço mais rápidas. A primeira vez que você inicia uma nova versão do wkbai com a água no Ultra pode levar vários minutos, enquanto o shader é preparado para a sua placa de vídeo; as vezes seguintes usam o que ficou salvo.

**O mar distante:** com [Estender o mapa](terrain-grass.md#extend-map), o mar além da borda do mapa tem ondas e aspereza conforme a força e a direção do vento, até o horizonte: na calmaria ele espelha a terra; com vento forte, a imagem se desfaz. A água próxima passa a ele aos poucos com a distância; por isso, não há borda nem retângulo onde o mapa termina, e a água distante não vira um espelho.

## Rios com correnteza <!-- #flowing-rivers -->

Com Água no Baixo ou acima; ligado por padrão. Os rios correm para a foz, seguindo os rios do próprio mapa, em vez de só ondular no lugar. **Custo:** nenhum que se possa medir. Calcular a correnteza leva um momento quando um mapa com muitos rios é carregado.

## Cachoeiras <!-- #waterfalls -->

As cachoeiras e quedas-d’água onde os rios pintados descem, e as corredeiras, quedas-d’água e cachoeiras dos rios inclinados de uma pasta de mapa ([rios com água](../../ui/editor/map-format.md#the-land-from-a-plan)):

As corredeiras são desenhadas como água corrente: cabeças brancas, fios de espuma ao longo da corrente e línguas de água limpa entre eles.

- **Desligado:** nenhuma (o original também não tem).
- **Baixo:** a cortina de água que cai e as quedas-d’água.
- **Médio:** também espuma na água embaixo e um pouco de névoa.
- **Alto** (o padrão): também a transparência da cortina, que se rasga em fios que aceleram na queda, mais névoa e respingos. A cortina transparente precisa da Água no Baixo ou acima.
- **Ultra:** os detalhes mais finos, uma cortina que balança, anéis que se abrem a partir da base, toda a névoa e todos os respingos.

**Custo:** está incluído no custo da água acima; só onde há uma cachoeira à vista.

## Reflexos na água em espaço de tela <!-- #screen-space-water-reflections -->

Com Água no Baixo ou acima; ligado por padrão. A água espelha a terra, as construções e as unidades acima dela, desde que estejam na tela. Desligado: ela espelha só o céu (e os reflexos com ray tracing, se ligados).

## Reflexos na água com ray tracing <!-- #ray-traced-water-reflections -->

Com Água no Baixo ou acima; desligado por padrão. As construções, árvores e unidades são espelhadas mesmo fora da tela ou escondidas, traçando raios. Os reflexos em espaço de tela continuam mostrando a terra. Precisa de uma placa de vídeo com ray tracing; veja [Gráficos](index.md#ray-tracing). **Custo:** cerca de 0,3 a 0,4 ms, a maior parte para montar a cena para os raios a cada quadro. Com as Sombras com ray tracing também ligadas, os dois juntos custam menos, pois o mapa de sombras deixa de ser desenhado.

## Nuvens na água <!-- #clouds-in-the-water -->

Com Água no Baixo ou acima e as nuvens Volumétricas; ligado por padrão. Os lagos, o mar e o gelo espelham as formas das próprias nuvens e as torres de uma tempestade, que passam junto com as nuvens do céu; as ondas quebram a imagem. Desligado: a água espelha só as cores do céu, acinzentadas por igual conforme a nebulosidade. **Custo:** cerca de 0,1 ms.

> wkbai: a água do original é o nível Original. Tudo acima dele, a correnteza e as cachoeiras são próprios do wkbai.
