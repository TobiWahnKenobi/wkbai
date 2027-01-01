---
title: Corsário
order: 10
translation-of: 84496ca1d322
---

# Corsário

<!-- gen:icon -->
![Corsário](game:interface/icons/characters/unaligned_archer_boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Arrow Boat
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 100 comida, 400 madeira |
| Consumo de comida | 3 |
| Pontos de vida | 300 |
| Armadura | 10 (frente 8, lados 8, retaguarda 8) |
| Ataque corpo a corpo | 20 a cada 2 s |
| Ataque à distância | 26 a cada 4 s, alcance 70 m |
| Velocidade | 8 |
| Campo de visão | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O corsário é um navio de guerra cheio de arqueiros: 300 pontos de vida, armadura de 8 em todos os lados e salvas de três virotes de 26 cada um. Custa 100 de comida e 400 de madeira no [porto](../buildings/dock-wood.md). Nunca fica sem virotes.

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

- **[Salva de flechas incendiárias](../commands/arrow-boat-attack.md):** por conta própria, dispara 3 virotes a cada 4 s contra até 3 das unidades inimigas mais próximas, a até 70 m. Quando recebe um alvo, acerta os 3 virotes nele a cada 5 s.
- Os virotes contam como flechas: quem tem armadura contra flechas sofre só um quarto do dano.
- **[Reparar (no porto)](../commands/docking.md):** a menos de 25 m do seu porto, o navio recupera 10 pontos de vida por segundo, ao custo de 1 madeira por segundo.

## Forte contra <!-- #strong-against -->

Os valores de dano abaixo são por golpe ou por disparo, antes dos bônus de pesquisa, experiência, altura e formação: o ataque menos a armadura do lado atingido (veja [Combate](../mechanics/combat.md)).

- **Brulotes.** Três virotes causam 25 cada um, e um brulote tem 70 pontos de vida: uma salva o afunda.
- **Tropas na margem.** 24 por virote contra um arqueiro, 14 contra um cavaleiro, três virotes de cada vez.
- **Cocas pelo lado** (16 por virote) e tudo o que não tem armadura.

## Fraco contra <!-- #weak-against -->

- **[Galeaças](bombard-boat.md)**: a armadura de 22 só deixa passar 4 de cada virote, enquanto cada bala da galeaça causa 42.
- **Máquinas de cerco e clérigos na margem**, com sua armadura contra flechas.
- **Brulotes em grande número**, se ele não conseguir afundá-los antes: cada um causa 22 por flecha, três flechas a cada 2 s.

## Dicas <!-- #tips -->

- Elimine os navios inimigos e as tropas na margem antes do desembarque das suas cocas.
- Use-o para caçar brulotes; deixe as galeaças para as suas próprias galeaças.
- Entre os combates, mande-o de volta ao porto para reparos.
