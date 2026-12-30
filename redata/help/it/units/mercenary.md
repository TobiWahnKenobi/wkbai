---
title: Mercenario
order: 10
translation-of: 8ab09b0dc874
---

# Mercenario

<!-- gen:icon -->
![Mercenario](game:interface/icons/characters/unaligned_mercenary.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Mercenary
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 20 oro |
| Punti vita | 120 |
| Armatura | 8 (fronte 10, fianchi 5, retro 2) |
| Attacco corpo a corpo | 25 ogni 3 s |
| Velocità | 3 |
| Raggio visivo | 3 (15 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Il mercenario si paga solo in oro (20 oro alla [taverna](../buildings/tavern-wood.md)) e non consuma cibo: è utile quando il cibo scarseggia. È fanteria pesante con 120 punti vita, un colpo da 25 ogni 3 secondi e un'armatura di 10 sul fronte, 5 sui fianchi e 2 alle spalle. Sa anche dare fuoco agli edifici.

## Abilità <!-- #abilities -->

- **[Appiccare il fuoco](../commands/arson.md):** il mercenario resta 15 secondi accanto a un edificio nemico e lo incendia. Se viene interrotto, non brucia nulla. Un incendio appena acceso toglie subito 5 di solidità, poi continua a bruciare, cresce e si propaga agli edifici entro 25 m finché i contadini non lo spengono. Una formazione che riceve l'ordine si scioglie e ogni membro appicca un incendio.

## Forte contro <!-- #strong-against -->

- **Edifici**, con il fuoco: un incendio fa molto più dello 0,1 di solidità che il mercenario toglie a colpo.
- **Fanteria leggera**: 23 a colpo contro un [arciere](archer.md) o un [moschettiere](gunner.md).

## Debole contro <!-- #weak-against -->

- **Fanteria pesante regolare.** Infligge 17 ogni 3 secondi a un [lanciere](spearman.md); il lanciere ne restituisce 20 ogni 2,5 secondi.
- **Cavalleria**: un [cavaliere](knight.md) infligge 19 a colpo e il mercenario risponde con soli 13.
- **L'[Arcangelo](michael.md), [Abaddon](abaddon.md) e il [Behemoth](behemoth.md)**: i mercenari inattivi fuggono davanti a loro.
- Vede poco (raggio visivo 3) ed è lento (velocità 3).

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Taverna](../buildings/tavern-wood.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Nient'altro che l'edificio che la addestra e il costo.
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Unirsi alla formazione](../commands/join-formation.md)
- [Alt](../commands/halt.md)
- [Attaccare a volontà](../commands/aggression.md)
- [Tenere la posizione](../commands/passivity.md)
- [Prendere il carretto](../commands/take-cart.md)
- [Entrare nel Portale oscuro](../commands/enter-dark-portal.md)
- [Salire dalla torre d'assedio](../commands/scale-siege-tower.md)
- [Interrogare](../commands/interrogate.md)
- [Appiccare il fuoco](../commands/arson.md)
- [Attaccare](../commands/attack.md)
- [Trasformare truppe in contadini](../commands/military-unit-convert-to-peasant.md)
- [Presidiare](../commands/garrison.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Schierarsi](../commands/formation.md)
- [Allenarsi](../commands/train.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Assolda mercenari quando le tue fattorie non bastano a sfamare altri soldati.
- Usali per incendiare gli edifici nemici più isolati mentre l'esercito tiene occupato l'avversario.
- Affiancali a unità più veloci che vedano per loro.
