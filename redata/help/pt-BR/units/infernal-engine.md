---
title: Serpe da Morte
order: 10
translation-of: 5f4770f7e4b0
---

# Serpe da Morte

<!-- gen:icon -->
![Serpe da Morte](game:interface/icons/characters/pagan_infernal_engine.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Infernal Engine
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 400 comida, 50 ouro |
| Consumo de comida | 2 |
| Pontos de vida | 500 |
| Armadura | 5 (frente 5, lados 3,75, retaguarda 0,5) |
| Ataque corpo a corpo | 20 a cada 2 s |
| Ataque à distância | 70 a cada 5 s, alcance 60 m |
| Dano a construções | 60 por projétil |
| Velocidade | 3,5 |
| Campo de visão | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

A serpe da morte é a máquina de guerra pagã do [círculo de pedras](../buildings/henge.md): 500 pontos de vida e três ataques à distância, uma pedra que causa 70 (60 a construções), uma nuvem de veneno e uma poça de gosma. Custa 400 de comida e 50 de ouro. É lenta (velocidade 3,5), tem armadura de 5 na frente e quase nada atrás, e não dispara por conta própria: espera a sua ordem.

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Círculo de pedras](../buildings/henge.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- [Serpe da Morte](../upgrades/infernal-engine.md)
- Só para o lado pagão ou neutro: o botão some assim que você constrói: [Igreja](../buildings/church-stone.md) (o caminho imperial).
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
- [Cuspir cálculo biliar](../commands/spit-projectile.md)
- [Esguichar bile venenosa](../commands/poison-bile.md)
- [Esguichar gosma](../commands/squirt-ichor.md)
- [Repor munição](../commands/resupply.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Fugir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Habilidades <!-- #abilities -->

Os três ataques alcançam 60 m e gastam uma barra de mana de 60, que começa vazia e se enche sozinha, cerca de 1 ponto por segundo.

- **[Cuspir cálculo biliar](../commands/spit-projectile.md):** 2 de mana por disparo. 70 de dano e 60 de dano estrutural, menos a armadura. Todas as unidades a menos de 8 m do impacto, inclusive as suas, sofrem um décimo disso.
- **[Esguichar bile venenosa](../commands/poison-bile.md):** 30 de mana. Todas as unidades a menos de 15 m do ponto onde ela cai, de qualquer lado, perdem 10 pontos de vida a cada 3 s, 8 vezes (até 80 em cerca de 24 s).
- **[Esguichar gosma](../commands/squirt-ichor.md):** 50 de mana. Uma poça de 15 m em que todos perdem 2 pontos de vida por segundo e mal conseguem andar (velocidade 1) durante cerca de 31 s.
- **Demoníaco:** o fogo sagrado causa o dobro de dano, e [Exorcizar demônios](../commands/exorcism.md) funciona contra ela.

## Forte contra <!-- #strong-against -->

Os valores de dano abaixo são por golpe ou por disparo, antes dos bônus de pesquisa, experiência, altura e formação: o ataque menos a armadura do lado atingido (veja [Combate](../mechanics/combat.md)).

- **Tudo o que está à distância.** 70 por pedra: 58 contra um cavaleiro, 55 contra um [piqueiro imperial](man-at-arms.md).
- **Tropas amontoadas.** A bile venenosa e a gosma atingem formações inteiras, através da armadura, e a gosma as segura no lugar para as suas outras armas.
- **Construções**: 60 de dano estrutural por pedra.

## Fraco contra <!-- #weak-against -->

- **Cavalaria e tropas rápidas.** Toda cavalaria é considerada muito forte contra ela; um cavaleiro causa 24 por golpe de frente e 28 por trás.
- **Arqueiros e mosqueteiros**: ela não tem armadura contra flechas, então uma flecha causa 10 e uma bala, 15.
- **Suas próprias tropas perto do alvo**: a bile e a gosma ferem as suas unidades tanto quanto as do inimigo.

## Dicas <!-- #tips -->

- Mantenha-a atrás da sua linha e mande-a disparar; ela espera por ordens.
- Cubra uma formação de gosma e depois atire pedras nela enquanto ela se arrasta.
- Mantenha suas próprias tropas longe da bile e da gosma.
