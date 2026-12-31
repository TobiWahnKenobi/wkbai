---
title: Arquidruida
order: 10
translation-of: 7f581ea970e1
---

# Arquidruida

<!-- gen:icon -->
![Arquidruida](game:interface/icons/characters/Pagan_Arch_Druid.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Arch Druid
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 250 comida, 150 ouro |
| Consumo de comida | 3 |
| Pontos de vida | 60 |
| Armadura | 5 (frente 2, lados 0, retaguarda 0) |
| Ataque corpo a corpo | 10 a cada 2 s |
| Velocidade | 5 |
| Campo de visão | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O arquidruida é o mago pagão mais poderoso, vem do [templo da Lua](../buildings/black-mass.md), e cada jogador só pode ter um. Ele desperta elementais em árvores, rochas e ouro, transforma inimigos em árvores, enreda-os, amaldiçoa-os e protege suas tropas contra flechas. É um mau lutador: 60 pontos de vida, armadura de 2 na frente e um golpe de 10 pontos.

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Templo da Lua](../buildings/black-mass.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Só para o lado pagão ou neutro: o botão some assim que você constrói: [Igreja](../buildings/church-stone.md) (o caminho imperial).
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- **Pode se transformar em, ou invocar:** [Elemental de madeira](wood-elemental.md), [Elemental de pedra](stone-elemental-large.md), [Elemental de ouro](gold-elemental-large.md)
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Despertar o elemental de madeira](../commands/awaken-wood-elemental.md)
- [Despertar o elemental de pedra](../commands/awaken-stone-elemental.md)
- [Despertar o elemental de ouro](../commands/awaken-gold-elemental.md)
- [Broto verde](../commands/greengrow.md)
- [Pele de casca](../commands/barkskin.md)
- [Enredar](../commands/entangle.md)
- [Capturar](../commands/capture.md)
- [Parar](../commands/halt.md)
- [Criar portal sombrio](../commands/dark-portal.md)
- [Interrogar](../commands/interrogate.md)
- [Queimar infiel](../commands/burn-unbeliever.md)
- [Reparar (suma sacerdotisa)](../commands/high-priestess-repair.md)
- [Entrar no portal sombrio](../commands/enter-dark-portal.md)
- [Amaldiçoar](../commands/curse.md)
- [Atacar (Attack)](../commands/attack.md)
- [Transformar tropas em camponeses](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Repor munição](../commands/resupply.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Fugir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

Os feitiços dele gastam uma barra de mana de 200, que começa vazia e se enche sozinha, cerca de 1 ponto por segundo; leva uns 190 s para ficar cheia. Os carroções de suprimentos não a enchem. Os feitiços alcançam 70 m. Cada elemental vivo que ele despertou deixa a barra mais lenta: um elemental de madeira, em um quarto; um de pedra, em um terço; um de ouro, pela metade. Com 4 elementais de madeira ou 2 de ouro, ela para.

- **[Despertar o elemental de madeira](../commands/awaken-wood-elemental.md):** 75 de mana, em qualquer árvore. A árvore encolhe durante 15 s e vira um [elemental de madeira](wood-elemental.md): 200 pontos de vida, golpes de 40 pontos, armadura de 15 em todos os lados, velocidade 5. Não exige nenhuma construção.
- **[Despertar o elemental de pedra](../commands/awaken-stone-elemental.md) / [Despertar o elemental de ouro](../commands/awaken-gold-elemental.md):** em um afloramento de pedra ou em uma jazida de ouro, que se esgota. O custo é a pedra ou o ouro que ainda resta ali, então uma jazida cheia, de 200, exige a barra cheia. Quanto maior a jazida, maior o elemental: de uma cheia sai um com 500 pontos de vida e golpes de 100 pontos. Exige um [arcanum](../buildings/arcanum.md).
- **[Broto verde](../commands/greengrow.md):** 100 de mana, 35 m. Transforma em árvores uma unidade inimiga e até 3 companheiras dela a menos de 7 m. Exige o [Homem de Vime](../buildings/wickerman.md). O demônio-aranha, a serpe da morte, o beemote, Abadom e o próprio druida são imunes.
- **[Enredar](../commands/entangle.md):** 70 m. As unidades inimigas a menos de 20 m do alvo ficam presas no lugar e perdem 4 pontos de vida a cada 3 s. Quem entra na área também fica preso. Dura 30 s; as unidades que conseguem sair voltam a se mover.
- **[Pele de casca](../commands/barkskin.md):** em uma unidade sua a até 70 m e nas unidades próximas dela, a menos de 20 m. Durante 20 s, flechas e dardos causam a elas só um quarto do dano. Custa 5 de mana por unidade, mas a barra precisa ter 150 para lançar o feitiço. Cada unidade só pode recebê-lo uma vez por partida.
- **[Amaldiçoar](../commands/curse.md):** 45 de mana. O alvo e os 7 companheiros mais próximos, a menos de 10 m, causam metade do dano, no corpo a corpo e com projéteis, durante 30 s. Também anula Abençoar.
- **[Criar portal sombrio](../commands/dark-portal.md):** 60 de mana. Abre uma passagem 10 m à frente dele até um camponês possuído seu (quem os possui é o [súcubo](succubus.md)), que vira a saída. Ela fica aberta cerca de 120 s, ou até que tenham passado unidades com um total de 1200 pontos de vida. Exige um [arcanum](../buildings/arcanum.md).
- **[Queimar infiel](../commands/burn-unbeliever.md):** vai até um camponês que está pregando heresia e o queima.
- **Malogro:** falham as maldições, os enredamentos, as possessões e as invocações do inimigo lançados contra unidades a menos de 50 m dele.

Quando o druida morre, os elementais dele voltam a ser o que eram: os de madeira viram árvores; os de pedra e de ouro, pequenos montes de pedra ou de ouro.

## Forte contra <!-- #strong-against -->

- **Exércitos aglomerados.** Enredar e Broto verde funcionam em grupos, e Amaldiçoar corta pela metade o dano de um bloco inteiro.
- **Máquinas de cerco e tropas lentas**, que não conseguem sair de um enredamento; o jogo o considera forte contra máquinas de cerco.
- **Arqueiros**, graças à Pele de casca nas suas tropas e à armadura contra flechas dele próprio: uma flecha lhe causa só uns 2 de dano.

## Fraco contra <!-- #weak-against -->

- **Tudo o que chega até ele.** 60 pontos de vida e armadura de 2: um cavaleiro lhe causa 27 por golpe, e a bala de um mosqueteiro, 18.
- **Mosqueteiros e cavalaria**: as balas ignoram a armadura contra flechas, e os cavaleiros chegam antes dos feitiços.
- **Clérigos inimigos.** Um [sacerdote](priest.md), um [bispo](bishop.md), uma Peça do rei, uma igreja ou um templo a menos de 50 m do alvo faz falhar Amaldiçoar e Enredar, e a mana se perde. Um [inquisidor](inquisitor.md) lhe causa o dobro de dano com o fogo sagrado e pode exorcizá-lo.

## Dicas <!-- #tips -->

- Você só pode ter um: mantenha-o atrás da sua linha e fora do alcance dos mosqueteiros.
- Desperte cedo um elemental de madeira; é o mais barato e não exige pesquisa.
- Enrede o inimigo e, enquanto ele estiver parado, acerte-o com projéteis ou ataque-o em carga.
- O Broto verde e os feitiços de pedra, ouro e portal exigem construções opostas (o [Homem de Vime](../buildings/wickerman.md) exclui o [arcanum](../buildings/arcanum.md), e vice-versa): escolha seu caminho.
