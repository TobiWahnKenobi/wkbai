---
title: Mosqueteiro
order: 10
translation-of: 45b44ca213fc
---

# Mosqueteiro

<!-- gen:icon -->
![Mosqueteiro](game:interface/icons/characters/tech_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Gunner
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 100 comida, 15 ouro |
| Consumo de comida | 1 |
| Pontos de vida | 50 |
| Armadura | 6 (frente 2, lados 1, retaguarda 0) |
| Ataque corpo a corpo | 15 a cada 2 s |
| Ataque à distância | 20 a cada 4,2 s, alcance 70 m |
| Dano a construções | 1 por projétil |
| Velocidade | 5,5 |
| Campo de visão | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O mosqueteiro dispara um mosquete com 20 de dano a cada 4 segundos, mais ou menos, a até 70 m. Custa 100 de comida e 15 de ouro no [quartel](../buildings/barracks-stone.md) e exige a [melhoria da bombarda](../upgrades/gunpowder.md), a [Pólvora](../upgrades/celestial-gunpowder.md) ou uma [universidade](../buildings/university.md). Deixa de ser oferecido quando você segue um caminho puro (estátua do Arcanjo ou Homem de Vime). Tem 50 pontos de vida e armadura de 2 na frente.

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Quartel](../buildings/barracks-stone.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Bombarda (pesquisa)](../upgrades/gunpowder.md) ou [Pólvora](../upgrades/celestial-gunpowder.md) ou construir: [Universidade](../buildings/university.md)
- Não nos caminhos puros: o botão some assim que você constrói: [Estátua do Arcanjo](../buildings/michael-statue.md) ou [O Homem de Vime](../buildings/wickerman.md).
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
- [Pegar a carroça](../commands/take-cart.md)
- [Entrar no portal sombrio](../commands/enter-dark-portal.md)
- [Interrogar](../commands/interrogate.md)
- [Disparar (bala)](../commands/fire-bullet.md)
- [Transformar tropas em camponeses](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Formar](../commands/formation.md)
- [Treinar](../commands/train.md)
- [Subir pela torre de cerco](../commands/scale-siege-tower.md)
- [Repor munição](../commands/resupply.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Fugir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **[Disparar (bala)](../commands/fire-bullet.md):** 20 de dano, um disparo a cada 3,4–5 s, alcance de 70 m. Precisa de uma linha de tiro livre: não dispara por cima de muros nem de colinas.
- **As balas atravessam a armadura contra flechas.** Máquinas de cerco, clérigos e monstros que nem sentem as flechas sofrem o dano inteiro das balas.
- **Munição:** 16 disparos. A munição volta sozinha, cerca de 1 ponto por segundo, e mais depressa a menos de 25 m de um [carroção de suprimentos](supply-wagon.md) (50 m com a [Logística](../upgrades/logistics.md)).
- **[Fustigar](../commands/skirmish-mode.md):** recua para manter 40 m dos inimigos que se aproximam.
- **[Pegar a carroça](../commands/take-cart.md).**
- A pesquisa [Baioneta](../upgrades/upgrade-to-bayonet.md) transforma todos os mosqueteiros em [mosqueteiros com baioneta](gunner-bayonet.md).

## Forte contra <!-- #strong-against -->

Os valores de dano abaixo são por golpe ou por disparo, antes dos bônus de pesquisa, experiência, altura e formação: o ataque menos a armadura do lado atingido (veja [Combate](../mechanics/combat.md)).

- **Máquinas de cerco e clérigos.** 15 por bala contra uma manganela, uma bombarda ou um bispo, contra os quais uma flecha não faz nada.
- **Tropas leves**: 18 contra um arqueiro, 19 contra um camponês ou um lançador de dardos.
- **Armadura, melhor do que as flechas**: 8 contra a frente de um cavaleiro ou de um [homem de armas](pikeman.md), enquanto uma flecha causa 3.

## Fraco contra <!-- #weak-against -->

- **Arqueiros**: o jogo considera os arqueiros mais fortes contra os mosqueteiros do que o contrário, e os arqueiros conseguem disparar por cima de obstáculos, enquanto o mosqueteiro precisa ver o alvo.
- **Cavalaria pesada.** Um cavaleiro causa 27 por golpe: bastam dois golpes. A cavalaria pesada é considerada forte contra todas as tropas de tiro.
- **As armaduras mais pesadas**: 2 contra um [guerreiro do sol](pagan-pikeman.md), 1 contra um [beemote](behemoth.md) ou [Abadom](abaddon.md).

## Dicas <!-- #tips -->

- Os mosqueteiros são frágeis (50 pontos de vida): mantenha-os atrás de uma linha.
- Use-os contra o que as flechas não ferem: máquinas, clérigos e monstros com armadura contra flechas.
- Dê a eles terreno aberto; atrás de uma sebe ou de uma elevação, eles não disparam.
