---
title: Carroça explosiva
order: 10
translation-of: d9694f37b101
---

# Carroça explosiva

<!-- gen:icon -->
![Carroça explosiva](game:interface/icons/characters/Tech_Explosive_Cart.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Explosive Cart
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 200 comida, 50 ouro |
| Consumo de comida | 3 |
| Pontos de vida | 200 |
| Armadura | 5 (frente 5, lados 3,75, retaguarda 0,5) |
| Ataque corpo a corpo | 10 a cada 2 s |
| Velocidade | 5 |
| Campo de visão | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

A carroça explosiva é uma bomba sobre rodas: leve-a até o alvo e mande [detonar](../commands/trigger-explosives.md). Custa 200 de comida e 50 de ouro no [arsenal](../buildings/armoury-stone.md) e exige um [observatório](../buildings/observatory.md). Tem 200 pontos de vida e armadura contra flechas, mas nenhum ataque.

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Arsenal](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Observatório](../buildings/observatory.md)
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: não libera nenhuma construção, unidade ou pesquisa.
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Detonar](../commands/trigger-explosives.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Repor munição](../commands/resupply.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Fugir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **[Detonar](../commands/trigger-explosives.md):** acende um pavio de 30 segundos; a barra de mana faz a contagem regressiva. Enquanto o pavio queima, a carroça acelera de 5 para 8. Depois ela explode e desaparece.
- **A explosão** atinge todas as unidades e construções a menos de 30 m, inclusive as suas, através de qualquer armadura: até 480 pontos de vida e 300 de solidez bem ao lado dela, diminuindo até zero a 30 m. O círculo que aparece quando você a seleciona tem só 20 m.
- **As flechas incendiárias** dos arqueiros ou dos brulotes a fazem explodir na hora, duas vezes em três, com o pavio aceso ou não.
- **Em um navio:** se ela explodir a bordo de uma [coca](cog.md), a coca também é destruída.
- **Armadura contra flechas:** flechas e dardos causam só um quarto do dano.

## Forte contra <!-- #strong-against -->

- **Portões, muros e construções**: 300 de dano estrutural no centro.
- **Formações densas**: 480 no centro mata qualquer coisa, menos os maiores monstros.

## Fraco contra <!-- #weak-against -->

Os valores de dano abaixo são por golpe ou por disparo, antes dos bônus de pesquisa, experiência, altura e formação: o ataque menos a armadura do lado atingido (veja [Combate](../mechanics/combat.md)).

- **Ser pega no caminho.** Um cavaleiro causa 24 por golpe, e ela não pode revidar.
- **Flechas incendiárias**, que podem explodi-la no meio das suas próprias tropas.

## Dicas <!-- #tips -->

- Acenda o pavio cerca de 30 s antes de ela chegar ao alvo e mantenha suas tropas a mais de 30 m.
- Use-a contra portões e formações densas.
- Mantenha-a longe de arqueiros inimigos com flechas incendiárias.
