---
title: Caçadora montada
order: 10
translation-of: e8dbc5ed284f
---

# Caçadora montada

<!-- gen:icon -->
![Caçadora montada](game:interface/icons/characters/pagan_mounted_bowoman.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Pagan Mounted Bowoman
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 100 comida, 30 madeira |
| Consumo de comida | 1 |
| Pontos de vida | 140 |
| Armadura | 7 (frente 2, lados 1, retaguarda 0) |
| Ataque corpo a corpo | 15 a cada 2 s |
| Ataque à distância | 18 a cada 4 s, alcance 75 m |
| Velocidade | 12 |
| Campo de visão | 15 (75 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

A caçadora montada é a arqueira a cavalo dos pagãos: velocidade 12, 140 pontos de vida e uma flecha de 18 a cada 4 segundos, com alcance de até 75 m, por 100 de comida e 30 de madeira no [estábulo](../buildings/stables.md). Precisa de um [bosque sagrado](../buildings/temple.md) e não está disponível no caminho imperial. É cavalaria leve, quase sem armadura (2 na frente, 1 nos lados, nenhuma atrás).

## Habilidades <!-- #abilities -->

- **[Disparar flecha](../commands/fire-arrow.md):** 10 flechas com a barra de mana cheia, que recarrega cerca de 1 por segundo. Sem visão livre, ela atira por cima do obstáculo, com menos precisão.
- **[Fustigar](../commands/skirmish-mode.md):** quando infantaria pesada, cavalaria pesada ou uma fera de cerco em combate do inimigo chega a menos de 37 m, mais ou menos, ela se afasta para o lado oposto e continua atirando (não em formação). [Manter posição](../commands/hold-ground.md) desliga esse comportamento.

## Forte contra <!-- #strong-against -->

- **Infantaria pesada lenta**, que o jogo considera o alvo ideal da cavalaria leve: 10 por flecha contra a frente de um [lanceiro](spearman.md), 17 nas costas.
- **Infantaria leve:** 16 por flecha contra um [arqueiro](archer.md) ou [mosqueteiro](gunner.md).
- **Camponeses e saqueadores**, que não conseguem alcançá-la.

## Fraco contra <!-- #weak-against -->

- **Cavalaria pesada:** um [cavaleiro](knight.md) causa 27 por golpe.
- **Unidades resistentes a flechas:** máquinas de cerco, sacerdotes e o [Arcanjo](michael.md) só levam um quarto do dano de uma flecha; por isso, ela não faz nada à frente de uma [manganela](mangonel.md).
- **Frentes muito blindadas:** 1 por flecha contra a frente de um [guerreiro do sol](pagan-pikeman.md) ou da [legião de mortos-vivos](undead-legion.md).

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Estábulo](../buildings/stables.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Bosque sagrado](../buildings/temple.md)
- Só para o lado pagão ou neutro: o botão some assim que você constrói: [Igreja](../buildings/church-stone.md) (o caminho imperial).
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
- [Entrar no portal sombrio](../commands/enter-dark-portal.md)
- [Não disparar](../commands/hold-fire.md)
- [Disparar à vontade](../commands/fire-at-will.md)
- [Manter posição (formação)](../commands/hold-ground.md)
- [Fustigar](../commands/skirmish-mode.md)
- [Interrogar](../commands/interrogate.md)
- [Disparar flecha](../commands/fire-arrow.md)
- [Transformar tropas em camponeses](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Formar](../commands/formation.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Fugir](../commands/run-away.md)
- [Treinar](../commands/train.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Ataque os flancos e a retaguarda do inimigo, onde a armadura é mais fina.
- Mantenha-a em movimento, com Fustigar ligado: ela é fraca no corpo a corpo.
- Contra máquinas de cerco, mande a cavalaria, não ela.
