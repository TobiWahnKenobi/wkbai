---
title: Trabuco
order: 10
translation-of: a4452e819bf2
---

# Trabuco

<!-- gen:icon -->
![Trabuco](game:interface/icons/characters/unaligned_trebuchet.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Trebuchet
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 200 comida, 500 madeira |
| Tempo de construção | 40 s |
| Consumo de comida | 2 |
| Pontos de vida | 300 |
| Armadura | 5 (frente 5, lados 5, retaguarda 5) |
| Ataque corpo a corpo | 5 a cada 2 s |
| Ataque à distância | 75 a cada 12 s, alcance 160 m |
| Dano a construções | 65 por projétil |
| Velocidade | 2 |
| Campo de visão | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O trabuco é uma enorme catapulta de cerco: pedras de 75 (65 contra construções) a cada 12 segundos, mais ou menos, de 20 m a 160 m de distância. Um [sapador](sapper.md) o constrói por 200 de comida e 500 de madeira, depois da pesquisa [Trabuco](../upgrades/trebuchet.md) no [observatório](../buildings/observatory.md); a construção leva 40 segundos. O trabuco construído assim tem 400 pontos de vida (os 300 da tabela são de outra versão que existe nos dados do jogo), armadura 5 por todos os lados e **não pode andar**.

![Um trabuco atirando numa torre inimiga](shot:gamedata-trebuchet)

## Habilidades <!-- #abilities -->

- **[Disparar (trabuco)](../commands/fire-trebuchet.md):** ele não anda até um alvo fora de alcance e não atira em nada a menos de 20 m. Cada pedra também fere todas as unidades num raio de 8 m do ponto de impacto, inclusive as suas e as dos seus aliados, com um décimo do dano, menos a armadura de cada uma.
- **Munição:** a barra de mana cheia dá para quatro pedras e recarrega cerca de 1 por segundo, bem mais rápido perto de um [carroção de suprimentos](supply-wagon.md); por isso, depois das quatro primeiras, ele lança mais ou menos uma pedra a cada 33 segundos.
- **[Fogo grego](../upgrades/greek-fire.md) e [projéteis explosivos](../upgrades/grapeshot.md):** depois destas pesquisas, ele lança potes de fogo ou metralha em vez de pedras, um disparo por barra cheia. O fogo grego incendeia as construções num raio de 10 m.
- As flechas só lhe causam um quarto do dano.
- Excluir um trabuco devolve metade da madeira e da comida, menos se ele estiver danificado.

## Forte contra <!-- #strong-against -->

- **Torres, fortes e muros:** com 160 m, ele tem mais alcance que eles.
- **Outras máquinas de cerco**, o alvo preferido das armas de cerco no jogo.
- **Tropas aglomeradas:** 67 por pedra contra a frente de um [lanceiro](spearman.md), 60 contra a de um [piqueiro imperial](man-at-arms.md).

## Fraco contra <!-- #weak-against -->

- **Cavalaria:** um [cavaleiro](knight.md) causa 24 por golpe, e o trabuco não pode fugir nem revidar de perto.
- **Mosqueteiros:** as balas causam 15 por tiro.
- **Lança-foguetes** (200 m) e trabucos inimigos têm alcance maior ou igual.

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Construído por:** [Sapador](sapper.md) (a máquina é montada no local como uma construção e depois sai rodando)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Trabuco](../upgrades/trebuchet.md)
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
- [Não disparar](../commands/hold-fire.md)
- [Disparar à vontade](../commands/fire-at-will.md)
- [Disparar (trabuco)](../commands/fire-trebuchet.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- O alcance dele permite destruir torres e fortes sem entrar no alcance deles.
- Depois de construído, não anda: mande o sapador construí-lo onde você pretende usá-lo, a até 160 m do alvo.
- Deixe lanceiros com ele; contra cavaleiros, ele é indefeso.
