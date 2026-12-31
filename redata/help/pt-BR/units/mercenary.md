---
title: Mercenário
order: 10
translation-of: 8ab09b0dc874
---

# Mercenário

<!-- gen:icon -->
![Mercenário](game:interface/icons/characters/unaligned_mercenary.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Mercenary
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 20 ouro |
| Pontos de vida | 120 |
| Armadura | 8 (frente 10, lados 5, retaguarda 2) |
| Ataque corpo a corpo | 25 a cada 3 s |
| Velocidade | 3 |
| Campo de visão | 3 (15 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O mercenário só cobra em ouro (20 de ouro na [taverna](../buildings/tavern-wood.md)) e não consome comida, o que o torna útil quando ela é pouca. É infantaria pesada, com 120 pontos de vida, um golpe de 25 a cada 3 segundos e armadura 10 na frente, 5 nos lados e 2 na retaguarda. Também sabe incendiar construções.

## Habilidades <!-- #abilities -->

- **[Incendiar](../commands/arson.md):** o mercenário fica 15 segundos junto a uma construção inimiga e põe fogo nela. Se for interrompido, nada queima. O fogo novo tira 5 pontos de solidez de uma vez e continua queimando, cada vez mais forte, e se espalha para as construções num raio de 25 m até que camponeses o apaguem. Uma formação que recebe essa ordem se desfaz, e cada membro põe um fogo.

## Forte contra <!-- #strong-against -->

- **Construções**, por meio do incêndio: o fogo faz muito mais do que o 0,1 de dano à solidez de cada golpe.
- **Infantaria leve:** 23 por golpe contra um [arqueiro](archer.md) ou [mosqueteiro](gunner.md).

## Fraco contra <!-- #weak-against -->

- **Infantaria pesada regular.** Ele causa 17 a cada 3 segundos a um [lanceiro](spearman.md); o lanceiro devolve 20 a cada 2,5 segundos.
- **Cavalaria:** um [cavaleiro](knight.md) causa 19 por golpe, e o mercenário devolve só 13.
- **O [Arcanjo](michael.md), [Abadom](abaddon.md) e o [beemote](behemoth.md):** mercenários ociosos fogem deles.
- Enxerga pouco (campo de visão 3) e é lento (velocidade 3).

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Taverna](../buildings/tavern-wood.md)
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
- [Atacar à vontade](../commands/aggression.md)
- [Manter posição](../commands/passivity.md)
- [Pegar a carroça](../commands/take-cart.md)
- [Entrar no portal sombrio](../commands/enter-dark-portal.md)
- [Subir pela torre de cerco](../commands/scale-siege-tower.md)
- [Interrogar](../commands/interrogate.md)
- [Incendiar](../commands/arson.md)
- [Atacar (Attack)](../commands/attack.md)
- [Transformar tropas em camponeses](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Formar](../commands/formation.md)
- [Treinar](../commands/train.md)
- [Repor munição](../commands/resupply.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Fugir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Contrate mercenários quando suas fazendas não conseguem alimentar mais soldados.
- Use-os para queimar construções inimigas isoladas enquanto o exército mantém o inimigo ocupado.
- Junte-os a unidades mais rápidas que localizem os alvos para eles.
