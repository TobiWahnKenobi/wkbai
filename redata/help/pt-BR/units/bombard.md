---
title: Bombarda
order: 10
translation-of: 0060df1fe37a
---

# Bombarda

<!-- gen:icon -->
![Bombarda](game:interface/icons/characters/tech_bombard.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bombard
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 100 comida, 100 madeira, 50 ouro |
| Consumo de comida | 2 |
| Pontos de vida | 100 |
| Armadura | 5 (frente 5, lados 3,5, retaguarda 0,5) |
| Ataque à distância | 45 a cada 10 s, alcance 150 m |
| Dano a construções | 50 por projétil |
| Velocidade | 3,7 |
| Campo de visão | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

A bombarda é um canhão primitivo: 45 de dano (50 a construções) a cada 10 segundos, mais ou menos, de 20 m até cerca de 150 m. Exige a [melhoria da bombarda](../upgrades/gunpowder.md) e deixa de ser oferecida quando você segue um caminho puro. Tem só 100 pontos de vida, armadura de 5 na frente e quase nada atrás, e começa com a ordem Não disparar.

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Arsenal](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Bombarda (pesquisa)](../upgrades/gunpowder.md)
- Não nos caminhos puros: o botão some assim que você constrói: [Estátua do Arcanjo](../buildings/michael-statue.md) ou [O Homem de Vime](../buildings/wickerman.md).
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
- [Interrogar](../commands/interrogate.md)
- [Disparar à vontade](../commands/fire-at-will.md)
- [Disparar (bombarda)](../commands/fire-bombard.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Repor munição](../commands/resupply.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Fugir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **[Disparar (bombarda)](../commands/fire-bombard.md):** 45 de dano e 50 de dano estrutural, um disparo a cada 8–12 s. Escolhe alvos sozinha a até cerca de 140 m e dispara a até 150 m. Não consegue atingir nada a menos de 20 m. Todas as unidades a menos de 8 m do impacto, inclusive as suas, sofrem um décimo do dano.
- **Munição:** 3 disparos. A munição volta sozinha, cerca de 1 ponto por segundo, e mais depressa a menos de 25 m de um [carroção de suprimentos](supply-wagon.md) (50 m com a [Logística](../upgrades/logistics.md)). Sozinho, um disparo leva cerca de 43 s para voltar.
- **[Não disparar](../commands/hold-fire.md):** começa com o fogo suspenso; dê a ela a ordem [Disparar à vontade](../commands/fire-at-will.md) ou um alvo.
- **Armadura contra flechas:** flechas e dardos causam só um quarto do dano. Não sobe encostas com mais de 30° de inclinação.

## Forte contra <!-- #strong-against -->

Os valores de dano abaixo são por golpe ou por disparo, antes dos bônus de pesquisa, experiência, altura e formação: o ataque menos a armadura do lado atingido (veja [Combate](../mechanics/combat.md)).

- **Torres, fortes e construções**: 50 de dano estrutural por disparo, fora do alcance deles.
- **Alvos pesados.** Uma bala causa 33 a um cavaleiro, 30 a um [piqueiro imperial](man-at-arms.md) e ainda 20 a um [beemote](behemoth.md) ou a [Abadom](abaddon.md), contra os quais as flechas não fazem nada.
- **Arqueiros**: as flechas não lhe fazem nada de frente.

## Fraco contra <!-- #weak-against -->

- **Cavalaria e tudo o que chega perto.** A menos de 20 m ela não consegue disparar; um cavaleiro causa 24 por golpe, e ela tem 100 pontos de vida. Toda cavalaria e toda infantaria são consideradas fortes contra ela.
- **Mosqueteiros**: 15 por bala.

## Dicas <!-- #tips -->

- Bombardeie torres e fortes de uma distância segura.
- Leve um [carroção de suprimentos](supply-wagon.md): três disparos acabam depressa, e sem ele a recarga é lenta.
- Proteja-a da cavalaria com piques ou lanças.
