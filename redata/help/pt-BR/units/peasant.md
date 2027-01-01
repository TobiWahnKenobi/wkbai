---
title: Camponês
order: 10
translation-of: cd5a37419540
---

# Camponês

<!-- gen:icon -->
![Camponês](game:interface/icons/characters/unaligned_peasant.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Peasant
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 50 comida |
| Pontos de vida | 80 |
| Armadura | 5 (frente 1, lados 0, retaguarda 0) |
| Ataque corpo a corpo | 5 a cada 2 s |
| Velocidade | 4 |
| Campo de visão | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O camponês é o trabalhador da sua cidade. Os camponeses coletam comida, madeira, pedra e ouro, levam tudo a um depósito (10 de cada vez), erguem todas as construções e reparam o que está danificado. Por 50 de comida cada um, são baratos, e não consomem comida; mas, com 80 pontos de vida, armadura 1 na frente e nenhuma no resto e um golpe de 5, morrem depressa diante de qualquer soldado.

![Camponeses cortando lenha e trabalhando na fazenda](shot:gamedata-peasants-at-work)

## Habilidades <!-- #abilities -->

- **[Convocar camponeses para a milícia](../commands/convert-to-militia.md):** o camponês anda até o solar ou a aldeia mais próxima e se torna [miliciano](militia.md), sem custo.
- **[Apagar fogo](../commands/extinguish.md):** os camponeses apagam suas construções em chamas, no máximo dois em cada uma; o camponês escolhe o fogo mais próximo num raio de 70 m e depois passa a reparar a construção.
- **[Reparar (unidade)](../commands/repair-character.md):** conserta suas máquinas de cerco, carroças e barcos, 3 pontos de vida por vez, por 1 de madeira.
- **[Sacrifício ao Homem de Vime](../commands/wickerman-sacrifice.md):** para um ritual pagão que exige vítimas, o camponês dança até a morte; cada um acrescenta 10 ao ritual.
- **Pânico:** um camponês ferido que não esteja cumprindo uma ordem de ataque corre 15 m para longe do agressor.
- **Perigo da magia:** um [súcubo](succubus.md) inimigo pode possuir um camponês e transformá-lo em herege, cuja pregação faz os camponeses próximos pararem de trabalhar. Um [sacerdote](priest.md) acaba com isso com [Queimar um herege](../commands/burn-heretic.md).

## Forte contra <!-- #strong-against -->

- Nada. O camponês só luta para se defender.

## Fraco contra <!-- #weak-against -->

- **Tudo.** Cavalaria leve e saqueadores são os piores: um [bárbaro vandavar](vandavar.md) mata um camponês em quatro golpes, e, quando morre um trabalhador carregado, os bens dele vão para o saqueador.
- O [Arcanjo](michael.md), [Abadom](abaddon.md) e o [beemote](behemoth.md) põem os camponeses em fuga assim que são vistos.

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Aldeia](../buildings/village-wood.md), [Castelo imperial](../buildings/castle-celestial.md), [Castelo pagão](../buildings/castle-pagan.md), [Castelo renascentista](../buildings/castle-tech.md), [Palácio imperial](../buildings/palace-celestial.md), [Palácio pagão](../buildings/palace-pagan.md), [Palácio renascentista](../buildings/palace-tech.md), [Solar](../buildings/manor.md), [Torre de menagem imperial](../buildings/keep-celestial.md), [Torre de menagem pagã](../buildings/keep-pagan.md), [Torre de menagem renascentista](../buildings/keep-tech.md)
- **Vem de:** [Converter em camponês](../commands/convert-to-peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada além da construção que treina a unidade e do custo.
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- **Constrói:** [Solar](../buildings/manor.md), [Armazém](../buildings/warehouse-stone.md), [Aldeia](../buildings/village-wood.md), [Fazenda comum](../buildings/standard-farm.md), [Loja](../buildings/shop-stone.md), [Banco](../buildings/bank.md), [Quartel](../buildings/barracks-stone.md), [Boneco de treino](../buildings/training-dummy.md), [Estábulo](../buildings/stables.md), [Arsenal](../buildings/armoury-stone.md), [Porto](../buildings/dock-wood.md), [Entreposto comercial](../buildings/trading-post.md), [Taverna](../buildings/tavern-wood.md), [Salão dos guerreiros](../buildings/hall-of-warriors.md), [Ferraria](../buildings/blacksmith.md), [Mastro de maio](../buildings/maypole.md), [Casa das guildas](../buildings/guildhall-stone.md), [Igreja](../buildings/church-stone.md), [Bosque sagrado](../buildings/temple.md), [Moinho de vento](../buildings/windmill.md), [Serraria](../buildings/sawmill.md), [Mosteiro](../buildings/monastery.md), [Templo da Lua](../buildings/black-mass.md), [Observatório](../buildings/observatory.md), [Catedral](../buildings/cathedral-stone.md), [O Homem de Vime](../buildings/wickerman.md), [Arcanum](../buildings/arcanum.md), [Universidade](../buildings/university.md), [Scriptorium](../buildings/scriptorium.md), [Estátua do Arcanjo](../buildings/michael-statue.md), [Torre de vigia](../buildings/watch-tower.md), [Forte](../buildings/fort-wood.md), [Fortaleza santa](../buildings/fort-stone.md), [Portão da paliçada](../buildings/stockade-gatehouse-closed.md), [Portão do muro fortificado](../buildings/unaligned-gatehouse-closed.md), [Portão do muro ameado](../buildings/technological-gatehouse-closed.md), [Portão da muralha](../buildings/celestial-gatehouse-closed.md), [Paliçada](../buildings/stockade.md), [Muro fortificado](../buildings/unaligned-wall.md), [Muro ameado](../buildings/technological-wall.md), [Muralha](../buildings/celestial-wall.md)
- **Pode se transformar em, ou invocar:** [Miliciano](militia.md)
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Parar](../commands/halt.md)
- [Apagar fogo](../commands/extinguish.md)
- [Entrar no portal sombrio](../commands/enter-dark-portal.md)
- [Interrogar](../commands/interrogate.md)
- [Atacar (Attack)](../commands/attack.md)
- [Reparar (unidade)](../commands/repair-character.md)
- [Concluir a obra](../commands/finish-building.md)
- [Pegar a carroça](../commands/take-cart.md)
- [Convocar camponeses para a milícia](../commands/convert-to-militia.md)
- [Coletar materiais](../commands/chop-tree.md)
- [Extrair pedra](../commands/mine.md)
- [Extrair ouro](../commands/mine-gold.md)
- [Trabalhar na fazenda](../commands/farm.md)
- [Comerciar na loja](../commands/shop.md)
- [Pegar o saco de recursos (camponês)](../commands/peasant-pick-up-sack.md)
- [Entregar recursos (a uma construção)](../commands/deliver-resources-to-deliverable-building.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Sacrifício ao Homem de Vime](../commands/wickerman-sacrifice.md)
- [Construir](../commands/build.md)
- [Reparar](../commands/repair.md)
- [Concluir o muro](../commands/finish-wall.md)
- [Repor munição](../commands/resupply.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- No começo, mantenha o solar e as aldeias treinando camponeses: mais trabalhadores significam mais de tudo depois.
- Quando vierem saqueadores, [toque o sino do solar](../commands/ring-bell.md) para que os camponeses se abriguem, ou arme-os com [Convocar camponeses para a milícia](../commands/convert-to-militia.md); desarmados, eles perdem toda luta.
- O camponês ergue todas as construções da cidade; as máquinas de cerco e as armadilhas ficam com o [sapador](sapper.md).
- Contra pagãos, mantenha um sacerdote perto dos campos para desmascarar camponeses possuídos.
