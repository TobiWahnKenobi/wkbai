---
title: Costruire
order: 10
translation-of: de00c4b31f3e
---

# Costruire

<!-- gen:icon -->
![Costruire](game:interface/icons/sic_build_civic.tga)
<!-- /gen:icon -->

## Ruolo <!-- #role -->

Costruire è il lavoro che innalza un edificio dalle sue fondamenta. In wkbai non premi un pulsante chiamato Costruire: il menu di costruzione dell'unità mostra un pulsante per ogni edificio che sa costruire. Scegline uno, collocalo ([collocare gli edifici](../controls/building-placement.md)), e i costruttori selezionati ci vanno e si mettono al lavoro.

## Funzionamento <!-- #how-it-works -->

- **Chi costruisce cosa:** i [contadini](../units/peasant.md) costruiscono gli edifici della tua città. Lo [zappatore](../units/sapper.md) è l'unico che può costruire i cantieri delle macchine d'assedio e le [mine esplosive](../buildings/explosive-mine.md); la [somma sacerdotessa](../units/high-priestess.md) è l'unica che può erigere il [cerchio di pietre](../buildings/henge.md).
- **Portata:** un costruttore lavora fino a 6,5 m dal cantiere.
- **Avanzamento:** ogni colpo nell'animazione di lavoro del costruttore aggiunge la stessa quota della solidità dell'edificio. La quota dipende dal tempo di costruzione, quindi gli edifici grandi richiedono molti più colpi di quelli piccoli (una [cattedrale](../buildings/cathedral-stone.md) richiede dieci volte il lavoro di un [porto](../buildings/dock-wood.md)).
- **Più costruttori:** i loro colpi semplicemente si sommano. In due finiscono due volte più in fretta, in tre tre volte; non c'è un massimo.
- **Costo:** il prezzo si paga quando collochi le fondamenta. Costruire non costa altro.
- **Danni durante la costruzione:** se il cantiere è stato colpito mentre cresceva, alla fine dei lavori gli manca ancora parte della solidità. A quel punto conta come edificio danneggiato e i costruttori passano a [Riparare](repair.md), che consuma risorse.
- **A lavori finiti:** l'impalcatura diventa l'edificio finito e tutti i costruttori si fermano. Poi ognuno passa alle fondamenta incompiute più vicine entro 50 m; chi costruisce mura passa al pezzo di muro successivo ([Costruire un muro](build-wall.md)).
- **Limiti:** un'unità [posseduta](possess.md) non può costruire.

> **wkbai.** I dati di gioco hanno anche un semplice pulsante «Costruire»; il pannello degli ordini di wkbai lo tralascia e mostra solo i pulsanti «Costruire <edificio>».

## Disponibile in <!-- #offered-by -->

<!-- gen:trained -->
- **Disponibile in:** [Contadino](../units/peasant.md), [Osservatorio](../buildings/observatory.md), [Somma sacerdotessa](../units/high-priestess.md), [Zappatore](../units/sapper.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Niente: è disponibile ogni volta che lo è l'unità o l'edificio.
<!-- /gen:needs -->

