---
title: Súcubo
order: 10
translation-of: 80f8b0ba334f
---

# Súcubo

<!-- gen:icon -->
![Súcubo](game:interface/icons/characters/pagan_succubus.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Succubus
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 100 comida, 50 ouro |
| Consumo de comida | 2 |
| Pontos de vida | 100 |
| Armadura | 5 (frente 5, lados 3,75, retaguarda 0,5) |
| Ataque corpo a corpo | 15 a cada 2 s |
| Velocidade | 3,6 |
| Campo de visão | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O súcubo é uma tentação pagã vinda do [círculo de pedras](../buildings/henge.md), por 100 de comida e 50 de ouro. Anda disfarçado de camponesa, rouba soldados inimigos, leva-os à fúria e transforma camponeses em hereges. Tem 100 pontos de vida e um golpe de 15, e não aparece no minimapa.

## Habilidades <!-- #abilities -->

- **Mana:** os feitiços dele usam uma barra de mana de 60, que recarrega cerca de 1 por segundo. Todos têm alcance de 50 m e fazem efeito 4 segundos depois de lançados.
- **[Encantar](../commands/charm.md)** (45 de mana): um soldado inimigo passa a ser seu para sempre. A maioria das tropas pode ser encantada, inclusive cavaleiros; unidades sagradas, clero, o Arcanjo, elementais, súcubos e a legião de mortos-vivos, não.
- **[Fúria do berserker](../commands/make-baresark.md)** (60 de mana): até quatro soldados perto dele, a começar pelos mais próximos do alvo, enlouquecem de fúria por 50 segundos. Eles escapam ao controle do dono e atacam todas as unidades ao redor, amigas ou inimigas, com um quarto a mais de pontos de vida, dano e velocidade de ataque, mas um quarto a menos de armadura. Depois voltam ao dono. Soldados de qualquer lado podem ser afetados; portanto, mantenha suas tropas longe. Camponeses não são afetados pela fúria.
- **[Possuir](../commands/possess.md)** (precisa da barra cheia): um camponês inimigo passa a ser seu, disfarçado de camponês. Ele pode [espalhar heresia](../commands/become-heretic.md): os camponeses inimigos num raio de 50 m param de trabalhar e se ajoelham ao redor dele até que um sacerdote o queime.
- **[Profanar](../commands/desecrate.md):** parado junto a uma [catedral](../buildings/cathedral-stone.md) inimiga, ele drena a mana que ela acumula para os Atos de Deus.
- **Disfarce:** é desmascarado quando um [sacerdote](priest.md), bispo, inquisidor, suma sacerdotisa, arquidruida ou espião do inimigo o vê; volta a se disfarçar quando nenhum deles consegue mais vê-lo.
- **Os feitiços falham** contra alvos num raio de 50 m de unidades sagradas ou construções religiosas do lado deles (sacerdotes, monges, guerreiros santos, arquidruidas, igrejas, catedrais, mosteiros e semelhantes). A mana é gasta mesmo assim.

## Forte contra <!-- #strong-against -->

- **Soldados inimigos caros**, que ele encanta um a um a 50 m de distância.
- **Tropas inimigas aglomeradas**, que a Fúria do berserker joga umas contra as outras.
- **A economia inimiga**, por meio de camponeses possuídos e heresia.

## Fraco contra <!-- #weak-against -->

- **O clero**, que o desmascara e faz os feitiços dele falharem; um exorcismo lhe causa 100, o bastante para matar um súcubo inteiro.
- **Qualquer soldado que o alcance:** ele tem 100 pontos de vida e armadura 5.

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Círculo de pedras](../buildings/henge.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Só para o lado pagão ou neutro: o botão some assim que você constrói: [Igreja](../buildings/church-stone.md) (o caminho imperial).
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: não libera nenhuma construção, unidade ou pesquisa.
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Profanar](../commands/desecrate.md)
- [Parar](../commands/halt.md)
- [Entrar no portal sombrio](../commands/enter-dark-portal.md)
- [Interrogar](../commands/interrogate.md)
- [Fúria do berserker](../commands/make-baresark.md)
- [Possuir](../commands/possess.md)
- [Atacar (Attack)](../commands/attack.md)
- [Transformar tropas em camponeses](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Encantar](../commands/charm.md)
- [Repor munição](../commands/resupply.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Fugir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- [Encante](../commands/charm.md) as melhores unidades do inimigo, longe dos sacerdotes e das igrejas dele.
- Lance a [Fúria do berserker](../commands/make-baresark.md) no meio de um exército inimigo, com seus homens fora do caminho.
- Possua camponeses na borda da cidade inimiga e ponha-os para pregar.
- Para deter um súcubo, mantenha um sacerdote com o exército: o súcubo não consegue se esconder dele, e os feitiços falham perto dele.
