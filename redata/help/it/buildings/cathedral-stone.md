---
title: Cattedrale
order: 10
translation-of: f969fdbe079a
---

# Cattedrale

<!-- gen:icon -->
![Cattedrale](game:interface/icons/buildings/cathedral.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Cathedral Stone
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 600 legna, 150 oro |
| Tempo di costruzione | 200 s |
| Solidità (stato dell'edificio) | 1000 |
| Costo di riparazione | 600 legna, 150 oro |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

La cattedrale addestra vescovi e inquisitori e offre le ricerche [Scudo di Dio](../upgrades/masonry.md), [Chirurgia](../upgrades/surgery.md), [Crociata](../upgrades/crusade.md) e [Balestra](../upgrades/crossbow.md). Trasforma il tuo mastio nel castello imperiale.

## Effetto <!-- #what-it-does -->

- **Devozione.** Dopo la [Crociata](../upgrades/crusade.md) ogni cattedrale accumula devozione: 1,4 ogni 1,9 secondi (circa 44 al minuto). Prima della Crociata non ne guadagna da sola, ma i religiosi che [pregano](../commands/pray-for-righteousness.md) possono riempirla fino a 100. Ne contiene 400 dopo la Crociata, 1000 dopo la [Caccia alle streghe](../upgrades/malleus-maleficarum.md) e 1200 quando costruisci la [statua dell'Arcangelo](michael-statue.md).
- **Atti di Dio.** I [vescovi](../units/bishop.md) spendono la devozione di tutte le tue cattedrali messe insieme: [Visioni](../commands/inflict-vision.md) 100, [Infliggere la peste](../commands/inflict-plague.md) 300, [Infliggere cecità](../commands/inflict-blindness.md) 400, [Infliggere un terremoto](../commands/inflict-earthquake.md) 900 (dopo la Caccia alle streghe), [Infliggere un fulmine](../commands/inflict-lightning.md) 700 (con la statua). Li trovi tutti nella [pagina del vescovo](../units/bishop.md).
- **Castello imperiale:** una volta terminata, trasforma il tuo mastio nel castello imperiale.

## Difesa <!-- #defence -->

- **Solidità:** 1000.
- **Cosa fa danni:** i soldati scalfiscono appena l'edificio (0,1 a colpo). Il grosso dei danni lo fanno macchine d'assedio, zappatori e fuoco ([assedio](../mechanics/siege.md#structural-damage)).
- **Fuoco:** a prova di fuoco. Le frecce infuocate non incendiano l'edificio; possono ancora farlo una spia che appicca il fuoco, il fuoco greco e i fulmini.
- **Riparazione:** i contadini [riparano](../commands/repair.md) l'edificio e il costo si paga man mano ([solidità e riparazione](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Costruito da <!-- #built-by -->

<!-- gen:trained -->
- **Costruito da:** [Contadino](../units/peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Monastero](monastery.md)
- Solo schieramento imperiale o neutrale: il pulsante scompare appena costruisci questo edificio: [Albero di maggio](maypole.md) (la via pagana).
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Addestra:** [Vescovo](../units/bishop.md), [Inquisitore](../units/inquisitor.md)
- **Ricerche qui:** [Scudo di Dio](../upgrades/masonry.md), [Chirurgia](../upgrades/surgery.md), [Crociata](../upgrades/crusade.md), [Balestra](../upgrades/crossbow.md)
- **Costruirlo sblocca:** [Vescovo](../units/bishop.md), [Scriptorium](scriptorium.md), [Potenziamento a bastioni](../upgrades/technological-wall-to-celestial-wall.md), [Potenziamento: Santo capitolo](../upgrades/upgrade-holy-chapter.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Trova: vescovi](../commands/bishop-locator.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- La Crociata apre la strada alla statua dell'Arcangelo e ai primi atti di Dio.
- Una cattedrale contiene 400 punti di devozione: costruiscine altre per mettere da parte quanto serve ai grandi atti.
- Con la [Balestra](../upgrades/crossbow.md) tirano tutti gli occupanti dei tuoi forti e delle tue torri.
