---
title: Espião
order: 10
translation-of: 878aab0f2c28
---

# Espião

<!-- gen:icon -->
![Espião](game:interface/icons/characters/unaligned_spy.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Spy
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 100 comida, 50 ouro |
| Consumo de comida | 1 |
| Pontos de vida | 120 |
| Armadura | 5 (frente 5, lados 3,75, retaguarda 0,5) |
| Ataque corpo a corpo | 15 a cada 2 s |
| Velocidade | 3 |
| Campo de visão | 10 (50 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O espião trabalha atrás das linhas inimigas. Anda disfarçado de camponês, esconde-se em carroças, incendeia construções, explode portões e atrai camponeses inimigos para o seu lado. Custa 100 de comida e 50 de ouro na [taverna](../buildings/tavern-wood.md), tem 120 pontos de vida e enxerga a 50 m, mas não luta melhor que um camponês (golpe de 15, armadura 5).

## Habilidades <!-- #abilities -->

- **Disfarce:** para o inimigo, um espião sempre parece um camponês, e os soldados inimigos não o atacam por conta própria. Ele é desmascarado quando um [sacerdote](priest.md) ou bispo (25 m), inquisidor (70 m), suma sacerdotisa (30 m), arquidruida (35 m) ou espião (50 m) do inimigo o vê; então todos o atacam. Quando não vê mais nenhum deles, volta a se disfarçar. Batedores e torres não o reconhecem. Saiba mais em [disfarces e espiões](../mechanics/disguises-and-spies.md).
- **[Subir na carroça](../commands/enter-cart.md):** o espião se esconde numa carroça, um espião por carroça, e viaja sem ser visto. Sai quando a carroça entrega a carga ou é destruída. A cada 4 segundos, você vê de relance onde a carroça está.
- **[Explodir portões](../commands/blow-open-gates.md):** 10 segundos junto a um portão inimigo o destroem de vez.
- **[Espionar infantaria](../commands/spy-on-infantry.md):** 5 segundos num quartel ou salão dos guerreiros inimigo revelam por pouco tempo no mapa todos os soldados a pé daquele jogador.
- **[Incendiar](../commands/arson.md):** 15 segundos junto a uma construção inimiga põem fogo nela.
- **[Missão sagrada](../commands/start-mission.md):** depois que você constrói um [mosteiro](../buildings/monastery.md), a cada 20 segundos o camponês inimigo mais próximo num raio de 25 m vem rezar com o espião, anda até o seu mosteiro e se torna seu [arqueiro](archer.md), [escudeiro](mounted-spearman.md) ou [lanceiro](spearman.md) (enquanto você estiver abaixo do limite de população). [Parar de converter camponeses inimigos](../commands/stop-mission.md) encerra a missão.

## Forte contra <!-- #strong-against -->

- **Portões e construções**, pelos truques, não pela lâmina.
- **Camponeses inimigos**, que a missão dele transforma em soldados seus.

## Fraco contra <!-- #weak-against -->

- **Clero e conjuradores** que o desmascaram e, depois disso, qualquer soldado.
- Em luta aberta, perde para quase tudo.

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
- **Pode se transformar em, ou invocar:** [Arqueiro](archer.md), [Escudeiro](mounted-spearman.md), [Lanceiro](spearman.md)
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Pegar a carroça](../commands/take-cart.md)
- [Subir na carroça](../commands/enter-cart.md)
- [Parar](../commands/halt.md)
- [Explodir portões](../commands/blow-open-gates.md)
- [Espionar infantaria](../commands/spy-on-infantry.md)
- [Interrogar](../commands/interrogate.md)
- [Incendiar](../commands/arson.md)
- [Atacar (Attack)](../commands/attack.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Guarnecer](../commands/garrison.md)
- [Repor munição](../commands/resupply.md)
- [Fugir](../commands/run-away.md)
- [Mover](../commands/move.md)
- [Missão sagrada](../commands/start-mission.md)
- [Parar de converter camponeses inimigos](../commands/stop-mission.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Abra um portão inimigo com [Explodir portões](../commands/blow-open-gates.md) bem na hora em que o exército chega.
- Entre numa cidade inimiga dentro de uma carroça e saia de fininho quando ela fizer a entrega.
- Antes de mandar um espião, veja se há sacerdotes inimigos: basta um à vista para acabar com o disfarce.
- Seus próprios sacerdotes e espiões desmascaram os espiões inimigos; mantenha um perto do quartel e dos portões.
