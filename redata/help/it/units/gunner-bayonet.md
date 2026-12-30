---
title: Moschettiere con baionetta
order: 10
translation-of: a1362943de18
---

# Moschettiere con baionetta

<!-- gen:icon -->
![Moschettiere con baionetta](game:interface/icons/characters/tech_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Gunner Bayonet
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 100 cibo, 15 oro |
| Consumo di cibo | 1 |
| Punti vita | 80 |
| Armatura | 6 (fronte 10, fianchi 5, retro 2) |
| Attacco corpo a corpo | 35 ogni 3 s |
| Danni agli edifici | 1 per proiettile |
| Velocità | 4,5 |
| Raggio visivo | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Dopo la ricerca [Baionetta](../upgrades/upgrade-to-bayonet.md) (allo [scriptorium](../buildings/scriptorium.md) o all'[università](../buildings/university.md), 180 s), ogni [moschettiere](gunner.md) diventa un moschettiere con baionetta. Spara come un moschettiere, ma ha 80 punti vita invece di 50 e armatura 5 sul fronte. Con la baionetta inastata diventa fanteria pesante: non può sparare, ma combatte corpo a corpo con un colpo da 35 ogni 3 secondi e armatura 10 sul fronte.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Caserma](../buildings/barracks-stone.md)
- **Proviene da:** [Moschettiere](gunner.md), [Baionetta](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- [Baionetta](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Prendere il carretto](../commands/take-cart.md)
- [Unirsi alla formazione](../commands/join-formation.md)
- [Alt](../commands/halt.md)
- [Attaccare a volontà](../commands/aggression.md)
- [Tenere la posizione](../commands/passivity.md)
- [Entrare nel Portale oscuro](../commands/enter-dark-portal.md)
- [Interrogare](../commands/interrogate.md)
- [Attaccare](../commands/attack.md)
- [Presidiare](../commands/garrison.md)
- [Trasformare truppe in contadini](../commands/military-unit-convert-to-peasant.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Schierarsi](../commands/formation.md)
- [Togliere la baionetta](../commands/convert-to-gunner.md)
- [Allenarsi](../commands/train.md)
- [Salire dalla torre d'assedio](../commands/scale-siege-tower.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
- [Non tirare](../commands/hold-fire.md)
- [Tirare a volontà](../commands/fire-at-will.md)
- [Tenere la posizione (formazione)](../commands/hold-ground.md)
- [Tormentare il nemico](../commands/skirmish-mode.md)
- [Fuoco (proiettile)](../commands/fire-bullet.md)
- [Inastare la baionetta](../commands/convert-to-bayonet.md)
<!-- /gen:commands -->

## Abilità <!-- #abilities -->

- **Moschetto (senza baionetta):** [Fuoco (proiettile)](../commands/fire-bullet.md), 20 danni ogni 4 s circa, gittata 70 m, 16 tiri, serve una linea di tiro libera. I proiettili ignorano l'armatura contro le frecce.
- **[Inastare la baionetta](../commands/convert-to-bayonet.md):** monta la baionetta. Ora combatte come fanteria pesante e non può più sparare.
- **[Togliere la baionetta](../commands/convert-to-gunner.md):** smonta la baionetta per tornare a sparare.
- Ogni cambio dura quanto l'animazione con cui il soldato ricarica.

## Forte contro <!-- #strong-against -->

I danni indicati qui sotto valgono per colpo o per tiro, senza i bonus di ricerca, esperienza, altezza e formazione: l'attacco meno l'armatura del lato colpito (vedi [Combattimento](../mechanics/combat.md)).

- **Cavalleria pesante, con la baionetta inastata.** 23 danni a colpo contro il fronte di un cavaliere, che in cambio gliene fa solo 19. Il gioco lo considera efficace contro la cavalleria pesante, e questa, se lo colpisce di fronte mentre è in formazione, si sgancia.
- **Macchine d'assedio e religiosi, con il moschetto**, come il semplice moschettiere: 15 a proiettile dove le frecce non fanno nulla.

## Debole contro <!-- #weak-against -->

- **Armi da tiro, con la baionetta inastata.** Non può più rispondere al fuoco; il gioco considera arcieri e arcieri a cavallo efficaci contro di lui.
- **Cavalleria leggera**: giavellottisti e arcieri a cavallo si tengono a distanza.
- **La vera fanteria pesante in una mischia prolungata**: un [armigero](pikeman.md) gli fa 25 danni a colpo.

## Consigli <!-- #tips -->

- Spara mentre il nemico si avvicina, e inasta le baionette quando la cavalleria è vicina, invece di lasciar travolgere i moschettieri.
- Togli di nuovo le baionette quando la cavalleria se n'è andata: i proiettili di un moschettiere valgono più della sua lama.
