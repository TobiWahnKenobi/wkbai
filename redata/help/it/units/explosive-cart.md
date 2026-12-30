---
title: Carretto esplosivo
order: 10
translation-of: d9694f37b101
---

# Carretto esplosivo

<!-- gen:icon -->
![Carretto esplosivo](game:interface/icons/characters/Tech_Explosive_Cart.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Explosive Cart
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 200 cibo, 50 oro |
| Consumo di cibo | 3 |
| Punti vita | 200 |
| Armatura | 5 (fronte 5, fianchi 3,75, retro 0,5) |
| Attacco corpo a corpo | 10 ogni 2 s |
| Velocità | 5 |
| Raggio visivo | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Il carretto esplosivo è una bomba mobile: portalo accanto a un bersaglio e [fallo esplodere](../commands/trigger-explosives.md). Costa 200 cibo e 50 oro all'[armeria](../buildings/armoury-stone.md) e richiede un [osservatorio](../buildings/observatory.md). Ha 200 punti vita e un'armatura contro le frecce, ma nessun attacco.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Armeria](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Osservatorio](../buildings/observatory.md)
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Far esplodere](../commands/trigger-explosives.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Abilità <!-- #abilities -->

- **[Far esplodere](../commands/trigger-explosives.md):** accende una miccia da 30 secondi; la barra di carica fa il conto alla rovescia. Mentre la miccia brucia, il carretto accelera da 5 a 8. Poi esplode e sparisce.
- **L'esplosione** colpisce ogni unità ed edificio entro 30 m, compresi i tuoi, attraverso qualsiasi armatura: fino a 480 punti vita e 300 di solidità proprio accanto, sempre meno fino a zero a 30 m. Il cerchio mostrato quando lo selezioni è di soli 20 m.
- **Le frecce infuocate** di arcieri o brulotti lo fanno esplodere subito, due volte su tre, con la miccia accesa o no.
- **Su una nave:** se esplode a bordo di una [cocca](cog.md), distrugge anche la cocca.
- **Armatura contro le frecce:** frecce e giavellotti fanno solo un quarto dei loro danni.

## Forte contro <!-- #strong-against -->

- **Porte fortificate, mura ed edifici**: 300 di solidità al centro.
- **Formazioni fitte**: 480 al centro uccide tutto tranne i mostri più grandi.

## Debole contro <!-- #weak-against -->

I danni indicati qui sotto valgono per colpo o per tiro, senza i bonus di ricerca, esperienza, altezza e formazione: l'attacco meno l'armatura del lato colpito (vedi [Combattimento](../mechanics/combat.md)).

- **Farsi sorprendere per strada.** Un cavaliere gli fa 24 danni a colpo, e lui non può difendersi.
- **Frecce infuocate**, che possono farlo saltare in aria in mezzo alle tue truppe.

## Consigli <!-- #tips -->

- Accendi la miccia circa 30 s prima che raggiunga il bersaglio e tieni le tue truppe a più di 30 m.
- Usalo contro porte fortificate e formazioni fitte.
- Tienilo lontano dagli arcieri nemici con frecce infuocate.
