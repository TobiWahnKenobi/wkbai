---
title: Inquisidor
order: 10
translation-of: 3bec3818ffc0
---

# Inquisidor

<!-- gen:icon -->
![Inquisidor](game:interface/icons/characters/celestial_Inquisitor.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Inquisitor
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 200 comida, 50 ouro |
| Consumo de comida | 6 |
| Pontos de vida | 100 |
| Armadura | 5 (frente 5, lados 3,75, retaguarda 0,5) |
| Ataque corpo a corpo | 15 a cada 2 s |
| Ataque à distância | 30 a cada 5 s, alcance 70 m |
| Dano a construções | 25 por projétil |
| Velocidade | 4 |
| Campo de visão | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O inquisidor é o caçador de bruxas imperial da [catedral](../buildings/cathedral-stone.md). Ele queima hereges, exorciza e bane demônios e lança fogo sagrado contra inimigos a 70 m. Tem 100 pontos de vida, armadura de 5 na frente e armadura contra flechas.

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Catedral](../buildings/cathedral-stone.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Estátua do Arcanjo](../buildings/michael-statue.md)
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: não libera nenhuma construção, unidade ou pesquisa.
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Parar](../commands/halt.md)
- [Não disparar](../commands/hold-fire.md)
- [Queimar um herege](../commands/burn-heretic.md)
- [Exorcizar demônios](../commands/exorcism.md)
- [Banir o demônio](../commands/banish.md)
- [Interrogar](../commands/interrogate.md)
- [Chama sagrada](../commands/holy-fire.md)
- [Rezar](../commands/pray-at-church.md)
- [Rezar pela retidão](../commands/pray-for-righteousness.md)
- [Repor munição](../commands/resupply.md)
- [Transformar tropas em camponeses](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Fugir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

Os poderes dele usam uma barra de mana própria de 90, que se enche sozinha, cerca de 1 ponto por segundo. Os carroções de suprimentos não a enchem.

- **[Chama sagrada](../commands/holy-fire.md):** 15 de mana por disparo, o que dá 6 disparos com a barra cheia. Cerca de um disparo a cada 5 s, alcance de 70 m, precisa de uma linha de tiro livre. 30 de dano e 25 de dano estrutural; as unidades a menos de 8 m do impacto sofrem um décimo. **Contra demônios, causa o dobro de dano.**
- **[Exorcizar demônios](../commands/exorcism.md):** 15 de mana, 70 m, só contra um demônio. 200 de dano, divididos entre os demônios daquele jogador a menos de 10 m do alvo: um demônio sozinho sofre os 200 inteiros.
- **[Banir o demônio](../commands/banish.md):** 50 m, exige pelo menos 20 de mana. Custa 1 de mana para cada 17 pontos de vida que restam ao demônio; se você tiver o suficiente, ele é mandado de volta ao palácio do dono.
- **[Queimar um herege](../commands/burn-heretic.md):** vai até um camponês que prega heresia e o queima.
- **[Rezar](../commands/pray-at-church.md)** em uma igreja (devoção 4: os fiéis trazem mais de volta) e **[Rezar pela retidão](../commands/pray-for-righteousness.md)** em uma catedral, que enche a reserva para os atos de Deus do [bispo](bishop.md), cerca de 0,9 por segundo por inquisidor.

São demônios a horda balbuciante, o súcubo, a suma sacerdotisa, o arquidruida, o demônio-aranha, a serpe da morte, a fera fomoriana, os elementais, o beemote e Abadom.

## Forte contra <!-- #strong-against -->

Os valores de dano abaixo são por golpe ou por disparo, antes dos bônus de pesquisa, experiência, altura e formação: o ataque menos a armadura do lado atingido (veja [Combate](../mechanics/combat.md)).

- **Magos e monstros pagãos.** A chama sagrada causa 58 a um [arquidruida](arch-druid.md) ou a um demônio-aranha, 55 a um [súcubo](succubus.md) ou a uma [suma sacerdotisa](high-priestess.md) e 35 até a um beemote ou a Abadom. Um exorcismo causa até 200.
- **Arqueiros**: com a armadura contra flechas, uma flecha não lhe faz nada de frente. O jogo o considera forte contra arqueiros e máquinas de cerco.

## Fraco contra <!-- #weak-against -->

- **Soldados comuns.** Contra um cavaleiro, a chama sagrada causa só 18, e ele tem 100 pontos de vida: um cavaleiro lhe causa 24 por golpe, uma bala 15.
- **Ficar sem mana**: 6 disparos e depois cerca de 15 s para cada novo.

## Dicas <!-- #tips -->

- Mande os inquisidores atrás dos súcubos, druidas, sacerdotisas e monstros inimigos; é aí que eles compensam.
- Guarde um exorcismo para o maior demônio ou para um grupo compacto deles.
- Mantenha infantaria pesada na frente dele; ele não consegue segurar uma linha.
