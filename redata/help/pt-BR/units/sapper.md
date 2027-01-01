---
title: Sapador
order: 10
translation-of: 873e65f8e7b7
---

# Sapador

<!-- gen:icon -->
![Sapador](game:interface/icons/characters/unaligned_sapper.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Sapper
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 150 comida, 25 ouro |
| Consumo de comida | 1 |
| Pontos de vida | 100 |
| Armadura | 5 (frente 5, lados 3,75, retaguarda 0,5) |
| Ataque corpo a corpo | 15 a cada 2 s |
| Dano a construções | 20 por golpe |
| Velocidade | 4 |
| Campo de visão | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O sapador é o engenheiro do exército. Ele monta máquinas de cerco ([aríetes](battering-ram.md), [torres de cerco](siege-tower.md), [trabucos](trebuchet.md), [lança-foguetes](rocket-launcher.md)), [cercas de estacas](../buildings/palings.md) de madeira, [bonecos de treino](../buildings/training-dummy.md) e minas explosivas, e repara máquinas em campo. Custa 150 de comida e 25 de ouro no [arsenal](../buildings/armoury-stone.md) e tem 100 pontos de vida; os golpes dele causam 20 de dano à solidez das construções.

## Habilidades <!-- #abilities -->

- **Mina explosiva:** depois da pesquisa [Mina explosiva](../upgrades/explosive-mine.md) (100 de ouro no arsenal), cada sapador pode plantar uma [mina](../buildings/explosive-mine.md), de graça e em meio segundo. Plantar outra remove a antiga, e a mina some quando o sapador morre.
- **[Mina explosiva](../commands/detonate-mine.md) (detonar):** o sapador acende um pavio que corre até a mina. A explosão atinge todas as unidades e construções num raio de 30 m, de qualquer lado, com até 480 pontos de vida e 300 de solidez no centro, menos mais longe. Depois disso, o sapador pode plantar outra.
- **[Desarmar](../commands/defuse-mine.md):** 5 segundos ao lado de qualquer mina a removem.
- **[Reparar (unidade)](../commands/repair-character.md):** conserta máquinas de cerco, carroças e barcos, 3 pontos de vida por vez, por 1 de madeira.
- **[Reparar (sapador)](../commands/sapper-repair.md):** acelera a construção das suas cercas de estacas.
- **Cercas de estacas** (20 de madeira, 5 segundos para construir) são uma barreira que nenhuma unidade atravessa. Seus arqueiros não recuam diante dos inimigos quando há uma cerca de estacas na frente deles.

## Forte contra <!-- #strong-against -->

- **Muros e construções**, por meio das máquinas que monta e das minas.
- **Tropas aglomeradas** que passam por cima de uma mina.

## Fraco contra <!-- #weak-against -->

- **Qualquer soldado:** ele tem 100 pontos de vida e armadura 5.
- **Suas próprias tropas** perto da mina: a explosão não poupa ninguém.

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Arsenal](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada além da construção que treina a unidade e do custo.
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- **Constrói:** [Mina explosiva](../buildings/explosive-mine.md), [Boneco de treino](../buildings/training-dummy.md), [Cerca de estacas](../buildings/palings.md), [Aríete](battering-ram.md), [Torre de cerco](siege-tower.md), [Trabuco](trebuchet.md), [Lança-foguetes](rocket-launcher.md)
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Mina explosiva](../commands/detonate-mine.md)
- [Desarmar](../commands/defuse-mine.md)
- [Parar](../commands/halt.md)
- [Entrar no portal sombrio](../commands/enter-dark-portal.md)
- [Reparar (unidade)](../commands/repair-character.md)
- [Interrogar](../commands/interrogate.md)
- [Atacar (Attack)](../commands/attack.md)
- [Subir pela torre de cerco](../commands/scale-siege-tower.md)
- [Construir](../commands/build.md)
- [Pegar a carroça](../commands/take-cart.md)
- [Reparar (sapador)](../commands/sapper-repair.md)
- [Concluir a obra](../commands/finish-building.md)
- [Concluir o muro](../commands/finish-wall.md)
- [Reparar o muro](../commands/repair-wall.md)
- [Transformar tropas em camponeses](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Repor munição](../commands/resupply.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Fugir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Leve sapadores com o exército: as máquinas de cerco são montadas no local, perto dos muros que você quer derrubar.
- Plante uma mina num portão ou numa passagem estreita, afaste seus homens a mais de 30 m e detone quando o inimigo estiver em cima dela.
- Cerque os arqueiros com cercas de estacas para que a cavalaria não os alcance.
