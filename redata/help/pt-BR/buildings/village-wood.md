---
title: Aldeia
order: 10
translation-of: 13dc80f15342
---

# Aldeia

<!-- gen:icon -->
![Aldeia](game:interface/icons/buildings/village.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Village Wood
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 300 madeira |
| Tempo de construção | 30 s |
| Solidez (estado da construção) | 400 |
| Custo de reparo | 300 madeira |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

A aldeia é um pequeno povoado de camponeses longe do solar. Ela treina camponeses e produz carroças, recebe as mercadorias coletadas por perto e as envia para casa de carroça. A maioria das outras construções exige primeiro uma aldeia.

## Efeito <!-- #what-it-does -->

- **Depósito:** os camponeses que trabalham por perto entregam aqui, em vez de ir até o solar. As mercadorias ficam no depósito da própria aldeia.
- **Carroça:** quando a aldeia fica pronta, o solar mais próximo envia a ela uma [carroça](../units/cart.md) de graça. A carroça leva até 500 por vez para as suas reservas ([transporte e entrega](../mechanics/resources.md#carrying-and-delivering)).
- **Treina** camponeses e produz carroças.
- **Perdas:** se for destruída com mercadorias guardadas, ela as deixa no chão em sacos que os camponeses de qualquer jogador podem pegar.
- **Linha de suprimentos:** [Criar uma linha de suprimentos por terra](../commands/set-up-overland-supply-route.md) define uma rota de carroças.

## Defesa <!-- #defence -->

- **Solidez:** 400.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Fogo:** cada flecha incendiária que acerta tem 15% de chance de provocar um incêndio. Se ninguém fizer nada, o fogo cresce até consumir a construção e pode saltar para outras a até 25 m. Mande camponeses [apagar o fogo](../commands/extinguish.md).
- **Reparo:** os camponeses fazem o [reparo](../commands/repair.md), e o custo é pago aos poucos, durante o trabalho ([solidez e reparo](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construído por <!-- #built-by -->

<!-- gen:trained -->
- **Construído por:** [Camponês](../units/peasant.md)
- **Vem de:** construir: [Castelo imperial](castle-celestial.md), construir: [Castelo pagão](castle-pagan.md), construir: [Castelo renascentista](castle-tech.md), construir: [Torre de menagem imperial](keep-celestial.md), construir: [Torre de menagem pagã](keep-pagan.md), construir: [Torre de menagem renascentista](keep-tech.md), construir: [Solar](manor.md), construir: [Palácio imperial](palace-celestial.md), construir: [Palácio pagão](palace-pagan.md), construir: [Palácio renascentista](palace-tech.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- Nada além do custo.
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- **Treina:** [Camponês](../units/peasant.md), [Carroça](../units/cart.md)
- **Construir libera:** [Quartel](barracks-stone.md), [Igreja](church-stone.md), [Porto](dock-wood.md), [Casa das guildas](guildhall-stone.md), [Mastro de maio](maypole.md), [Loja](shop-stone.md), [Estábulo](stables.md), [Fazenda comum](standard-farm.md)
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Criar uma linha de suprimentos por terra](../commands/set-up-overland-supply-route.md)
- [Limpar linha de suprimentos](../commands/clear-supply-route.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- Construa aldeias ao lado de boas terras de cultivo, bosques ou minas para poupar caminhadas.
- As carroças levam as mercadorias da aldeia para as suas reservas: proteja a estrada.
- Não deixe uma aldeia distante encher demais: se ela cair, o que estiver guardado fica para o inimigo.
- Libera a fazenda, o quartel, o estábulo, a igreja, o mastro de maio, a casa das guildas, a loja e o porto.
