---
title: Dragão a cavalo
order: 10
translation-of: b80021e41b3e
---

# Dragão a cavalo

<!-- gen:icon -->
![Dragão a cavalo](game:interface/icons/characters/tech_mounted_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Mounted Hand Gunner
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 100 comida, 20 ouro |
| Consumo de comida | 1 |
| Pontos de vida | 120 |
| Armadura | 7 (frente 1, lados 0, retaguarda 0) |
| Ataque corpo a corpo | 22 a cada 2 s |
| Ataque à distância | 20 a cada 4 s, alcance 75 m |
| Velocidade | 12 |
| Campo de visão | 15 (75 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O dragão a cavalo é um cavalariano com arma de fogo: velocidade 12, 120 pontos de vida e um tiro de 20 a cada 4 segundos, com alcance de até 75 m, por 100 de comida e 20 de ouro no [estábulo](../buildings/stables.md). Precisa da [pólvora](../upgrades/celestial-gunpowder.md) e não está disponível no caminho pagão. É cavalaria leve, quase sem armadura (1 na frente, nenhuma no resto).

## Habilidades <!-- #abilities -->

- **[Disparar (bala)](../commands/fire-bullet.md):** 13 tiros com a barra de mana cheia; ela recarrega cerca de 1 por segundo, mais rápido perto de um [carroção de suprimentos](supply-wagon.md). Ele precisa de uma linha de visão livre e não atira por cima de morros nem de muros.
- **Balas não são flechas:** as unidades que quase não sentem as flechas (máquinas de cerco, sacerdotes, o Arcanjo) levam o dano inteiro de uma bala, menos a armadura.
- **[Fustigar](../commands/skirmish-mode.md):** quando infantaria pesada, cavalaria pesada ou uma fera de cerco em combate do inimigo chega a menos de 37 m, mais ou menos, ele se afasta para o lado oposto e continua atirando. Não faz isso em formação, nem quando há uma cerca de estacas ou infantaria pesada sua logo à frente dele. [Manter posição](../commands/hold-ground.md) desliga esse comportamento.
- **[Seguir a próxima unidade selecionada](../commands/follow.md)** o mantém junto de outra unidade.

## Forte contra <!-- #strong-against -->

- **Infantaria pesada lenta**, que o jogo considera o alvo ideal da cavalaria leve: 12 por tiro contra a frente de um [lanceiro](spearman.md), 19 nas costas, e o lanceiro não consegue alcançá-lo.
- **Máquinas de cerco e sacerdotes:** 15 por tiro contra uma [manganela](mangonel.md), em que um arqueiro não faz nada.
- **Infantaria leve:** 18 por tiro contra um [arqueiro](archer.md).

## Fraco contra <!-- #weak-against -->

- **Cavalaria pesada:** um [cavaleiro](knight.md) causa 28 por golpe e o mata em cinco.
- **Qualquer corpo a corpo:** o golpe dele é de 22, mas com armadura 1 ele perde toda luta de perto.
- **Arqueiros:** um [arqueiro](archer.md) causa 14 por flecha.
- Morros, muros e bosques que tapam a visão dele.

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Estábulo](../buildings/stables.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Pólvora](../upgrades/celestial-gunpowder.md)
- Só para o lado imperial ou neutro: o botão some assim que você constrói: [Mastro de maio](../buildings/maypole.md) (o caminho pagão).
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
- [Não disparar](../commands/hold-fire.md)
- [Disparar à vontade](../commands/fire-at-will.md)
- [Manter posição (formação)](../commands/hold-ground.md)
- [Fustigar](../commands/skirmish-mode.md)
- [Seguir a próxima unidade selecionada](../commands/follow.md)
- [Interrogar](../commands/interrogate.md)
- [Disparar (bala)](../commands/fire-bullet.md)
- [Transformar tropas em camponeses](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Formar](../commands/formation.md)
- [Repor munição](../commands/resupply.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Fugir](../commands/run-away.md)
- [Treinar](../commands/train.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Chegue, atire, saia: ele serve para incursões, não para a linha de batalha. Deixe Fustigar ligado para que ele se afaste sozinho das tropas pesadas.
- Atire nas máquinas de cerco e no clero do inimigo, que os arqueiros mal conseguem ferir.
- Mantenha lanceiros seus perto dele para afastar a cavalaria.
