---
title: Corsaro
order: 10
translation-of: 84496ca1d322
---

# Corsaro

<!-- gen:icon -->
![Corsaro](game:interface/icons/characters/unaligned_archer_boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Arrow Boat
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 100 cibo, 400 legna |
| Consumo di cibo | 3 |
| Punti vita | 300 |
| Armatura | 10 (fronte 8, fianchi 8, retro 8) |
| Attacco corpo a corpo | 20 ogni 2 s |
| Attacco a distanza | 26 ogni 4 s, gittata 70 m |
| Velocità | 8 |
| Raggio visivo | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Il corsaro è una nave da guerra piena di arcieri: 300 punti vita, armatura 8 su ogni lato e salve di tre dardi, ciascuno da 26 danni. Costa 100 cibo e 400 legna al [porto](../buildings/dock-wood.md). I dardi non gli finiscono mai.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Porto](../buildings/dock-wood.md)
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
- [Alt](../commands/halt.md)
- [Non tirare](../commands/hold-fire.md)
- [Tirare a volontà](../commands/fire-at-will.md)
- [Salva di frecce infuocate](../commands/arrow-boat-attack.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Riparare (in porto)](../commands/docking.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Abilità <!-- #abilities -->

- **[Salva di frecce infuocate](../commands/arrow-boat-attack.md):** lasciato a sé stesso, tira 3 dardi ogni 4 s contro le unità nemiche più vicine entro 70 m, al massimo 3. Se gli assegni un bersaglio, gli tira addosso tutti e 3 i dardi ogni 5 s.
- I suoi dardi contano come frecce: chi ha un'armatura contro le frecce subisce solo un quarto dei danni.
- **[Riparare (in porto)](../commands/docking.md):** entro 25 m dal tuo porto la nave recupera 10 punti vita al secondo, per 1 legna al secondo.

## Forte contro <!-- #strong-against -->

I danni indicati qui sotto valgono per colpo o per tiro, senza i bonus di ricerca, esperienza, altezza e formazione: l'attacco meno l'armatura del lato colpito (vedi [Combattimento](../mechanics/combat.md)).

- **Brulotti.** Tre dardi fanno 25 danni ciascuno ai 70 punti vita di un brulotto: una salva lo affonda.
- **Truppe sulla riva.** 24 danni a dardo contro un arciere, 14 contro un cavaliere, tre dardi alla volta.
- **Cocche di fianco** (16 a dardo) e tutto ciò che non ha armatura.

## Debole contro <!-- #weak-against -->

- **[Galeazze](bombard-boat.md)**: l'armatura 22 lascia passare solo 4 danni per dardo, mentre ogni palla di una galeazza ne fa 42.
- **Macchine d'assedio e religiosi sulla riva**, con la loro armatura contro le frecce.
- **Brulotti in massa**, se non riesce ad affondarli prima: ciascuno fa 22 danni a freccia, tre frecce ogni 2 s.

## Consigli <!-- #tips -->

- Elimina le navi nemiche e le truppe sulla riva prima che le tue cocche sbarchino.
- Usalo per dare la caccia ai brulotti; lascia le galeazze alle tue galeazze.
- Tra un combattimento e l'altro rimandalo in porto a farsi riparare.
