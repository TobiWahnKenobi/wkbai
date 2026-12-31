---
title: Modelos
order: 60
translation-of: 76b73a577845
---

# Modelos <!-- #models -->

Como as construções, as unidades, as árvores e os objetos são iluminados.

![Gráficos > Modelos](shot:options-models)

## Brilhos nos modelos <!-- #model-highlights -->

Desligado por padrão. Ligado: os modelos são iluminados ponto a ponto, e não vértice a vértice como no original, com o reflexo do sol nas partes brilhantes: metal, pedra molhada, vidro. Modelos e texturas que trazem seus próprios mapas de superfície (como os mods HD) só mostram todos os detalhes com esta opção ligada. **Custo:** algumas leituras de textura a mais por pixel de modelo; pequeno.

## Reflexos em construções e unidades <!-- #reflections-on-buildings-and-units -->

Com Brilhos nos modelos: o que as superfícies brilhantes refletem.

- **Baixo** (o padrão): o céu e o solo.
- **Alto (espaço de tela):** também o que está na tela ao redor delas.
- **Ultra (+ ray tracing):** espaço de tela, como no Alto, e também o que está fora da tela, traçando raios. Precisa de uma placa de vídeo com ray tracing; sem ela, fica como no Alto.

**Custo:** pequeno no Baixo; o Alto e o Ultra acrescentam uma passada pela tela, e o Ultra também os raios.

## Detalhe da superfície dos modelos <!-- #model-surface-detail -->

Com Brilhos nos modelos: nas texturas sem mapa de superfície próprio, com que força as partes claras e escuras aparecem como pequenos relevos: 0 (liso) a 8, padrão 2.

## Mapeamento de oclusão de paralaxe (modelos) <!-- #parallax-occlusion-mapping-models -->

Com Brilhos nos modelos: dá relevo de verdade às texturas dos modelos HD, como as juntas entre os tijolos e os veios das tábuas, com suas próprias pequenas sombras. Precisa de texturas com mapas de altura, como as dos modelos HD ([mapas de material](../../mechanics/mods.md)).

- **Desligado**.
- **Baixo:** menos passos por raio.
- **Alto** (o padrão): o visual que os modelos tinham antes de esta configuração existir.

**Custo:** pequeno: cerca de 0,05 ms em uma vista com várias construções HD no Alto.

## Profundidade da paralaxe (modelos) <!-- #parallax-depth-models -->

Com o Mapeamento de oclusão de paralaxe (modelos) ligado: a profundidade do relevo, de 0 a 4 vezes a real (padrão 1, até 6 cm; com 4, são 24 cm). No zoom habitual do jogo, a profundidade real desloca a superfície menos de um pixel; por isso, o que mais aparece são as sombras do relevo. Aumente para ver mais. **Custo:** nenhum.

## Luz ambiente nos modelos <!-- #model-ambient-light -->

A luz que chega aos modelos de todos os lados, 0 a 1. Padrão 0,38, o do original. Valores maiores clareiam os lados na sombra.

## Luz do sol nos modelos <!-- #model-sunlight -->

A força com que o sol ilumina os modelos, 0 a 1,5. Padrão 0,78, o do original.

> wkbai: o original ilumina os modelos vértice a vértice, com os dois valores Luz ambiente nos modelos e Luz do sol nos modelos. Os brilhos, os reflexos e o detalhe da superfície são próprios do wkbai.
