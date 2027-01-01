---
title: Carroção de suprimentos
order: 10
translation-of: 69f1cf69dbd0
---

# Carroção de suprimentos

<!-- gen:icon -->
![Carroção de suprimentos](game:interface/icons/characters/unaligned_supply_wagon.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Supply Wagon
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 100 comida, 150 madeira |
| Consumo de comida | 1 |
| Pontos de vida | 100 |
| Armadura | 5 (frente 5, lados 3,75, retaguarda 0,5) |
| Ataque corpo a corpo | 5 a cada 2 s |
| Velocidade | 3,3 |
| Campo de visão | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O carroção de suprimentos é um hospital de campanha e um carro de munição. Ele cura as tropas feridas ao redor com a sua comida, recarrega as barras de mana delas e pode recolher sacos de bens. Custa 100 de comida e 150 de madeira, tem 100 pontos de vida e é lento (velocidade 3,3); como os outros carros, não entra em florestas nem em terreno rochoso. As flechas pouco o ferem: ele só leva um quarto do dano de uma flecha.

## Habilidades <!-- #abilities -->

- **[Distribuir rações (carroção de suprimentos)](../commands/supply.md):** o carroção vai até um aliado ferido e então, a cada segundo, cura 5 pontos de vida (cerca de 8 com a [cirurgia](../upgrades/surgery.md)) de cada aliado ferido num raio de 30 m. Cada cura custa 1 de comida. Ele para quando não há mais feridos por perto ou a comida acaba. Máquinas de cerco, elementais e outras unidades que não podem ser curadas são ignoradas.
- **[Distribuir rações (formação)](../commands/formation-supply.md):** o mesmo para cada membro ferido de uma das suas formações.
- **Reabastecimento:** suas unidades num raio de 25 m (50 m com a [logística](../upgrades/logistics.md)) recebem 10 de mana extra a cada 5 segundos, o que repõe muito mais depressa a munição de arqueiros, mosqueteiros e máquinas de cerco. Uma unidade com a ordem [Repor munição](../commands/resupply.md) anda até 10 m do carroção e é curada ali.
- **[Pegar o saco de recursos (carroção de suprimentos)](../commands/supply-wagon-pick-up-sack.md):** ele carrega os bens dos sacos (até 800) e os leva a um depósito.
- **Quando protege uma unidade**, cura os aliados feridos num raio de 15 m dela.

## Forte contra <!-- #strong-against -->

- Nada em combate (um golpe de 5).

## Fraco contra <!-- #weak-against -->

- **Qualquer soldado**, sobretudo a cavalaria. É presa fácil: está entre os melhores alvos da cavalaria pesada.
- **As máquinas de cerco** também o têm como melhor alvo.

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
- [Distribuir rações (formação)](../commands/formation-supply.md)
- [Distribuir rações (carroção de suprimentos)](../commands/supply.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Pegar o saco de recursos (carroção de suprimentos)](../commands/supply-wagon-pick-up-sack.md)
- [Repor munição](../commands/resupply.md)
- [Entregar recursos (a uma construção)](../commands/deliver-resources-to-deliverable-building.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Fugir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Numa campanha longa, deixe um carroção de suprimentos logo atrás da formação, para que os soldados não precisem voltar para casa para se curar nem fiquem sem flechas.
- Fique de olho na comida: cada ponto de vida curado custa um pouco dela.
- Proteja-o com alguns lanceiros; perdê-lo longe de casa deixa o exército sem cura.
