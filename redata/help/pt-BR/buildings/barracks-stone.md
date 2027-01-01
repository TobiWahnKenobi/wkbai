---
title: Quartel
order: 10
translation-of: d4eb925cfa12
---

# Quartel

<!-- gen:icon -->
![Quartel](game:interface/icons/buildings/barracksstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Barracks Stone
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 200 madeira |
| Tempo de construção | 50 s |
| Solidez (estado da construção) | 600 |
| Custo de reparo | 200 madeira |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

O quartel treina soldados a pé: arqueiros e lanceiros desde o começo; depois, conforme as suas pesquisas, homens de armas, piqueiros imperiais, arqueiros imperiais e mosqueteiros. Ele também libera o arsenal, o boneco de treino, a torre de vigia e o forte.

## Efeito <!-- #what-it-does -->

- **Treina** soldados a pé, um após o outro, na ordem da fila (veja a lista abaixo).
- **Munição:** arqueiros, mosqueteiros, máquinas de cerco e outras tropas que usam munição, suas ou dos seus aliados, recuperam 10 a cada 5 segundos, mais ou menos, enquanto estão a até 25 m; com [Logística](../upgrades/logistics.md), a até 50 m.
- **Ponto de encontro:** coloque-o em um [boneco de treino](training-dummy.md), e os novos recrutas começam a treinar na hora.

## Defesa <!-- #defence -->

- **Solidez:** 600.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Fogo:** cada flecha incendiária que acerta tem 2,5% de chance de provocar um incêndio. Se ninguém fizer nada, o fogo cresce até consumir a construção e pode saltar para outras a até 25 m. Mande camponeses [apagar o fogo](../commands/extinguish.md).
- **Reparo:** os camponeses fazem o [reparo](../commands/repair.md), e o custo é pago aos poucos, durante o trabalho ([solidez e reparo](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construído por <!-- #built-by -->

<!-- gen:trained -->
- **Construído por:** [Camponês](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada além do custo.
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- **Treina:** [Arqueiro](../units/archer.md), [Lanceiro](../units/spearman.md), [Homem de armas](../units/pikeman.md), [Arqueiro imperial](../units/celestial-archer.md), [Piqueiro imperial](../units/man-at-arms.md), [Mosqueteiro](../units/gunner.md), [Mosqueteiro com baioneta](../units/gunner-bayonet.md)
- **Construir libera:** [Arsenal](armoury-stone.md), [Forte](fort-wood.md), [Boneco de treino](training-dummy.md), [Torre de vigia](watch-tower.md)
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- Nenhuma própria.
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Construa-o cedo; alguns arqueiros e lanceiros já desencorajam os primeiros saques.
- Coloque-o onde seus arqueiros costumam lutar: ele repõe as flechas deles.
- Dois ou três bonecos de treino ao lado dele dão um pouco de experiência a cada recruta.
