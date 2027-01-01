---
title: Demônio-aranha
order: 10
translation-of: 9d6e5bdffd05
---

# Demônio-aranha

<!-- gen:icon -->
![Demônio-aranha](game:interface/icons/characters/pagan_horde_spewer.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Horde Spewer
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 300 comida, 25 ouro |
| Consumo de comida | 3 |
| Pontos de vida | 500 |
| Armadura | 10 (frente 2, lados 0, retaguarda 0) |
| Ataque à distância | 30 a cada 4 s, alcance 30 m |
| Velocidade | 10 |
| Campo de visão | 6 (30 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O demônio-aranha é um monstro pagão rápido do [círculo de pedras](../buildings/henge.md): velocidade 10, 500 pontos de vida e um jato de ácido que queima tudo à sua frente. Quase não tem armadura (2 na frente, 0 no resto) nem ataque corpo a corpo.

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Círculo de pedras](../buildings/henge.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [O Homem de Vime](../buildings/wickerman.md)
- Só para o lado pagão ou neutro: o botão some assim que você constrói: [Igreja](../buildings/church-stone.md) (o caminho imperial).
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: não libera nenhuma construção, unidade ou pesquisa.
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Parar](../commands/halt.md)
- [Entrar no portal sombrio](../commands/enter-dark-portal.md)
- [Jato de ácido](../commands/spew-acid.md)
- [Não disparar](../commands/hold-fire.md)
- [Disparar à vontade](../commands/fire-at-will.md)
- [Repor munição](../commands/resupply.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Fugir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **[Jato de ácido](../commands/spew-acid.md):** cada unidade e cada construção inimiga em um cone de 45° de abertura e 35 m de comprimento à frente dele perde 30 pontos de vida e sofre 50 de dano estrutural. A armadura não conta. Ele lança o jato a uns 30 m do alvo.
- **Reserva de ácido:** uma barra de mana de 150, que começa cheia. Cada jato custa 25, o que dá 6 jatos com a barra cheia. Ela se enche sozinha, cerca de 1 ponto por segundo, e um [carroção de suprimentos](supply-wagon.md) acelera isso.
- **[Não disparar](../commands/hold-fire.md) / [Disparar à vontade](../commands/fire-at-will.md)** desligam e ligam o jato automático.
- **Demoníaco:** o fogo sagrado causa o dobro de dano, e [Exorcizar demônios](../commands/exorcism.md) funciona contra  ele. O Broto verde não consegue transformá-lo em árvore.

## Forte contra <!-- #strong-against -->

- **Tropas aglomeradas.** 30 para cada homem dentro do cone, através de qualquer armadura: dois jatos matam um bloco de arqueiros ou mosqueteiros (50 pontos de vida).

- **Infantaria pesada, máquinas de cerco e construções.** O dano fixo ignora a armadura deles, e 50 de dano estrutural por jato castiga casas e muros. O jogo o considera forte contra infantaria pesada, cavalaria e máquinas de cerco.
Os valores de dano abaixo são por golpe ou por disparo, antes dos bônus de pesquisa, experiência, altura e formação: o ataque menos a armadura do lado atingido (veja [Combate](../mechanics/combat.md)).

## Fraco contra <!-- #weak-against -->

- **Elementais**: o jogo os considera fortes contra ele, e eles nem sentem o resto do seu exército.
- **Tudo o que chega até ele.** Com armadura de 2, uma flecha lhe causa 13 e um cavaleiro, 27. Quando o ácido acaba, ele não pode revidar.
- **[Inquisidores](inquisitor.md)**: 58 por chama sagrada e até 200 por um exorcismo.

## Dicas <!-- #tips -->

- Use a velocidade: entre correndo, lance o jato em uma formação densa ou em um bloco de arqueiros e saia correndo.
- Fique de olho na barra de mana; com menos de 25, ele está indefeso.
- Contra ele, espalhe suas tropas e mande a cavalaria quando o ácido tiver acabado.
