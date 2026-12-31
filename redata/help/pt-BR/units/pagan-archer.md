---
title: Caçadora da aurora
order: 10
translation-of: 0b8ae7bd6209
---

# Caçadora da aurora

<!-- gen:icon -->
![Caçadora da aurora](game:interface/icons/characters/pagan_archer.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Pagan Archer
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 100 comida, 50 madeira |
| Consumo de comida | 1 |
| Pontos de vida | 60 |
| Armadura | 6 (frente 3, lados 1, retaguarda 0) |
| Ataque corpo a corpo | 15 a cada 2 s |
| Ataque à distância | 20 a cada 4 s, alcance 70 m |
| Velocidade | 5 |
| Campo de visão | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

A caçadora da aurora é a arqueira pagã: uma flecha de 20 a cada 4 segundos, com alcance de até 70 m, e 60 pontos de vida, por 100 de comida e 50 de madeira no [salão dos guerreiros](../buildings/hall-of-warriors.md). É infantaria leve, quase sem armadura (3 na frente, 1 nos lados, nenhuma atrás).

## Habilidades <!-- #abilities -->

- **[Disparar flecha](../commands/fire-arrow.md):** 10 flechas com a barra de mana cheia, que recarrega cerca de 1 por segundo. Sem visão livre, ela atira por cima do obstáculo, com menos precisão.
- **[Fustigar](../commands/skirmish-mode.md):** ela recua diante de infantaria pesada, cavalaria pesada ou uma fera de cerco em combate do inimigo a menos de 35 m, mais ou menos, e atira enquanto recua (não em formação, nem com infantaria pesada sua logo à frente). [Manter posição](../commands/hold-ground.md) desliga esse comportamento.

## Forte contra <!-- #strong-against -->

- **Tropas leves:** 18 por flecha contra um [arqueiro](archer.md), 19 contra um camponês.
- **Cavalaria, pelo lado ou por trás:** um [cavaleiro](knight.md) leva 15 pelo lado e 19 por trás (8 pela frente).
- **Lanceiros:** 12 por flecha contra a frente de um [lanceiro](spearman.md).

## Fraco contra <!-- #weak-against -->

- **Cavalaria pesada que a alcança:** a infantaria leve é um dos melhores alvos da cavalaria pesada; um [cavaleiro](knight.md) causa 26 por golpe e a mata em três.
- **Unidades resistentes a flechas:** máquinas de cerco, sacerdotes, o [Arcanjo](michael.md) e os gigantes levam um quarto do dano de uma flecha, que a armadura deles costuma absorver por inteiro.
- **Frentes blindadas:** 2 por flecha contra um [guerreiro do sol](pagan-pikeman.md), 1 contra a [legião de mortos-vivos](undead-legion.md).

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Salão dos guerreiros](../buildings/hall-of-warriors.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Salão dos guerreiros](../buildings/hall-of-warriors.md)
- Só para o lado pagão ou neutro: o botão some assim que você constrói: [Igreja](../buildings/church-stone.md) (o caminho imperial).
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
- [Disparar flecha](../commands/fire-arrow.md)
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

## Dicas <!-- #tips -->

- Mantenha-a atrás de uma linha de guerreiras da aurora ou guerreiros do sol e deixe que Fustigar a faça recuar.
- Atire de um terreno alto: cada metro acima do alvo acrescenta 5% de dano.
- Construir [o Homem de Vime](../buildings/wickerman.md) transforma todas as suas caçadoras da aurora na [caçadora do sol](pagan-archer-upgrade.md), mais forte.
