---
title: Arqueiro
order: 10
translation-of: ece76fd146b8
---

# Arqueiro

<!-- gen:icon -->
![Arqueiro](game:interface/icons/characters/unaligned_archer.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Archer
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 60 comida, 20 madeira |
| Consumo de comida | 1 |
| Pontos de vida | 50 |
| Armadura | 6 (frente 2, lados 1, retaguarda 0) |
| Ataque corpo a corpo | 15 a cada 1,5 s |
| Ataque à distância | 15 a cada 3,2 s, alcance 70 m |
| Velocidade | 5,5 |
| Campo de visão | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O arqueiro é o soldado de tiro básico: 60 de comida e 20 de madeira no [quartel](../buildings/barracks-stone.md), sem nenhuma pesquisa. Dispara flechas de 15 pontos a cada 3,2 segundos, a até 70 m, mas tem só 50 pontos de vida e armadura de 2 na frente e 0 na retaguarda.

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
- [Entrar na formação](../commands/join-formation.md)
- [Parar](../commands/halt.md)
- [Não disparar](../commands/hold-fire.md)
- [Disparar à vontade](../commands/fire-at-will.md)
- [Manter posição (formação)](../commands/hold-ground.md)
- [Fustigar](../commands/skirmish-mode.md)
- [Entrar no portal sombrio](../commands/enter-dark-portal.md)
- [Interrogar](../commands/interrogate.md)
- [Repor munição](../commands/resupply.md)
- [Subir pela torre de cerco](../commands/scale-siege-tower.md)
- [Pegar a carroça](../commands/take-cart.md)
- [Disparar flecha](../commands/fire-arrow.md)
- [Comer carniça](../commands/eat-carrion.md)
- [Transformar tropas em camponeses](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Formar](../commands/formation.md)
- [Treinar](../commands/train.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Fugir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **[Disparar flecha](../commands/fire-arrow.md):** 15 de dano, cerca de uma flecha a cada 3,2 s, alcance de 70 m. Quando não vê o alvo diretamente, dispara em arco por cima de muros e colinas, com menos precisão.
- **Munição:** 6 flechas. A munição volta sozinha, cerca de 1 ponto por segundo, e mais depressa a menos de 25 m de um [carroção de suprimentos](supply-wagon.md) (50 m com a [Logística](../upgrades/logistics.md)). Sozinha, uma flecha leva cerca de 14 s para voltar.
- **Flechas incendiárias.** Com a pesquisa [Flechas incendiárias](../upgrades/flaming-arrow.md) (na [casa das guildas](../buildings/guildhall-stone.md)), os arqueiros disparam por conta própria flechas em chamas contra construções, navios e carroças explosivas. Uma flecha em chamas gasta a munição de duas. A construção atingida pode pegar fogo, conforme sua proteção contra incêndio, e o fogo se espalha para construções a menos de 25 m.
- **[Fustigar](../commands/skirmish-mode.md):** recua para manter 30 m dos inimigos que se aproximam, sem parar de disparar.
- **[Pegar a carroça](../commands/take-cart.md)** e **[Comer carniça](../commands/eat-carrion.md)** (um arqueiro ferido pode comer carne de carneiro).

## Forte contra <!-- #strong-against -->

Os valores de dano abaixo são por golpe ou por disparo, antes dos bônus de pesquisa, experiência, altura e formação: o ataque menos a armadura do lado atingido (veja [Combate](../mechanics/combat.md)).

- **Tropas sem armadura.** Uma flecha causa 14 a um camponês ou a um lançador de dardos, 13 a um arqueiro ou a um mosqueteiro e 13 a uma caçadora montada.
- **Mosqueteiros**: o jogo considera os arqueiros mais fortes contra os mosqueteiros do que o contrário, e os arqueiros conseguem disparar por cima de obstáculos, o que os mosqueteiros não conseguem.
- **Cavalaria pelo lado ou por trás**: 10 no flanco de um cavaleiro e 14 na retaguarda, contra 3 na frente.

## Fraco contra <!-- #weak-against -->

- **Armadura de frente.** Um cavaleiro atingido de frente sofre 3, um [homem de armas](pikeman.md) 3 e um [piqueiro imperial](man-at-arms.md) 1.
- **Tudo o que tem armadura contra flechas.** Máquinas de cerco, clérigos, carroções de suprimentos, elementais, o beemote, Abadom e o Arcanjo sofrem só um quarto do dano de uma flecha: contra a frente de uma manganela, isso não é nada.
- **Cavalaria pesada.** Um cavaleiro mata um arqueiro em dois golpes (27 cada); toda cavalaria pesada é considerada forte contra arqueiros.

## Dicas <!-- #tips -->

- Coloque os arqueiros atrás de lanceiros ou homens de armas e deixe-os disparar por cima da linha.
- Mire nos flancos e na retaguarda; de frente, as tropas com armadura mal sentem as flechas.
- Mantenha um carroção de suprimentos perto deles nos combates longos; 6 flechas acabam depressa.
- Contra máquinas de cerco, use mosqueteiros ou outras máquinas, não arqueiros.
