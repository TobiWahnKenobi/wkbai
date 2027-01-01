---
title: Monge
order: 10
translation-of: e32dd917e806
---

# Monge

<!-- gen:icon -->
![Monge](game:interface/icons/characters/celestial_monk.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Monk
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 10 comida |
| Pontos de vida | 80 |
| Armadura | 5 (frente 5, lados 3,75, retaguarda 0,5) |
| Ataque corpo a corpo | 8 a cada 2 s |
| Velocidade | 4 |
| Campo de visão | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O monge é um curandeiro. Todo [mosteiro](../buildings/monastery.md) ou [santo capítulo](../buildings/holy-chapter.md) concluído traz um monge; não há botão para treinar outros, e por isso um monge morto não é substituído. Os monges não recebem ordem nenhuma: trabalham por conta própria.

## Habilidades <!-- #abilities -->

- **Cura:** a cada 4 segundos, os monges de um mosteiro procuram aliados feridos num raio de 50 m dele, vão até eles e os curam depressa (15 pontos de vida a cada meio segundo, 25 com a [cirurgia](../upgrades/surgery.md)), sem custo. Quando todos estão inteiros, eles voltam ao mosteiro.
- **Refúgio:** quando um soldado inimigo chega a menos de 50 m, os monges se trancam no mosteiro até o perigo passar.
- **Proteção sagrada:** os feitiços inimigos (Encantar, Possuir, Fúria do berserker) falham contra as suas unidades num raio de 50 m de um monge.

## Forte contra <!-- #strong-against -->

- Nada em combate (um golpe de 8).

## Fraco contra <!-- #weak-against -->

- **Qualquer atacante.** Ele tem 80 pontos de vida.

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Mosteiro](../buildings/monastery.md), [Santo capítulo](../buildings/holy-chapter.md)
- **Vem de:** construir: [Santo capítulo](../buildings/holy-chapter.md), construir: [Mosteiro](../buildings/monastery.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Mosteiro](../buildings/monastery.md)
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: não libera nenhuma construção, unidade ou pesquisa.
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- Só as ordens básicas.
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Monges não são combatentes: ficam perto do mosteiro. Leve as tropas feridas de volta até lá para serem curadas de graça.
- Um mosteiro perto da frente de batalha é um hospital de campanha gratuito, mas o monge se esconde sempre que os inimigos se aproximam.
