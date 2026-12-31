---
title: Terreno e grama
order: 50
translation-of: 55d007fd5509
---

# Terreno e grama <!-- #terrain-and-grass -->

O solo: sua forma e seu brilho, as terras desenhadas além da borda do mapa, a grama que o cobre e como as árvores e a grama se movem ao vento.

![Gráficos > Terreno e grama](shot:options-terrain)

## Fresnel do solo (brilho do céu) <!-- #ground-fresnel-sky-sheen -->

Quanto o solo reflete o céu quando você o olha de um ângulo baixo, como o solo real: 0 (desligado) a 1, padrão 0,35. **Custo:** cerca de 0,1 ms quando há muito solo distante à vista.

## Tesselação do terreno <!-- #terrain-tessellation -->

Perto da câmera, o solo é dividido em pedaços menores e suavizado entre os pontos de altura do mapa, para que as colinas fiquem redondas, sem facetas. As construções e unidades ficam sobre o solo suavizado; as alturas do próprio jogo não mudam. Nos mapas próprios do wkbai, os penhascos que cruzam a grade na diagonal continuam com faces retas, em vez de ser arredondados em degraus ([penhascos na diagonal](../../ui/editor/map-format.md#cliffs-across-the-diagonal)).

- **Desligado:** o solo do original.
- **Baixo:** até 4 pedaços por lado do quadrado.
- **Médio** (o padrão): até 8.
- **Alto:** até 16.

Precisa de uma placa de vídeo com suporte a tesselação. **Custo:** pequeno no Médio, maior no Alto com a câmera baixa.

## Mapeamento de oclusão de paralaxe (terreno) <!-- #parallax-occlusion-mapping-terrain -->

Dá relevo de verdade às texturas do solo: pedras, sulcos e torrões se destacam, escondem o que está atrás e projetam suas próprias pequenas sombras. Precisa de texturas do solo com mapas de altura, de um mod ou pacote de texturas ([mapas de material](../../mechanics/mods.md#material-maps-for-the-ground)); as texturas do próprio jogo não têm nenhum; por isso, sem um pacote desses, esta configuração não muda nada.

- **Desligado** (o padrão).
- **Baixo**, **Médio**, **Alto:** mais passos ao longo de cada raio de visão e de sol, para um relevo mais fino com bordas mais limpas.

O solo distante, cujo relevo teria menos de um terço de pixel de profundidade, é desenhado sem ele. **Custo:** até cerca de 0,5 ms com solo próximo enchendo a tela no Alto, cerca de 0,2 ms nas vistas habituais (Radeon RX 6900 XT, 1920 x 1080).

## Profundidade da paralaxe (terreno) <!-- #parallax-depth-terrain -->

Com o Mapeamento de oclusão de paralaxe (terreno) ligado: a profundidade do relevo do solo, de 0 a 4 vezes a real (padrão 1, até 12 cm; com 4, são 48 cm). No zoom habitual do jogo, a profundidade real parece rasa: aumente para ver melhor o relevo. **Custo:** nenhum.

## Estender o mapa <!-- #extend-map -->

A terra continua além da borda do mapa, com colinas, costas e mares feitos para combinar com ele; assim, o mundo não acaba na fronteira. Ela é só desenhada: as unidades não podem ir até lá, e o jogo em si não muda. Um mapa que traz suas próprias terras distantes (o mapa de um lugar real, por exemplo) mostra essas ([terras distantes gravadas](../../ui/editor/map-format.md#stored-far-land)); um mapa também pode indicar o que há além de cada lado, como um mar, montanhas ou por onde seguem seus rios ([indicações para as terras distantes](../../ui/editor/map-format.md#hints-for-the-far-land)). As terras distantes seguem o visual do próprio mapa: o solo e a grama continuam além da borda, as árvores são das espécies do mapa, as de um mapa de deserto (com mais de 30% da terra coberta de areia) prosseguem como areia com poucas árvores, as montanhas são brancas acima da linha de neve do mapa, e o sol cintila no mar delas como na água do mapa.

- **Desligado** (o padrão).
- **Perto:** uma faixa de terra em volta do mapa, com 64 quadrados de largura.
- **Longe:** terras menos detalhadas mais adiante, até cerca de 3,6 km além do mapa.
- **Horizonte:** até cerca de 30 km, até onde a vista alcança.

Para ver Longe e Horizonte, você precisa de uma [distância de visão](view-fog.md#view-distance) grande; as qualidades Muito alto e Ultra já a definem.

A mudança é aplicada quando você clica em OK (e quando um mapa é carregado), pois preparar as terras distantes leva alguns segundos. Não aparece no editor de mapas. **Custo:** quase nada por quadro (0,1 a 0,2 ms); o tempo de preparo está em Detalhe do mapa estendido.

## Detalhe do mapa estendido <!-- #extend-map-detail -->

Com Estender o mapa em Longe ou Horizonte: o nível de detalhe das terras distantes: **Baixo**, **Médio** (o padrão), **Alto** ou **Ultra**. Cada nível é duas vezes mais fino que o anterior. **Custo:** o tempo de preparo quando um mapa é carregado: alguns segundos no Médio e no Alto, até cerca de 12 segundos no Ultra. Guardá-las no disco (abaixo) poupa esse tempo na próxima vez.

## Texturas das terras distantes <!-- #far-land-textures -->

Com Estender o mapa em Longe ou Horizonte; ligado nas qualidades Muito alto e Ultra, desligado abaixo delas. As terras distantes mostram as imagens de solo do mapa (grama, floresta, areia, rocha e neve) sobre suas cores: na escala de um quadrado perto do mapa e cada vez maiores ao longe, até restarem só as cores. Desligado, aparecem só as cores. **Custo:** algumas leituras de textura para cada pixel das terras distantes.

## Árvores nas terras distantes <!-- #far-land-trees -->

Com Estender o mapa em Longe ou Horizonte; ligado nas qualidades Muito alto e Ultra, desligado abaixo delas. As matas e os bosques das terras distantes ganham árvores, até cerca de 4 km além do mapa: imagens das espécies do próprio mapa, na mesma mistura, vistas do lado de onde você olha e iluminadas como as terras em volta delas (sol, sombras das colinas, céu, neve e bruma). A mais de 1,2 km, aproximadamente, elas rareiam, e as que restam são um pouco maiores. Não projetam sombras próprias; veja Sombras das árvores distantes. **Custo:** cerca de 0,5 ms por quadro em um mapa grande com umas 20.000 árvores distantes, e menos de um segundo, uma vez, quando as terras distantes são preparadas.

## Sombras das árvores distantes <!-- #far-land-tree-shadows -->

Com Árvores nas terras distantes; ligado no Muito alto e no Ultra, desligado abaixo deles. Uma sombra suave sob cada árvore distante: uma mancha escura ao pé dela com qualquer luz e a sombra da copa no lado oposto ao sol, mais comprida quando o sol está baixo, que se apaga à noite, sob as nuvens e na bruma. **Custo:** pequeno demais para ser medido.

## Sombras das terras distantes <!-- #far-land-shadows -->

Com Estender o mapa em Longe ou Horizonte; ligado por padrão. As colinas das terras distantes fazem sombra umas nas outras com o sol baixo. O preparo demora um pouco mais.

## Guardar as terras distantes no disco <!-- #keep-the-far-land-on-disk -->

Com Estender o mapa em Longe ou Horizonte; ligado por padrão. Depois de prontas, as terras distantes ficam guardadas na sua pasta de usuário e só são refeitas quando muda o mapa ou uma configuração que as altera. A próxima partida no mesmo mapa começa mais cedo.

## Espaço para as terras distantes (MB) <!-- #far-land-cache-size-mb -->

Com Guardar as terras distantes no disco: o espaço máximo que elas podem ocupar, 256 a 32.768 MB, em passos de 256; padrão 4.096. Quando o espaço acaba, saem primeiro as terras distantes usadas há mais tempo.

## Árvores ao vento <!-- #trees-in-the-wind -->

Como as árvores e os arbustos se movem com o [vento](../../ui/frontend/skirmish/wind.md) da partida. O tronco continua enraizado, e a copa e os galhos se curvam a favor do vento, mais com vento forte e nas rajadas. As árvores balançam em algumas dezenas de grupos, para que as vizinhas não se movam ao mesmo tempo. As sombras se curvam com elas, também as [sombras com ray tracing](shadows-light.md#ray-traced-shadows).

- **Desligado:** as árvores ficam paradas.
- **Balanço:** as árvores se curvam e balançam.
- **Balanço e folhas** (o padrão): também os ramos finos e as folhas tremulam.

Com o Vento desligado na sala, as árvores e a grama ainda se movem como em uma brisa leve e constante. **Custo:** praticamente nenhum (no máximo cerca de 0,04 ms com centenas de árvores à vista).

As florestas grandes são desenhadas pela própria placa de vídeo: as árvores paradas ficam nela, que escolhe e desenha as que estão à vista, com as sombras. Um mapa com 30.000 árvores é desenhado várias vezes mais rápido que antes. Uma árvore que está sendo cortada, está selecionada ou está sob o mouse é desenhada do modo antigo enquanto isso dura. Se as florestas aparecerem erradas na sua placa de vídeo, [`forest`](../config-file.md#forest) desliga esse recurso.

## Luz através das folhas e da pele <!-- #light-through-leaves-and-skin -->

Ligado (o padrão): a luz do sol atravessa as folhas; por isso, uma copa iluminada por trás brilha em verde-amarelado, mais forte quando você olha através dela na direção do sol. Na pele, a luz contorna as formas com suavidade e um tom quente. **Custo:** muito pequeno.

## Grama <!-- #grass -->

Ligado (o padrão): folhas de grama crescem no solo verde perto da câmera. Elas tomam a cor e a luz do solo em que crescem; assim, um prado e o solo entre as folhas e além delas parecem uma só superfície. Bem perto da câmera, cada folha tem seu próprio tom, um pouco mais claro ou escuro, mais amarelo ou azulado, em manchas de alguns metros; entre cerca de 15 m e 70 m de distância, isso se dissolve na cor do solo. Um trecho de terra, rocha ou areia no meio de quadrados de grama não tem folhas.

## Grama ao vento <!-- #grass-in-the-wind -->

Com Grama: como as folhas se movem com o [vento](../../ui/frontend/skirmish/wind.md) da partida.

- **Desligado:** as folhas ficam paradas.
- **Ondas:** as folhas se inclinam a favor do vento, e ondas de rajadas correm pela grama.
- **Campo** (o padrão): o vento junto ao solo. É mais calmo no abrigo de colinas, matas, construções e muros e mais forte no alto das elevações. As rajadas passam em manchas, a direção do vento gira um pouco, e as pontas tremulam.

**Custo:** Ondas, quase nada; Campo, cerca de 0,14 ms a mais.

## Densidade da grama <!-- #grass-density -->

Com Grama: quantas folhas crescem em cada unidade quadrada de solo, 0 a 24, padrão 3. **Custo:** pequeno; mais folhas dão mais o que desenhar com a câmera baixa.

## Altura da grama <!-- #grass-height -->

Com Grama: a altura das folhas, de 0,2 a 3 vezes a habitual, padrão 1.

## Distância da grama <!-- #grass-distance -->

Com Grama: até que distância da câmera a grama é desenhada, 10 a 250 unidades, padrão 80. **Custo:** quanto mais longe, mais folhas para desenhar.

## Relevo do terreno (bump mapping) <!-- #terrain-bump-mapping -->

Ligado (o padrão): a textura do solo mostra pequenos relevos na luz, como no original.

> wkbai: o solo do original tem o bump mapping e nada mais do que há nesta página. O original não tem vento.
