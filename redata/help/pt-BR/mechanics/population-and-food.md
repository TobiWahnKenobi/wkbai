---
title: Comida, população e consumo
order: 30
translation-of: adbd4673bdd7
---

# Comida, população e consumo <!-- #food-population-and-upkeep -->

Soldados comem. Cada unidade militar tem um **consumo de comida** (a maioria dos soldados a pé, 1; cavalaria e máquinas de cerco, 2; sacerdotes e criaturas grandes, mais; camponeses e milicianos, 0). Seus lavradores geram o **suprimento de comida**. Enquanto o suprimento cobre o consumo, está tudo bem; quando não cobre, sua reserva de comida vai se esgotando e, quando ela acaba, seus soldados passam fome.

## O suprimento de comida <!-- #the-food-support -->

Suprimento = **4 + número de lavradores trabalhando × suprimento por lavrador**.

| Pesquisa (na [casa das guildas](../buildings/guildhall-stone.md)) | Suprimento por lavrador |
|---|---|
| nenhuma | 4 |
| [Arado pesado](../upgrades/heavy-plough.md) | 6 |
| [Arreio de cavalo](../upgrades/horse-harness.md) | 10 |
| [Rotação de culturas](../upgrades/crop-rotation.md) | 15 |

Um lavrador só conta enquanto trabalha na fazenda (incluindo o caminho da entrega). A barra de comida, na barra superior, compara o consumo com o suprimento.

## A penalidade do consumo <!-- #the-upkeep-penalty -->

Duas coisas acontecem sempre que o seu exército come mais do que um pouco:

1. **A comida é descontada na entrega.** Cada carga de comida que um camponês entrega é reduzida na proporção consumo ÷ suprimento. Com um exército que come metade do seu suprimento, os lavradores trazem metade da comida; quando o consumo alcança ou passa o suprimento, não trazem nada. (Quando você está acima do suprimento, aparece um “0” sobre os camponeses na entrega.)
2. **A reserva se esgota.** A cada 3,1 segundos, se o consumo estiver acima do suprimento, um décimo do que falta sai da sua reserva de comida.

Ou seja, um exército pequeno e bem alimentado custa pouco; um exército perto do seu suprimento come a maior parte da colheita.

## Fome <!-- #starving -->

Quando a reserva de comida está vazia e o consumo continua acima do suprimento:

- a cada 3,1 segundos, os soldados que comem perdem pontos de vida: ao todo, um décimo do que falta, dividido entre tantos soldados quanto for a falta (um exército 20 acima do suprimento fere 20 soldados em 0,1 cada um);
- só sofrem as unidades com mais de um décimo dos pontos de vida, e **a fome nunca mata**: a unidade para em 1 ponto de vida;
- a cura é ter mais lavradores, as pesquisas agrícolas, menos soldados ou comida recebida como tributo.

Quando treinar uma unidade faria você passar do suprimento, o botão dela mostra um aviso, mas você pode treiná-la mesmo assim.

## O limite de população <!-- #the-population-limit -->

- **O que conta:** todos os seus personagens, inclusive os que guarnecem construções e os que estão a bordo de navios (os membros de um exército fantasma não contam). Camponeses contam como soldados.
- **O limite** é definido na sala (200 por padrão, até 10.000 no wkbai). No limite, o treinamento espera: a fila da construção para até abrir uma vaga.
- **Generais da IA** do nível Recruta recebem metade do limite de um jogador humano, e os Veteranos, três quartos; os generais de Elite recebem o limite inteiro ([adversários da IA](ai-opponents.md)).
- **Na campanha,** o limite cresce com as províncias que você conquista ([campanha](campaign.md)).

![A barra de comida e a população na barra superior, com um exército acima do suprimento](shot:mech-food-support)

> **wkbai.** No inverno, com as estações do wkbai ligadas, os campos ficam em pousio e o suprimento por lavrador diminui (metade num inverno ameno, um quarto num normal, nada num rigoroso). A cidade vive então da comida que guardou. Veja [estações e tempo](seasons-weather.md#fields-in-winter).
