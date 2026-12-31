---
title: Brulote
order: 10
translation-of: 7a6e6c8c6365
---

# Brulote

<!-- gen:icon -->
![Brulote](game:interface/icons/characters/Fire_Boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Fire Boat
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 100 comida, 200 madeira |
| Consumo de comida | 2 |
| Pontos de vida | 70 |
| Armadura | 10 (frente 1, lados 1, retaguarda 1) |
| Ataque corpo a corpo | 20 a cada 2 s |
| Ataque à distância | 30 a cada 2 s, alcance 35 m |
| Dano a construções | 5 por projétil |
| Velocidade | 10 |
| Campo de visão | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O brulote é um navio rápido (velocidade 10), mas frágil, com 70 pontos de vida e armadura de 1, que cobre navios e a margem com flechas em chamas: três a cada 2 segundos, com 30 de dano cada uma. Custa 100 de comida e 200 de madeira no [porto](../buildings/dock-wood.md).

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Porto](../buildings/dock-wood.md)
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
- [Parar](../commands/halt.md)
- [Não disparar](../commands/hold-fire.md)
- [Disparar à vontade](../commands/fire-at-will.md)
- [Salva de flechas incendiárias](../commands/arrow-boat-attack.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Reparar (no porto)](../commands/docking.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **[Salva de flechas incendiárias](../commands/arrow-boat-attack.md):** a cada 2 s, dispara 3 flechas em chamas contra inimigos a menos de 35 m: 30 de dano e 5 de dano estrutural cada uma. Não são flechas comuns, então a armadura contra flechas não protege delas. Não incendeiam construções, mas podem fazer explodir uma [carroça explosiva](explosive-cart.md).
- **[Reparar (no porto)](../commands/docking.md):** a menos de 25 m do seu porto, o navio recupera 10 pontos de vida por segundo, ao custo de 1 madeira por segundo.

## Forte contra <!-- #strong-against -->

Os valores de dano abaixo são por golpe ou por disparo, antes dos bônus de pesquisa, experiência, altura e formação: o ataque menos a armadura do lado atingido (veja [Combate](../mechanics/combat.md)).

- **Navios a curta distância.** 22 por flecha contra um [corsário](arrow-boat.md), 20 contra o lado de uma [coca](cog.md), 8 até contra uma [galeaça](bombard-boat.md), três flechas a cada 2 s.
- **Tropas na margem**, inclusive máquinas de cerco e clérigos com armadura contra flechas: 18 na frente de um cavaleiro, 25 na de uma manganela.

## Fraco contra <!-- #weak-against -->

- **Corsários.** Uma salva de três virotes (25 cada um) o afunda.
- **Tudo o que revida os disparos**: 70 pontos de vida só aguentam duas balas de galeaça ou cinco flechas.
- **Alcance**: com 35 m, ele precisa chegar perto.

## Dicas <!-- #tips -->

- Mande vários de uma vez: eles queimam depressa e morrem depressa.
- Use a velocidade deles para se aproximar de galeaças e cocas, e fique longe dos corsários.
