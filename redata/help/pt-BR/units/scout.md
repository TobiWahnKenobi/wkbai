---
title: Batedor
order: 10
translation-of: f238741e37e9
---

# Batedor

<!-- gen:icon -->
![Batedor](game:interface/icons/characters/unaligned_scout.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Scout
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 60 comida |
| Consumo de comida | 1 |
| Pontos de vida | 50 |
| Armadura | 5 (frente 1, lados 0, retaguarda 0) |
| Ataque corpo a corpo | 4 a cada 2 s |
| Velocidade | 8 |
| Campo de visão | 20 (100 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O batedor explora. É rápido (velocidade 8) e enxerga a 100 m (campo de visão 20), mais longe que qualquer outra unidade a pé ou a cavalo, mas só tem 50 pontos de vida e um golpe de 4. Treine-o no [entreposto comercial](../buildings/trading-post.md) por 60 de comida. Ele sobe encostas de montanha que outras unidades não conseguem subir.

## Habilidades <!-- #abilities -->

- **[Reconhecer o terreno](../commands/recon.md):** o batedor explora sozinho, rumo à base inimiga menos explorada. Quando é visto pela primeira vez por uma torre, um forte, um portão, uma sede, um arqueiro ou um cavaleiro leve do inimigo, ele recua 100 m e tenta outro caminho, e evita os lugares onde se assustou. Com menos da metade da vida, volta para casa para se curar, se você tiver um carroção de suprimentos ou um mosteiro.
- **[Parar de explorar](../commands/stop-recon.md)** devolve o controle dele a você.
- **Alertas:** quando não está explorando sozinho, ele dá o alarme sempre que vê um soldado inimigo. Não reconhece um espião disfarçado.
- **[Luneta](../upgrades/telescope.md):** depois desta pesquisa (100 de ouro no [observatório](../buildings/observatory.md)), o batedor parado ergue a luneta e enxerga duas vezes mais longe, a 200 m.

## Forte contra <!-- #strong-against -->

- Nada em combate.

## Fraco contra <!-- #weak-against -->

- **Tudo.** O jogo considera o batedor um alvo ideal da cavalaria leve, que é mais rápida.
- **Torres:** com 50 pontos de vida, ele não dura muito perto de uma.
- O [Arcanjo](michael.md), [Abadom](abaddon.md) e o [beemote](behemoth.md) põem em fuga os batedores ociosos.

## Treinado em / construído por <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Treinado em:** [Entreposto comercial](../buildings/trading-post.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada além da construção que treina a unidade e do custo.
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- Nada: não libera nenhuma construção, unidade ou pesquisa.
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Capturar](../commands/capture.md)
- [Pegar a carroça](../commands/take-cart.md)
- [Parar](../commands/halt.md)
- [Entrar no portal sombrio](../commands/enter-dark-portal.md)
- [Interrogar](../commands/interrogate.md)
- [Atacar (Attack)](../commands/attack.md)
- [Transformar tropas em camponeses](../commands/military-unit-convert-to-peasant.md)
- [Guarnecer](../commands/garrison.md)
- [Subir a bordo](../commands/board-vessel.md)
- [Subir pela torre de cerco](../commands/scale-siege-tower.md)
- [Reconhecer o terreno](../commands/recon.md)
- [Parar de explorar](../commands/stop-recon.md)
- [Treinar](../commands/train.md)
- [Repor munição](../commands/resupply.md)
- [Proteger a próxima unidade selecionada](../commands/guard.md)
- [Fugir](../commands/run-away.md)
- [Mover](../commands/move.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Mande-o [reconhecer o terreno](../commands/recon.md) logo no começo para descobrir onde o inimigo está construindo.
- Com a luneta, deixe batedores no alto de morros perto da rota do inimigo: são postos de vigia baratos.
- Deixe um parado perto da sua fronteira para avisar dos ataques.
