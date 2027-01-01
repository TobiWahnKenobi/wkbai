---
title: Mosqueteiro com baioneta
order: 10
translation-of: a1362943de18
---

# Mosqueteiro com baioneta

<!-- gen:icon -->
![Mosqueteiro com baioneta](game:interface/icons/characters/tech_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Gunner Bayonet
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 100 comida, 15 ouro |
| Consumo de comida | 1 |
| Pontos de vida | 80 |
| Armadura | 6 (frente 10, lados 5, retaguarda 2) |
| Ataque corpo a corpo | 35 a cada 3 s |
| Dano a construções | 1 por projétil |
| Velocidade | 4,5 |
| Campo de visão | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

Depois da pesquisa [Baioneta](../upgrades/upgrade-to-bayonet.md) (no [scriptorium](../buildings/scriptorium.md) ou na [universidade](../buildings/university.md), 180 s), todo [mosqueteiro](gunner.md) vira um mosqueteiro com baioneta. Ele dispara como um mosqueteiro, mas tem 80 pontos de vida em vez de 50 e armadura de 5 na frente. Com a baioneta calada, vira infantaria pesada: não pode disparar, mas luta no corpo a corpo com um golpe de 35 pontos a cada 3 segundos e armadura de 10 na frente.

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Quartel](../buildings/barracks-stone.md)
- **Vem de:** [Mosqueteiro](gunner.md), [Baioneta](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Baioneta](../upgrades/upgrade-to-bayonet.md)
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
- [Formar](../commands/formation.md)
- [Tirar a baioneta](../commands/convert-to-gunner.md)
- [Treinar](../commands/train.md)
- [Subir pela torre de cerco](../commands/scale-siege-tower.md)
- [Repor munição](../commands/resupply.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Fugir](../commands/run-away.md)
- [Mover](../commands/move.md)
- [Não disparar](../commands/hold-fire.md)
- [Disparar à vontade](../commands/fire-at-will.md)
- [Manter posição (formação)](../commands/hold-ground.md)
- [Fustigar](../commands/skirmish-mode.md)
- [Disparar (bala)](../commands/fire-bullet.md)
- [Calar baioneta](../commands/convert-to-bayonet.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **Mosquete (sem a baioneta):** [Disparar (bala)](../commands/fire-bullet.md), 20 de dano a cada 4 s, mais ou menos, alcance de 70 m, 16 disparos, precisa de uma linha de tiro livre. As balas atravessam a armadura contra flechas.
- **[Calar baioneta](../commands/convert-to-bayonet.md):** encaixa a baioneta. Agora ele luta como infantaria pesada e não pode mais disparar.
- **[Tirar a baioneta](../commands/convert-to-gunner.md):** retira a baioneta para voltar a disparar.
- Cada troca leva o tempo da animação de recarga do soldado.

## Forte contra <!-- #strong-against -->

Os valores de dano abaixo são por golpe ou por disparo, antes dos bônus de pesquisa, experiência, altura e formação: o ataque menos a armadura do lado atingido (veja [Combate](../mechanics/combat.md)).

- **Cavalaria pesada, com a baioneta calada.** 23 por golpe contra a frente de um cavaleiro, e o cavaleiro só lhe causa 19 de volta. O jogo o considera forte contra a cavalaria pesada, e a cavalaria pesada que o ataca de frente em formação recua.
- **Máquinas de cerco e clérigos, com o mosquete**, como o mosqueteiro comum: 15 por bala onde as flechas não fazem nada.

## Fraco contra <!-- #weak-against -->

- **Projéteis, com a baioneta calada.** Ele não pode mais revidar os disparos; o jogo considera os arqueiros e os arqueiros montados fortes contra ele.
- **Cavalaria leve**: os lançadores de dardos e os arqueiros montados mantêm distância.
- **A verdadeira infantaria pesada em um corpo a corpo demorado**: um [homem de armas](pikeman.md) lhe causa 25 por golpe.

## Dicas <!-- #tips -->

- Dispare enquanto o inimigo se aproxima e cale as baionetas quando a cavalaria chegar perto, em vez de deixar que ela atropele os mosqueteiros.
- Tire as baionetas quando a cavalaria tiver ido embora: as balas de um mosqueteiro valem mais que a lâmina.
