---
title: Moschettiere
order: 10
translation-of: 45b44ca213fc
---

# Moschettiere

<!-- gen:icon -->
![Moschettiere](game:interface/icons/characters/tech_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Gunner
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 100 cibo, 15 oro |
| Consumo di cibo | 1 |
| Punti vita | 50 |
| Armatura | 6 (fronte 2, fianchi 1, retro 0) |
| Attacco corpo a corpo | 15 ogni 2 s |
| Attacco a distanza | 20 ogni 4,2 s, gittata 70 m |
| Danni agli edifici | 1 per proiettile |
| Velocità | 5,5 |
| Raggio visivo | 14 (70 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Il moschettiere spara con il moschetto: 20 danni ogni 4 secondi circa, fino a 70 m. Costa 100 cibo e 15 oro alla [caserma](../buildings/barracks-stone.md) e richiede la ricerca [Bombarda](../upgrades/gunpowder.md), [Polvere da sparo](../upgrades/celestial-gunpowder.md) o un'[università](../buildings/university.md). Scompare quando imbocchi una via pura (statua dell'Arcangelo o Uomo di vimini). Ha 50 punti vita e armatura 2 sul fronte.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Caserma](../buildings/barracks-stone.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- [Bombarda (ricerca)](../upgrades/gunpowder.md) o [Polvere da sparo](../upgrades/celestial-gunpowder.md) o costruire: [Università](../buildings/university.md)
- Non sulle vie pure: il pulsante scompare appena costruisci uno di questi edifici: [Statua dell'Arcangelo](../buildings/michael-statue.md) o [L'Uomo di vimini](../buildings/wickerman.md).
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
- [Non tirare](../commands/hold-fire.md)
- [Tirare a volontà](../commands/fire-at-will.md)
- [Tenere la posizione (formazione)](../commands/hold-ground.md)
- [Tormentare il nemico](../commands/skirmish-mode.md)
- [Prendere il carretto](../commands/take-cart.md)
- [Entrare nel Portale oscuro](../commands/enter-dark-portal.md)
- [Interrogare](../commands/interrogate.md)
- [Fuoco (proiettile)](../commands/fire-bullet.md)
- [Trasformare truppe in contadini](../commands/military-unit-convert-to-peasant.md)
- [Presidiare](../commands/garrison.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Schierarsi](../commands/formation.md)
- [Allenarsi](../commands/train.md)
- [Salire dalla torre d'assedio](../commands/scale-siege-tower.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Abilità <!-- #abilities -->

- **[Fuoco (proiettile)](../commands/fire-bullet.md):** 20 danni, un tiro ogni 3,4–5 s, gittata 70 m. Ha bisogno di una linea di tiro libera: non spara sopra muri o colline.
- **I proiettili ignorano l'armatura contro le frecce.** Macchine d'assedio, religiosi e mostri che non temono le frecce subiscono dai proiettili i danni pieni.
- **Munizioni:** 16 tiri. Le munizioni si ricaricano da sole di circa 1 punto al secondo, e più in fretta entro 25 m da un [carro di rifornimenti](supply-wagon.md) (50 m dopo [Logistica](../upgrades/logistics.md)).
- **[Tormentare il nemico](../commands/skirmish-mode.md):** arretra fino a 40 m dai nemici che si avvicinano.
- **[Prendere il carretto](../commands/take-cart.md).**
- La ricerca [Baionetta](../upgrades/upgrade-to-bayonet.md) trasforma ogni moschettiere in un [moschettiere con baionetta](gunner-bayonet.md).

## Forte contro <!-- #strong-against -->

I danni indicati qui sotto valgono per colpo o per tiro, senza i bonus di ricerca, esperienza, altezza e formazione: l'attacco meno l'armatura del lato colpito (vedi [Combattimento](../mechanics/combat.md)).

- **Macchine d'assedio e religiosi.** 15 danni a proiettile contro un mangano, una bombarda o un vescovo, dove una freccia non fa nulla.
- **Truppe leggere**: 18 contro un arciere, 19 contro un contadino o un giavellottista.
- **Armature, meglio delle frecce**: 8 contro il fronte di un cavaliere o di un [armigero](pikeman.md), invece dei 3 di una freccia.

## Debole contro <!-- #weak-against -->

- **Arcieri**: il gioco considera gli arcieri più efficaci contro i moschettieri che viceversa, e gli arcieri possono tirare sopra i ripari mentre il moschettiere ha bisogno di visuale libera.
- **Cavalleria pesante.** Un cavaliere gli fa 27 danni a colpo: bastano due colpi. Il gioco considera la cavalleria pesante efficace contro tutte le truppe da tiro.
- **Le armature più pesanti**: 2 contro un [guerriero del sole](pagan-pikeman.md), 1 contro un [Behemoth](behemoth.md) o [Abaddon](abaddon.md).

## Consigli <!-- #tips -->

- I moschettieri sono fragili (50 punti vita): tienili dietro una linea.
- Usali contro ciò che le frecce non scalfiscono: macchine d'assedio, religiosi e mostri con armatura contro le frecce.
- Dagli terreno aperto: dietro una siepe o un crinale non sparano.
