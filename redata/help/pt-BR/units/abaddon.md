---
title: Abadom
order: 10
translation-of: f43e2c511d3a
---

# Abadom

<!-- gen:facts -->
```facts
blueprint: Abaddon
cost: none
```

<!-- facts:static -->
| | |
|---|---|
| Consumo de comida | 20 |
| Pontos de vida | 800 |
| Armadura | 50 (frente 25, lados 15, retaguarda 15) |
| Ataque corpo a corpo | 100 a cada 2 s |
| Dano a construções | 150 por golpe |
| Velocidade | 4 |
| Campo de visão | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

Abadom é o senhor dos demônios do caminho pagão puro, a resposta pagã ao [Arcanjo](michael.md). Ele sai do [Homem de Vime](../buildings/wickerman.md) depois da pesquisa [Invocar Abadom](../upgrades/sacrifice-for-abaddon.md): 800 pontos de vida, armadura de 25 na frente e 15 nos outros lados, golpes de 100 pontos e 150 de dano a construções por golpe. É lento (velocidade 4), não pode ser curado, possuído nem levado em navios, e você só pode ter um de cada vez.

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Vem de:** construir: [O Homem de Vime](../buildings/wickerman.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada mais: nenhuma construção a treina.
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: não libera nenhuma construção, unidade ou pesquisa.
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Abadom: atacar o jogador do alvo](../commands/abaddon-attack-player-of-target.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

- **Luta por conta própria.** Assim que aparece, forma seu próprio exército e ataca sem ordens os inimigos a menos de 100 m. Vai primeiro atrás das construções religiosas (catedral, igreja, santo capítulo, scriptorium, mosteiro) e depois de todo o resto. [Abadom: atacar o jogador do alvo](../commands/abaddon-attack-player-of-target.md) decide qual jogador inimigo ele persegue.
- **Golpes amplos.** Cada golpe atinge também até 4 outras unidades inimigas a menos de 5 m da vítima, com o dano inteiro.
- **Pisada.** Quando a barra de mana está cheia (80 pontos, cerca de 76 s para encher) e há inimigos à vista, ele bate o pé: cada unidade e cada construção inimiga a menos de 15 m sofre 16 pontos por metro que estiver dentro desse círculo, até 240 bem ao lado dele. A armadura não conta. Depois a barra se esvazia.
- **Queima os infiéis.** Na primeira vez que ele vê uma unidade inimiga, um raio a atinge e causa 85. Se isso a matar, a vítima pega fogo.
- **Terror.** Ao vê-lo, fogem os camponeses e também os milicianos, lanceiros, batedores, bárbaros, mercenários, mercadores, lançadores de dardos, escudeiros e ginetes de batalha que estiverem ociosos. Cada um deles só pode ser assustado por ele de novo depois de 60 s.

## Forte contra <!-- #strong-against -->

Os valores de dano abaixo são por golpe ou por disparo, antes dos bônus de pesquisa, experiência, altura e formação: o ataque menos a armadura do lado atingido (veja [Combate](../mechanics/combat.md)).

- **Tudo o que anda a pé ou a cavalo.** Com 100 por golpe, mata um arqueiro ou um camponês na hora e um cavaleiro em dois golpes (88 por golpe), e o golpe amplo ainda acerta quem está em volta.
- **Flechas e dardos.** Ele tem armadura contra projéteis pequenos: flechas e dardos causam só um quarto do dano, e contra a armadura de 15–25 isso não dá em nada.
- **Construções religiosas e cidades.** 150 de dano estrutural por golpe, mais a pisada.

## Fraco contra <!-- #weak-against -->

- **O poder sagrado.** [Exorcizar demônios](../commands/exorcism.md), a ordem do [inquisidor](inquisitor.md), causa até 200 de dano a um demônio, e a [Chama sagrada](../commands/holy-fire.md) dele causa o dobro de dano a demônios (60 antes da armadura, ou seja, 35 por disparo).
- **O [Arcanjo](michael.md)** (75 por golpe, 50 depois da armadura) e as máquinas pesadas. A bala de uma [bombarda](bombard.md) ainda causa 20; a de um mosqueteiro, só 1.
- **Lentidão e tamanho.** Com velocidade 4, não alcança a cavalaria nem persegue arqueiros, e os projéteis vão desgastando-o aos poucos.

## Dicas <!-- #tips -->

- Mande-o contra as igrejas e a catedral do inimigo, e faça seu exército avançar atrás da pisada dele.
- Mantenha-o longe dos inquisidores: mate-os antes com suas próprias tropas.
- Contra Abadom, não desperdice flechas. Use mosqueteiros, bombardas, inquisidores e infantaria pesada pelos lados, e mantenha os camponeses fora da vista dele.
