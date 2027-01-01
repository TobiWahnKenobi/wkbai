---
title: Movimento e terreno
order: 100
translation-of: 6f06e8c52702
---

# Movimento e terreno <!-- #movement-and-terrain -->

## Velocidade e solo <!-- #speed-and-ground -->

Cada tipo de unidade tem uma velocidade básica (um camponês anda a 4, e quase toda a cavalaria é bem mais rápida). O solo muda essa velocidade:

| Solo | A pé | A cavalo |
|---|---|---|
| Calçamento (estradas, ruas da cidade) | ×1,65 | ×1,65 |
| Grama de todos os tipos | ×1 | ×1 |
| Colinas, grama com pedras, grama com floresta | ×0,85 | ×0,8 |
| Areia | ×0,8 | ×0,8 |
| Neve, terra, floresta, vau | ×0,75 | ×0,7 a ×0,75 |
| Margem | ×0,7 | ×0,75 |
| Grama com água | ×0,6 | ×0,5 |
| Rocha, montanhas | ×0,5 | ×0,5 |
| Pântano | ×0,5 | ×0,45 |

- **Encostas não atrasam ninguém.** Mesmo assim, vale a pena ocupar o terreno alto: veja [combate](combat.md#hand-to-hand-damage) e [visão](fog-of-war.md#how-far-a-unit-sees).
- **O caminho é feito em trechos.** A velocidade é definida no começo de cada trecho, por isso uma unidade mantém o ritmo da estrada por alguns metros depois de entrar na grama.
- **A cavalaria em carga** acelera perto do alvo ([combate](combat.md#hand-to-hand-damage)).
- **Formações** têm ritmo próprio ([formações](formations.md#bonuses)).

## Por onde as unidades podem passar <!-- #where-units-can-go -->

- **Tipo de solo.** Cada tipo de unidade tem uma lista dos terrenos que pode atravessar. As unidades terrestres evitam água funda, linhas de costa e leitos de rios; máquinas de cerco e carroças evitam também floresta e rocha. Barcos só navegam.
- **Inclinação.** A maioria das unidades sobe encostas de até 45°. As máquinas pesadas (aríete, bombarda, Serpe da Morte), só até 30°. Nos mapas do próprio wkbai, quando metade de um quadrado de penhasco é plana, dá para andar nessa metade ([penhascos na diagonal](../ui/editor/map-format.md#cliffs-across-the-diagonal)).
- **Água.** As unidades terrestres atravessam água rasa. O Arcanjo, Abadom e os elementais grandes atravessam qualquer profundidade. Com a [correnteza dos rios](water-and-currents.md) do wkbai ligada, a água em movimento empurra e fere as unidades que estão nela, e elas nadam até a margem.
- **Construções e muros** bloqueiam a passagem; um portão aberto deixa as unidades passarem. As unidades não bloqueiam umas às outras: passam entre si e se espalham onde param.

## Caminhos <!-- #paths -->

- Clique com o botão direito num destino: a unidade encontra um caminho que contorna os obstáculos. Se não der para chegar ao lugar, ela vai até o ponto mais próximo possível.
- Os grupos se espalham em volta do destino, em vez de se amontoarem num ponto só.
- **Pontos de passagem:** Shift + botão direito acrescenta um ponto de passagem; Ctrl + botão direito coloca um no começo da rota ([controles](../controls/index.md)).

![Uma coluna em marcha por uma estrada calçada ao lado de uma floresta](shot:mech-movement-road)

> **wkbai.** Nesta versão do wkbai, as listas de terreno e os limites de inclinação por tipo ainda não são aplicados: todas as unidades terrestres seguem as mesmas regras e sobem até 45°, máquinas de cerco e carroças podem entrar em floresta e rocha, e água com mais de 1,5 m de profundidade detém todos, menos os barcos (inclusive o Arcanjo, Abadom e os elementais). Isso está sendo ajustado para ficar como no original.

> **wkbai.** A busca de caminhos roda em várias threads e é muito mais rápida que a do original, por isso partidas grandes continuam fluidas. Com as estações do wkbai ligadas, solo molhado ou com neve atrasa ainda mais todo mundo, e dá para andar sobre rios congelados ([estações e tempo](seasons-weather.md#effects-on-play)). Com a correnteza dos rios ligada, os caminhos evitam a água que arrastaria ou feriria uma unidade ([correnteza dos rios e natação](water-and-currents.md#paths-and-the-ai)).
