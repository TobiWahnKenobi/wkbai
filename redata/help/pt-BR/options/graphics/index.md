---
title: Gráficos
order: 10
translation-of: 878012fd0942
---

# Gráficos <!-- #graphics -->

A aba Gráficos tem dez páginas. Juntas, elas definem até onde você enxerga, a aparência do céu, da luz, da água e do solo e o acabamento da imagem. A primeira, Qualidade, ajusta de uma vez a maior parte das outras.

| Página | O que ela define |
|---|---|
| [Qualidade](quality.md) | A qualidade gráfica como um todo (Original, Baixo, Médio, Alto, Muito alto, Ultra) e o teste de desempenho, que encontra a mais alta que seu computador roda com fluidez |
| [Visão e neblina](view-fog.md) | Até onde você enxerga, a neblina ao longe, a neblina na borda do mapa, o campo de visão |
| [Céu e tempo](sky-weather.md) | O céu, as nuvens, quanta chuva e neve é desenhada, a neve e o gelo, os arco-íris |
| [Sombras e luz](shadows-light.md) | As sombras das construções e unidades, as sombras com ray tracing, a luz do fogo e do céu, a luz indireta, a oclusão de ambiente |
| [Água](water.md) | A aparência da água, os rios com correnteza, as cachoeiras, os reflexos |
| [Terreno e grama](terrain-grass.md) | A forma e o brilho do solo, as terras além da borda do mapa, a grama |
| [Modelos](models.md) | Como as construções e unidades são iluminadas |
| [Imagem](picture.md) | Exposição, brilho, contraste, saturação |
| [Antisserrilhado](anti-aliasing.md) | Bordas suaves, upscaling, nitidez, filtragem de texturas |
| [Efeitos](effects.md) | Bloom, desfoque de movimento, tilt-shift |

## O renderizador aprimorado <!-- #the-enhanced-renderer -->

A maioria dos efeitos próprios do wkbai (nuvens volumétricas, a nova água, a grama, a tesselação, a luz do céu e do fogo, o ray tracing, o pós-processamento) precisa do renderizador aprimorado, que vem ligado por padrão (`enhancedGraphics` no [arquivo de configurações](../config-file.md#enhancedgraphics)). Sem ele, o jogo é desenhado como no original, e essas configurações não têm efeito.

## O que mais pesa <!-- #what-costs-the-most -->

Os tempos de quadro abaixo foram medidos em 1920 x 1080 com uma Radeon RX 6900 XT; uma placa de vídeo mais lenta gasta mais, mas na mesma proporção.

- **Qualidade das nuvens** no Alto ou no Ultra: com muitas nuvens à vista, o céu e as nuvens levam cerca de 3 ms por quadro no Alto e 4 ms no Ultra, contra 1 ms no Baixo (medidos em 1280 x 720; uma imagem maior custa mais). É um dos maiores custos.
- **Água** e **Cachoeiras:** cerca de 0,6 ms por quadro no Alto e 0,9 ms no Ultra a mais que no Original, em uma vista com um rio grande e uma cachoeira.
- **Antisserrilhado** AMD FSR 3.1 em resolução total: cerca de 0,5 ms; com o upscaling do FSR 3.1, ao contrário, o quadro fica mais rápido.
- **Reflexos com ray tracing:** cerca de 0,3 a 0,4 ms. As sombras com ray tracing custam cerca de 5 a 6 ms a mais que o mapa de sombras que substituem, mas dão menos trabalho ao processador ([Sombras com ray tracing](shadows-light.md#ray-traced-shadows)).
- **Luz indireta** (GI dinâmica) no Baixo ou no Alto: 0,1 a 0,3 ms.
- **Estender o mapa:** quase nada por quadro, mas preparar as terras distantes leva alguns segundos quando um mapa é carregado: poucos no Médio e no Alto, até cerca de 12 segundos no Ultra (menos depois que elas ficam guardadas no disco).
- A maioria das outras configurações (grama, neblina, arco-íris, controles de imagem, iluminação dos modelos) custa pouco demais para ser medida.

## Em um computador mais lento <!-- #on-a-slower-computer -->

O jeito mais rápido: escolha uma [qualidade gráfica](quality.md#graphics-quality) mais baixa ou deixe o [teste de desempenho](quality.md#benchmark) escolher uma. Para manter sua própria combinação, reduza primeiro estes itens, nesta ordem:

1. **Upscaling** em Qualidade ou Equilibrado ([Antisserrilhado](anti-aliasing.md#upscaling-amd-fsr)): o maior ganho pela menor perda.
2. **Qualidade das nuvens** no Baixo, ou **Nuvens** em Raios de luz ([Céu e tempo](sky-weather.md)).
3. **Água** no Médio ou no Baixo ([Água](water.md#water)).
4. **Luz indireta** desligada, **Efeitos do tempo e das estações** no Baixo.
5. **Distância da grama** e **Densidade da grama** menores ([Terreno e grama](terrain-grass.md)).

Se você partiu do Muito alto ou do Ultra, experimente também uma [distância de visão](view-fog.md#view-distance) menor e [Estender o mapa](terrain-grass.md#extend-map) em Perto ou Desligado: esses dois níveis mostram as terras muito além do mapa.

## Ray tracing <!-- #ray-tracing -->

As **Sombras com ray tracing**, os **Reflexos na água com ray tracing** e o nível Ultra de **Reflexos em construções e unidades** precisam de uma placa de vídeo capaz de traçar raios a partir dos shaders (ray tracing 1.1 do DirectX 12 ou o equivalente no Vulkan). Sem ela, voltam ao método comum e não custam nada.
