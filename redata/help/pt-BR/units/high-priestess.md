---
title: Suma sacerdotisa
order: 10
translation-of: efb143ebc49c
---

# Suma sacerdotisa

<!-- gen:icon -->
![Suma sacerdotisa](game:interface/icons/characters/pagan_high_priestess.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: High Priestess
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 100 comida, 50 ouro |
| Consumo de comida | 3 |
| Pontos de vida | 100 |
| Armadura | 5 (frente 5, lados 3,75, retaguarda 0,5) |
| Ataque corpo a corpo | 10 a cada 2 s |
| Velocidade | 3,6 |
| Campo de visão | 6 (30 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

A suma sacerdotisa é a clériga pagã do [bosque sagrado](../buildings/temple.md). Ela constrói o [círculo de pedras](../buildings/henge.md), transforma soldados inimigos em hordas balbuciantes, amaldiçoa o inimigo, abre portais sombrios e pode convocar um exército fantasma. Não é uma lutadora: 100 pontos de vida e um golpe de 10 pontos.

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Bosque sagrado](../buildings/temple.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Só para o lado pagão ou neutro: o botão some assim que você constrói: [Igreja](../buildings/church-stone.md) (o caminho imperial).
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- **Constrói:** [Círculo de pedras](../buildings/henge.md)
- **Pode se transformar em, ou invocar:** [Horda balbuciante](gibbering-horde.md)
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Construir](../commands/build.md)
- [Parar](../commands/halt.md)
- [Criar portal sombrio](../commands/dark-portal.md)
- [Interrogar](../commands/interrogate.md)
- [Queimar infiel](../commands/burn-unbeliever.md)
- [Reparar (suma sacerdotisa)](../commands/high-priestess-repair.md)
- [Entrar no portal sombrio](../commands/enter-dark-portal.md)
- [Metamorfosear em horda balbuciante](../commands/summon-gibbering-horde.md)
- [Amaldiçoar](../commands/curse.md)
- [Atacar (Attack)](../commands/attack.md)
- [Transformar tropas em camponeses](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Repor munição](../commands/resupply.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Fugir](../commands/run-away.md)
- [Mover](../commands/move.md)
- [Exército fantasma](../commands/ghost-army.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

Os feitiços dela usam uma barra de mana de 60, que começa vazia e se enche sozinha, cerca de 1 ponto por segundo; leva mais ou menos um minuto para ficar cheia. Os carroções de suprimentos não a enchem. Amaldiçoar alcança 50 m, Metamorfosear 60 m.

- **[Construir](../commands/build.md):** ela constrói o [círculo de pedras](../buildings/henge.md). [Reparar (suma sacerdotisa)](../commands/high-priestess-repair.md) ajuda a terminar um círculo de pedras em obras, com 7,5 pontos por segundo; não repara um círculo já concluído.
- **[Metamorfosear em horda balbuciante](../commands/summon-gibbering-horde.md):** a barra cheia (60), 60 m. A unidade inimiga escolhida morre na hora, e no lugar dela aparece um bando de [hordas balbuciantes](gibbering-horde.md) suas, uma para cada 10 pontos de vida que ela tinha. Exige 3 lugares livres na sua população. Funciona com camponeses, arqueiros, lanceiros, homens de armas, cavaleiros, batedores, milicianos, monges e a maioria dos outros soldados comuns.
- **[Amaldiçoar](../commands/curse.md):** 45 de mana. O alvo e os 7 companheiros mais próximos, a menos de 10 m, causam metade do dano durante 30 s e perdem o efeito de Abençoar.
- **[Criar portal sombrio](../commands/dark-portal.md):** 60 de mana. Uma passagem até um dos seus camponeses possuídos, aberta por cerca de 120 s ou até que tenham passado unidades com um total de 1200 pontos de vida. Exige um [arcanum](../buildings/arcanum.md).
- **[Exército fantasma](../commands/ghost-army.md)** e **[Queimar infiel](../commands/burn-unbeliever.md)** (queima um camponês que prega heresia).
- **Armadura contra flechas:** flechas e dardos causam só um quarto do dano.
- **Malogro:** falham os feitiços inimigos lançados contra unidades a menos de 50 m dela.

## Forte contra <!-- #strong-against -->

- **Unidades grandes e isoladas.** Metamorfosear mata na hora um cavaleiro ou um homem de armas e ainda lhe dá hordas em troca: quanto maior a vítima, mais hordas.
- **Arqueiros**: com a armadura contra flechas e a armadura frontal de 5, uma flecha não lhe faz nada de frente.

## Fraco contra <!-- #weak-against -->

- **Mosqueteiros e cavalaria.** Uma bala causa 15, um cavaleiro 24 por golpe: ela morre depressa.
- **Clérigos inimigos.** Um [sacerdote](priest.md), um [monge](monk.md), um [bispo](bishop.md), um [inquisidor](inquisitor.md), um [guerreiro santo](monastic-knight.md), um [arquidruida](arch-druid.md) ou outra suma sacerdotisa, uma Peça do rei, ou uma igreja, um mosteiro, uma catedral ou um templo a menos de 50 m do alvo faz falhar os feitiços dela, e a mana se perde. Os [inquisidores](inquisitor.md) a queimam com o dobro de dano e podem exorcizá-la.

## Dicas <!-- #tips -->

- Treine uma cedo no caminho pagão: você precisa dela para o círculo de pedras.
- Guarde uma barra cheia para a melhor unidade do inimigo, um cavaleiro ou um piqueiro pesado.
- Mantenha-a atrás da sua linha; ela é lenta (3,6) e fácil de alcançar.
