---
title: Catedral
order: 10
translation-of: f969fdbe079a
---

# Catedral

<!-- gen:icon -->
![Catedral](game:interface/icons/buildings/cathedral.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cathedral Stone
```

<!-- facts:static -->
| | |
|---|---|
| Custo | 600 madeira, 150 ouro |
| Tempo de construção | 200 s |
| Solidez (estado da construção) | 1000 |
| Custo de reparo | 600 madeira, 150 ouro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Função <!-- #role -->

A catedral treina bispos e inquisidores e pesquisa o [Escudo de Deus](../upgrades/masonry.md), a [cirurgia](../upgrades/surgery.md), a [Cruzada](../upgrades/crusade.md) e a [besta](../upgrades/crossbow.md). Ela transforma sua torre de menagem no castelo imperial.

## Efeito <!-- #what-it-does -->

- **Devoção.** Depois da [Cruzada](../upgrades/crusade.md), cada catedral acumula devoção: 1,4 a cada 1,9 segundo (cerca de 44 por minuto). Antes da Cruzada, a devoção não vem sozinha, mas religiosos em [oração](../commands/pray-for-righteousness.md) podem encher uma catedral até 100. Ela guarda 400 depois da Cruzada, 1000 depois da [Caça às bruxas](../upgrades/malleus-maleficarum.md) e 1200 quando você constrói a [Estátua do Arcanjo](michael-statue.md).
- **Atos de Deus.** Os [bispos](../units/bishop.md) gastam a devoção somada de todas as suas catedrais: [Visões](../commands/inflict-vision.md) 100, [Espalhar a peste](../commands/inflict-plague.md) 300, [Infligir cegueira](../commands/inflict-blindness.md) 400, [Provocar terremoto](../commands/inflict-earthquake.md) 900 (depois da Caça às bruxas), [Invocar raio](../commands/inflict-lightning.md) 700 (com a estátua). A [página do bispo](../units/bishop.md) traz todos eles.
- **Castelo imperial:** quando fica pronta, ela transforma sua torre de menagem no castelo imperial.

## Defesa <!-- #defence -->

- **Solidez:** 1000.
- **O que causa dano:** os soldados mal deixam um arranhão (0,1 por golpe). Quem faz o serviço são as máquinas de cerco, os sapadores e o fogo ([cerco](../mechanics/siege.md#structural-damage)).
- **Fogo:** à prova de fogo. Flechas incendiárias não provocam incêndio aqui, mas um espião incendiário, o fogo grego e os raios ainda conseguem.
- **Reparo:** os camponeses fazem o [reparo](../commands/repair.md), e o custo é pago aos poucos, durante o trabalho ([solidez e reparo](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Construído por <!-- #built-by -->

<!-- gen:trained -->
- **Construído por:** [Camponês](../units/peasant.md)
<!-- /gen:trained -->

## Requisitos <!-- #needs -->

<!-- gen:needs -->
- construir: [Mosteiro](monastery.md)
- Só para o lado imperial ou neutro: o botão some assim que você constrói: [Mastro de maio](maypole.md) (o caminho pagão).
<!-- /gen:needs -->

## Leva a <!-- #leads-to -->

<!-- gen:leads -->
- **Treina:** [Bispo](../units/bishop.md), [Inquisidor](../units/inquisitor.md)
- **Pesquisas aqui:** [Escudo de Deus](../upgrades/masonry.md), [Cirurgia](../upgrades/surgery.md), [Cruzada](../upgrades/crusade.md), [Besta](../upgrades/crossbow.md)
- **Construir libera:** [Bispo](../units/bishop.md), [Scriptorium](scriptorium.md), [Melhoria: muralha](../upgrades/technological-wall-to-celestial-wall.md), [Melhoria: santo capítulo](../upgrades/upgrade-holy-chapter.md)
<!-- /gen:leads -->

## Ordens <!-- #commands -->

<!-- gen:commands -->
- [Localizar: bispo](../commands/bishop-locator.md)
<!-- /gen:commands -->

## Dicas <!-- #tips -->

- A Cruzada libera a Estátua do Arcanjo e os primeiros atos de Deus.
- Uma catedral guarda 400 de devoção: construa mais para juntar o suficiente para os grandes atos.
- A [besta](../upgrades/crossbow.md) faz todos nos seus fortes e torres dispararem.
