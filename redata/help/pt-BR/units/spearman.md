---
title: Lanceiro
order: 10
translation-of: d8aee7b1220e
---

# Lanceiro

<!-- gen:icon -->
![Lanceiro](game:interface/icons/characters/unaligned_spearman.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Spearman
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 60 comida |
| Consumo de comida | 1 |
| Pontos de vida | 120 |
| Armadura | 13 (frente 8, lados 4, retaguarda 1) |
| Ataque corpo a corpo | 30 a cada 2,5 s |
| Velocidade | 3,6 |
| Campo de visão | 3 (15 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O lanceiro é o soldado regular mais barato: 60 de comida no [quartel](../buildings/barracks-stone.md), sem nenhuma pesquisa. Tem 120 pontos de vida, um golpe de 30 a cada 2,5 segundos e armadura 8 na frente, 4 nos lados e 1 na retaguarda. É infantaria pesada: sua função é segurar uma linha e deter a cavalaria.

## Forte contra <!-- #strong-against -->

- **Cavalaria pesada, de frente.** Um [cavaleiro](knight.md) causa 21 na frente de um lanceiro (29 − 8); o lanceiro devolve 18 (30 − 12). Um [ginete de batalha](heavy-horseman.md) leva 20 por golpe.
- **Cavalaria que ataca uma linha formada.** A cavalaria pesada que atinge de frente uma infantaria pesada em formação empina depois do golpe e se afasta de 25 a 35 m, a menos que ataque em cunha. Por isso, uma linha de lanças em formação quebra uma carga de cavalaria após a outra.
- **Máquinas de cerco que ele alcança.** Uma [manganela](mangonel.md) tem armadura 5 na frente: 25 por golpe.
- O próprio jogo considera cavaleiros e aríetes os melhores alvos da infantaria pesada: o [cursor de ataque](../mechanics/combat.md#unit-classes) fica verde sobre eles.

## Fraco contra <!-- #weak-against -->

- **Tropas de tiro.** Os lanceiros são o alvo ideal da cavalaria leve. Uma [caçadora montada](pagan-mounted-bowoman.md) ou um [dragão a cavalo](mounted-hand-gunner.md) é três vezes mais rápido (velocidade 12 contra 3,6), e seus disparos de 18 a 20 ainda causam de 10 a 12 pela frente e de 17 a 19 nas costas.
- **Infantaria mais pesada.** Um [homem de armas](pikeman.md) lhe causa 27 e só leva 18 de volta.
- **Flancos e retaguarda.** Armadura 4 nos lados e 1 atrás: por trás, um cavaleiro causa 28 por golpe.
- **Dano em área.** As pedras de manganelas e trabucos ferem todos num raio de 8 m, e lanceiros aglomerados perdem homens a cada disparo.

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Quartel](../buildings/barracks-stone.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada além da construção que treina a unidade e do custo.
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: não libera nenhuma construção, unidade ou pesquisa.
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Pegar a carroça](../commands/take-cart.md)
- [Entrar na formação](../commands/join-formation.md)
- [Parar](../commands/halt.md)
- [Atacar à vontade](../commands/aggression.md)
- [Manter posição](../commands/passivity.md)
- [Entrar no portal sombrio](../commands/enter-dark-portal.md)
- [Interrogar](../commands/interrogate.md)
- [Atacar (Attack)](../commands/attack.md)
- [Guarnecer](../commands/garrison.md)
- [Transformar tropas em camponeses](../commands/military-unit-convert-to-peasant.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Treinar](../commands/train.md)
- [Formar](../commands/formation.md)
- [Subir pela torre de cerco](../commands/scale-siege-tower.md)
- [Repor munição](../commands/resupply.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Fugir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Ponha os lanceiros em [linha](../commands/formation.md), de frente para a cavalaria inimiga: a linha aumenta em um quinto o ataque e a armadura ([formações](../mechanics/formations.md#bonuses)), e a cavalaria que ataca é repelida pela frente dela.
- Contra arqueiros, forme um círculo: a infantaria pesada em círculo leva 30% menos dano de projéteis.
- Use-os no começo; mais adiante, um [homem de armas](pikeman.md) ou uma [guerreira da aurora](pagan-spearwoman.md) faz melhor o mesmo trabalho.
- Para vencer lanceiros, atire neles com arqueiros montados ou ataque-os pelo lado.
