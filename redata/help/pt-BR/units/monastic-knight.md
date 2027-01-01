---
title: Guerreiro santo
order: 10
translation-of: 37a2c303dee1
---

# Guerreiro santo

<!-- gen:icon -->
![Guerreiro santo](game:interface/icons/characters/celestial_knight_upgrade.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Monastic Knight
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 100 comida, 20 ouro |
| Consumo de comida | 2 |
| Pontos de vida | 180 |
| Armadura | 12 (frente 16, lados 9, retaguarda 6) |
| Ataque corpo a corpo | 37 a cada 2,5 s |
| Velocidade | 8,5 |
| Campo de visão | 4 (20 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O guerreiro santo é um cavaleiro sagrado do [santo capítulo](../buildings/holy-chapter.md): 180 pontos de vida, um golpe de 37 a cada 2,5 segundos, velocidade 8,5 e boa armadura por todos os lados (16 na frente, 9 nos lados, 6 atrás), por 100 de comida e 20 de ouro. É cavalaria pesada que também cura e combate demônios.

## Habilidades <!-- #abilities -->

- **[Curar](../commands/monastic-knight-heal.md):** gasta 10 de mana por segundo e cura um aliado a até 5 m em 15 pontos de vida por segundo (25 com a [cirurgia](../upgrades/surgery.md)). A barra de mana cheia (30) dá para três doses, 45 pontos de vida. Quando o paciente está inteiro, ele passa ao aliado ferido mais próximo num raio de 30 m. Máquinas de cerco e outras unidades que se reparam não podem ser curadas assim.
- **Cura a si mesmo** quando está ocioso, ferido e sem inimigos num raio de 30 m, enquanto tiver mana.
- **[Exorcizar demônios](../commands/exorcism.md):** 20 de dano a uma unidade demoníaca a até 70 m, dividido com os companheiros demoníacos do alvo num raio de 10 m. Gasta 15 de mana.
- **Proteção sagrada:** os feitiços inimigos (Encantar, Possuir, Fúria do berserker) falham contra as suas unidades num raio de 50 m de um guerreiro santo. Ele próprio não pode ser encantado.
- A barra de mana recarrega cerca de 1 por segundo.

## Forte contra <!-- #strong-against -->

- **Arqueiros e mosqueteiros:** 35 por golpe contra um [arqueiro](archer.md).
- **Máquinas de cerco:** 32 por golpe contra uma [manganela](mangonel.md).
- **Projéteis:** as flechas pouco fazem contra a armadura 16 (um [arqueiro](archer.md) causa 1; uma [caçadora da aurora](pagan-archer.md), 4).
- **Conjuradores pagãos e demônios** como o [súcubo](succubus.md), em quem ele bate com força e cujos feitiços ele bloqueia.

## Fraco contra <!-- #weak-against -->

- **Piques em formação, de frente:** um [guerreiro do sol](pagan-pikeman.md) causa 24 por golpe, e uma linha formada o faz recuar depois de um golpe, a menos que ele esteja em cunha.
- **Monstros e gigantes:** um [elemental de pedra](stone-elemental-large.md) ou o [elefante de guerra imperial](war-elephant.md) são superiores a ele.

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Santo capítulo](../buildings/holy-chapter.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Santo capítulo](../buildings/holy-chapter.md)
- Só para o lado imperial ou neutro: o botão some assim que você constrói: [Mastro de maio](../buildings/maypole.md) (o caminho pagão).
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: não libera nenhuma construção, unidade ou pesquisa.
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Pegar a carroça](../commands/take-cart.md)
- [Entrar na formação](../commands/join-formation.md)
- [Parar](../commands/halt.md)
- [Atacar à vontade](../commands/aggression.md)
- [Manter posição](../commands/passivity.md)
- [Interrogar](../commands/interrogate.md)
- [Atacar (Attack)](../commands/attack.md)
- [Transformar tropas em camponeses](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Distribuir rações (Barão Artos, formação)](../commands/artos-formation-supply.md)
- [Curar](../commands/monastic-knight-heal.md)
- [Exorcizar demônios](../commands/exorcism.md)
- [Formar](../commands/formation.md)
- [Treinar](../commands/train.md)
- [Repor munição](../commands/resupply.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Fugir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Use [Curar](../commands/monastic-knight-heal.md) entre os combates para recompor o exército; deixe-o ocioso, longe do inimigo, e ele cura a si mesmo.
- Leve-o com o exército contra os pagãos: a presença dele faz falhar os feitiços dos súcubos inimigos.
- Ataque arqueiros e máquinas em [cunha](../commands/formation.md): o primeiro golpe vale por três.
