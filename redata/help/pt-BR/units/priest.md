---
title: Sacerdote
order: 10
translation-of: 079456174683
---

# Sacerdote

<!-- gen:icon -->
![Sacerdote](game:interface/icons/characters/celestial_priest.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Priest
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 150 comida, 150 madeira |
| Consumo de comida | 4 |
| Pontos de vida | 80 |
| Armadura | 5 (frente 5, lados 3,75, retaguarda 0,5) |
| Ataque corpo a corpo | 15 a cada 2 s |
| Velocidade | 4 |
| Campo de visão | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O sacerdote é o clérigo do Império e vem da [igreja](../buildings/church-stone.md), por 150 de comida e 150 de madeira. Ele dobra o dano das suas tropas, queima demônios, desmascara espiões e súcubos e faz seus camponeses renderem mais. Tem só 80 pontos de vida e um golpe de 15, mas as flechas mal o ferem: ele leva um quarto do dano de uma flecha.

## Habilidades <!-- #abilities -->

- **Mana:** os feitiços dele usam uma barra de mana de 60, que recarrega cerca de 1 por segundo.
- **[Abençoar](../commands/bless.md)** (60 de mana, alcance 50 m): o alvo e até 7 dos aliados mais próximos dele num raio de 20 m causam **o dobro do dano**, corpo a corpo e com projéteis, por 30 segundos. A bênção também desfaz uma maldição. Um sacerdote com a ordem de [proteger](../commands/guard.md) uma unidade a abençoa sozinho quando tem mana.
- **[Exorcizar demônios](../commands/exorcism.md)** (15 de mana, alcance 70 m): 100 de dano a uma unidade demoníaca, dividido com as unidades demoníacas do mesmo jogador num raio de 10 m dela. São unidades demoníacas o [súcubo](succubus.md), a [suma sacerdotisa](high-priestess.md), o [arquidruida](arch-druid.md), os elementais, a [fera fomoriana](rock-thrower.md), a [serpe da morte](infernal-engine.md), o [demônio-aranha](horde-spewer.md), a [horda balbuciante](gibbering-horde.md), o [beemote](behemoth.md) e [Abadom](abaddon.md).
- **[Queimar um herege](../commands/burn-heretic.md):** queima um herege que está pregando (um camponês possuído por um súcubo) e liberta os camponeses que o escutavam. Não gasta mana.
- **Desmascarar:** espiões inimigos, súcubos e camponeses possuídos que entram no campo de visão dele (25 m) perdem o disfarce.
- **Proteção sagrada:** os feitiços inimigos (Encantar, Possuir, Fúria do berserker) falham contra as suas unidades num raio de 50 m dele.
- **[Rezar](../commands/pray-at-church.md):** clique numa igreja que ninguém mais esteja usando. Enquanto ele reza ali, seus camponeses param para rezar nessa igreja depois de cada sétima entrega e voltam podendo carregar 1 unidade a mais de bens.
- **[Rezar pela retidão](../commands/pray-for-righteousness.md):** na sua catedral ou numa construção que esteja fazendo o ritual Invocar o Arcanjo, ele acelera o processo (0,3 a cada 1,1 segundo).

## Forte contra <!-- #strong-against -->

- **Demônios e conjuradores pagãos:** um exorcismo tira 100 pontos de vida de um [súcubo](succubus.md) sozinho (que tem 100).
- **Espiões e camponeses possuídos**, que ele desmascara.
- **Arqueiros:** as flechas deles mal o arranham.

## Fraco contra <!-- #weak-against -->

- **Qualquer soldado que o alcance**, sobretudo cavalaria e mosqueteiros (as balas causam o dano inteiro, menos a armadura 5 dele).
- Um demônio no meio de um grupo divide o exorcismo com os outros, e cada um leva menos.

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Igreja](../buildings/church-stone.md)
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
- [Exorcizar demônios](../commands/exorcism.md)
- [Interrogar](../commands/interrogate.md)
- [Queimar um herege](../commands/burn-heretic.md)
- [Abençoar](../commands/bless.md)
- [Atacar (Attack)](../commands/attack.md)
- [Rezar](../commands/pray-at-church.md)
- [Transformar tropas em camponeses](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Rezar pela retidão](../commands/pray-for-righteousness.md)
- [Repor munição](../commands/resupply.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Fugir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- [Abençoe](../commands/bless.md) a linha de frente pouco antes de ela encontrar o inimigo; 30 segundos de dano dobrado vencem a maioria dos combates.
- Mantenha um sacerdote com todo exército que enfrenta pagãos: ele desmascara os súcubos e faz os feitiços deles falharem.
- Exorcize demônios isolados; contra um grupo, o dano se dilui.
- Em casa, ponha o sacerdote ocioso para [rezar](../commands/pray-at-church.md).
