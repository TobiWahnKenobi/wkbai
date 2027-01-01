---
title: Mercador
order: 10
translation-of: 5feb42ec389e
---

# Mercador

<!-- gen:icon -->
![Mercador](game:interface/icons/characters/unaligned_merchant.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Merchant
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 100 comida, 20 ouro |
| Consumo de comida | 2 |
| Pontos de vida | 80 |
| Armadura | 5 (frente 5, lados 3,75, retaguarda 0,5) |
| Ataque corpo a corpo | 8 a cada 1,5 s |
| Velocidade | 4 |
| Campo de visão | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O mercador transforma sua madeira em ouro. Treinado no [armazém](../buildings/warehouse-stone.md) por 100 de comida e 20 de ouro, ele trabalha numa [loja](../buildings/shop-stone.md), rende metade a mais que um camponês e depois leva o dinheiro para casa. Tem 80 pontos de vida e nenhum valor real em combate.

## Habilidades <!-- #abilities -->

- **[Comerciar na loja](../commands/shop.md):** numa loja sua que ninguém mais esteja usando, cada rodada de comércio (cerca de 2,75 segundos) gasta 1 de madeira das suas reservas e rende 0,42 de ouro (um camponês ganha 0,28). O mercador carrega até 20 de ouro, o que corresponde a cerca de 48 de madeira.
- **Bancos:** no caminho de casa, ele passa pelo seu [banco](../buildings/bank.md), se houver um a até 60 m (ou mais perto que a aldeia); isso aumenta a carga em metade, para 30 de ouro.
- Ele para quando a madeira acaba ou quando o comércio na loja é suspenso.

## Forte contra <!-- #strong-against -->

- Nada: só luta para se defender (golpes de 8).

## Fraco contra <!-- #weak-against -->

- **Tudo.** Saqueadores e cavalaria leve matam mercadores depressa, e o [Arcanjo](michael.md), [Abadom](abaddon.md) e o [beemote](behemoth.md) os põem em fuga.

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Armazém](../buildings/warehouse-stone.md)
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
- [Trocar mercadorias por ouro](../commands/convert-goods-to-gold.md)
- [Comerciar na loja](../commands/shop.md)
- [Entregar recursos (a uma construção)](../commands/deliver-resources-to-deliverable-building.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Repor munição](../commands/resupply.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Fugir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Os mercadores são uma fonte constante de ouro quando as minas se esgotam, desde que você tenha madeira sobrando.
- Construa um banco perto das lojas: ele acrescenta metade a cada carga.
- Mantenha o trajeto deles curto e longe das patrulhas inimigas.
