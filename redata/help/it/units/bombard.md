---
title: Bombarda
order: 10
translation-of: 0060df1fe37a
---

# Bombarda

<!-- gen:icon -->
![Bombarda](game:interface/icons/characters/tech_bombard.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bombard
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 100 cibo, 100 legna, 50 oro |
| Consumo di cibo | 2 |
| Punti vita | 100 |
| Armatura | 5 (fronte 5, fianchi 3,5, retro 0,5) |
| Attacco a distanza | 45 ogni 10 s, gittata 150 m |
| Danni agli edifici | 50 per proiettile |
| Velocità | 3,7 |
| Raggio visivo | 12 (60 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

La bombarda è un cannone primitivo: 45 danni (50 agli edifici) ogni 10 secondi circa, da 20 m fino a circa 150 m. Richiede la ricerca [Bombarda](../upgrades/gunpowder.md) e scompare quando imbocchi una via pura. Ha solo 100 punti vita, armatura 5 sul fronte e quasi nessuna sul retro, e all'inizio ha l'ordine Non tirare.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Armeria](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- [Bombarda (ricerca)](../upgrades/gunpowder.md)
- Non sulle vie pure: il pulsante scompare appena costruisci uno di questi edifici: [Statua dell'Arcangelo](../buildings/michael-statue.md) o [L'Uomo di vimini](../buildings/wickerman.md).
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Alt](../commands/halt.md)
- [Non tirare](../commands/hold-fire.md)
- [Interrogare](../commands/interrogate.md)
- [Tirare a volontà](../commands/fire-at-will.md)
- [Fuoco (bombarda)](../commands/fire-bombard.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Abilità <!-- #abilities -->

- **[Fuoco (bombarda)](../commands/fire-bombard.md):** 45 danni e 50 danni agli edifici, un tiro ogni 8–12 s. Sceglie da sola i bersagli fino a circa 140 m e spara fino a 150 m. Non può colpire nulla a meno di 20 m. Ogni unità entro 8 m dal punto colpito, comprese le tue, subisce un decimo dei danni.
- **Munizioni:** 3 tiri. Le munizioni si ricaricano da sole di circa 1 punto al secondo, e più in fretta entro 25 m da un [carro di rifornimenti](supply-wagon.md) (50 m dopo [Logistica](../upgrades/logistics.md)). Un tiro impiega circa 43 s a tornare da solo.
- **[Non tirare](../commands/hold-fire.md):** all'inizio non spara da sola; dalle l'ordine [Tirare a volontà](../commands/fire-at-will.md) o un bersaglio.
- **Armatura contro le frecce:** frecce e giavellotti fanno solo un quarto dei loro danni. Non supera pendenze oltre i 30°.

## Forte contro <!-- #strong-against -->

I danni indicati qui sotto valgono per colpo o per tiro, senza i bonus di ricerca, esperienza, altezza e formazione: l'attacco meno l'armatura del lato colpito (vedi [Combattimento](../mechanics/combat.md)).

- **Torri, forti ed edifici**: 50 danni agli edifici per tiro, da fuori della loro gittata.
- **Bersagli pesanti.** Una palla fa 33 danni a un cavaliere, 30 a un [picchiere imperiale](man-at-arms.md) e ancora 20 a un [Behemoth](behemoth.md) o ad [Abaddon](abaddon.md), dove le frecce non fanno nulla.
- **Arcieri**: di fronte, le loro frecce non le fanno nulla.

## Debole contro <!-- #weak-against -->

- **Cavalleria e chiunque si avvicini.** Entro 20 m non può sparare; un cavaliere le fa 24 danni a colpo e lei ha 100 punti vita. Il gioco considera ogni tipo di cavalleria e di fanteria efficace contro di lei.
- **Moschettieri**: 15 a proiettile.

## Consigli <!-- #tips -->

- Bombarda torri e forti da distanza di sicurezza.
- Porta con te un [carro di rifornimenti](supply-wagon.md): tre tiri finiscono in fretta, e la ricarica da sola è lenta.
- Proteggila dalla cavalleria con picche o lance.
