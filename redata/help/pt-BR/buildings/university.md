---
title: Universidade
order: 10
translation-of: 0d1e66fdfd24
---

# Universidade

<!-- gen:icon -->
![Universidade](game:interface/icons/buildings/university.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: University
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 1000 madeira, 400 ouro |
| Tempo de construção | 200 s |
| Solidez (estado da construção) | 500 |
| Custo de reparo | 1000 madeira, 400 ouro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

A universidade é o centro de pesquisas da Renascença: bombardas, foguetes de guerra, espionagem, baioneta e os moinhos e serrarias avançados. É cara (1000 de madeira, 400 de ouro) e fica oculta nos caminhos puros.

## Efeito <!-- #what-it-does -->

- **Pesquisas:** bombarda, foguetes de guerra, espionagem, baioneta, moinho de vento avançado e serraria avançada (veja a lista abaixo).
- **Palácio renascentista:** quando fica pronta, ela transforma seu castelo no palácio renascentista.

## Defesa <!-- #defence -->

- **Solidez:** 500.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Fogo:** cada flecha incendiária que acerta tem 5% de chance de provocar um incêndio. Se ninguém fizer nada, o fogo cresce até consumir a construção e pode saltar para outras a até 25 m. Mande camponeses [apagar o fogo](../commands/extinguish.md).
- **Reparo:** os camponeses fazem o [reparo](../commands/repair.md), e o custo é pago aos poucos, durante o trabalho ([solidez e reparo](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construído por <!-- #built-by -->

<!-- gen:trained -->
- **Construído por:** [Camponês](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Observatório](observatory.md)
- Não nos caminhos puros: o botão some assim que você constrói: [Estátua do Arcanjo](michael-statue.md) ou [O Homem de Vime](wickerman.md).
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- **Pesquisas aqui:** [Moinho de vento avançado](../upgrades/advanced-windmill.md), [Serraria avançada](../upgrades/advanced-sawmill.md), [Bombarda (pesquisa)](../upgrades/gunpowder.md), [Foguetes de guerra](../upgrades/rocketry.md), [Espionagem](../upgrades/espionage.md), [Baioneta](../upgrades/upgrade-to-bayonet.md)
- **Construir libera:** [Mosqueteiro](../units/gunner.md), [Rotação de culturas](../upgrades/crop-rotation.md), [Cavalaria pesada: barda de placas](../upgrades/heavy-cavalry-plate-barding.md), [Infantaria pesada: armadura de placas](../upgrades/heavy-infantry-plate-armour.md), [Infantaria pesada: aço temperado](../upgrades/heavy-infantry-tempered-steel-blade.md), [Cavalaria leve: armas perfurantes](../upgrades/light-cavalry-armour-piercing-weapon.md), [Cavalaria leve: barda de placas](../upgrades/light-cavalry-plate-barding.md), [Infantaria leve: armas perfurantes](../upgrades/light-infantry-armour-piercing-weapon.md), [Infantaria leve: armadura de argolas](../upgrades/light-infantry-ringmail-armour.md), [Baioneta](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- Nenhuma própria.
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Construí-la libera na hora os [mosqueteiros](../units/gunner.md). Bombardas e galeaças exigem a [pesquisa da bombarda](../upgrades/gunpowder.md).
- Concluí-la também transforma seu castelo no palácio renascentista.
