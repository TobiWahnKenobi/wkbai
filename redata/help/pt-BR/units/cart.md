---
title: Carroça
order: 10
translation-of: 8244ef2a7335
---

# Carroça

<!-- gen:icon -->
![Carroça](game:interface/icons/characters/unaligned_cart.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cart
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 50 comida, 50 madeira |
| Pontos de vida | 400 |
| Armadura | 5 (frente 5, lados 3,5, retaguarda 0,5) |
| Ataque corpo a corpo | 15 a cada 2 s |
| Velocidade | 5 |
| Campo de visão | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

A carroça transporta mercadorias: até 500 de comida, madeira e ouro no total, de uma aldeia ou de um porto até as suas reservas, ou até uma construção que receba entregas. Tem 400 pontos de vida e armadura de 5 na frente, mas o golpe de 15 pontos não é uma defesa de verdade.

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Aldeia](../buildings/village-wood.md), [Castelo imperial](../buildings/castle-celestial.md), [Castelo pagão](../buildings/castle-pagan.md), [Castelo renascentista](../buildings/castle-tech.md), [Palácio imperial](../buildings/palace-celestial.md), [Palácio pagão](../buildings/palace-pagan.md), [Palácio renascentista](../buildings/palace-tech.md), [Solar](../buildings/manor.md), [Torre de menagem imperial](../buildings/keep-celestial.md), [Torre de menagem pagã](../buildings/keep-pagan.md), [Torre de menagem renascentista](../buildings/keep-tech.md)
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
- [Parar](../commands/halt.md)
- [Interrogar](../commands/interrogate.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Repor munição](../commands/resupply.md)
- [Levar os recursos da aldeia às reservas](../commands/transport-resources-from-village-to-global-stocks.md)
- [Entregar recursos (carroça, volta à aldeia)](../commands/cart-deliver-resources-to-deliverable-building-and-return-to-village.md)
- [Entregar recursos (a uma construção)](../commands/deliver-resources-to-deliverable-building.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Fugir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **[Levar os recursos da aldeia às reservas](../commands/transport-resources-from-village-to-global-stocks.md):** clique com o botão direito em uma aldeia ou em um porto. A carroça espera até haver pelo menos 50 de mercadorias, carrega, leva tudo pela linha de suprimentos da aldeia ou até o palácio, o armazém ou a aldeia mais próxima, e volta. Repete isso até você lhe dar outra ordem.
- **[Entregar recursos (a uma construção)](../commands/deliver-resources-to-deliverable-building.md)** e **[Entregar recursos (carroça, volta à aldeia)](../commands/cart-deliver-resources-to-deliverable-building-and-return-to-village.md):** leva a carga a uma construção que aceite entregas.
- **Perda do condutor.** Quando a carroça cai a um quarto dos pontos de vida (100), o condutor morre. A carroça para, conserva a carga e fica com só 40 pontos de vida. Qualquer soldado com a ordem [Pegar a carroça](../commands/take-cart.md) (arqueiros, mosqueteiros, lançadores de dardos, bárbaros, cavaleiros e outros) pode subir nela: a carroça passa a ser do jogador dele, com todos os pontos de vida e com a carga.
- Pode ser transportada em uma [coca](cog.md); ocupa o lugar de 3 soldados.

## Forte contra <!-- #strong-against -->

- Nada: é um transporte.

## Fraco contra <!-- #weak-against -->

- **Saqueadores.** A cavalaria, os bárbaros e os lançadores de dardos matam o condutor depressa; uma flecha lhe causa 10.

## Dicas <!-- #tips -->

- As aldeias longe do solar precisam de carroças para levar as mercadorias até ele: vigie a estrada entre os dois.
- Se uma carroça inimiga perder o condutor, mande um arqueiro ou um cavaleiro tomá-la com carga e tudo.
- Não deixe carroças sozinhas perto da frente de batalha.
