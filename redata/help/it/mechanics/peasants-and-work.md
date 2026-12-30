---
title: I contadini e il loro lavoro
order: 20
translation-of: 945875f645de
---

# I contadini e il loro lavoro <!-- #peasants-and-their-work -->

I [contadini](../units/peasant.md) fanno tutto il lavoro della tua città. Un contadino costa 50 cibo e non mangia nulla, quindi l'unico limite al loro numero è il tuo limite di popolazione.

## Assegnare il lavoro <!-- #giving-work -->

Seleziona dei contadini e fai clic destro su ciò a cui devono lavorare. Il cursore mostra il compito:

| Clic destro su | Compito | Che cosa fanno |
|---|---|---|
| una fattoria | [Coltivare](../commands/farm.md) | lavorano il campo e portano a casa il cibo |
| un albero | [Raccogliere materiali](../commands/chop-tree.md) | tagliano la legna, poi passano al prossimo albero vicino |
| un affioramento di pietra | [Estrarre pietra](../commands/mine.md) | estraggono pietra (ogni pietra = 2 materiali) |
| un giacimento d'oro | [Estrarre oro](../commands/mine-gold.md) | estraggono oro |
| una bottega | [Commerciare alla bottega](../commands/shop.md) | trasformano i materiali in oro ([risorse](resources.md#gold)) |
| delle fondamenta | [Costruire](../commands/build.md) | innalzano l'edificio |
| un edificio danneggiato | [Riparare](../commands/repair.md) | lo riparano, spendendo risorse |
| un edificio in fiamme | [Spegnere l'incendio](../commands/extinguish.md) | spengono il fuoco |
| un sacco | [Raccogliere il sacco di risorse](../commands/peasant-pick-up-sack.md) | portano a casa il contenuto |

- **Un coltivatore per fattoria.** Un secondo contadino mandato in una fattoria occupata ne cerca una libera.
- **Dopo aver costruito**, un contadino passa alle prossime fondamenta non finite entro 50 m; chi ha costruito una segheria va a tagliare l'albero più vicino.
- **I nuovi contadini** vanno al punto di raccolta dell'edificio. Se metti il punto di raccolta su un albero, una fattoria o una miniera, si mettono subito al lavoro lì.
- **I contadini inattivi** stanno fermi a sonnecchiare. Il loro numero e un pulsante che li seleziona si trovano nel pannello delle attività dei contadini, sopra la minimappa ([attività dei contadini](../ui/hud/peasant-activity.md)).

## Quanto sono veloci <!-- #how-fast-they-work -->

- Ogni colpo d'ascia, di piccone o di zappa aggiunge 1 al carico (per un coltivatore da 0,5 a 1,5 secondo il terreno della fattoria; vedi [fattorie e terreno](resources.md#farms-and-the-ground)).
- Il carico è pieno a **10**. Il contadino va allora a consegnare e poi torna. Il guadagno maggiore viene da un tragitto breve: costruisci un [villaggio](../buildings/village-wood.md) vicino al lavoro, o un [magazzino](../buildings/warehouse-stone.md).
- Un [mulino a vento](../buildings/windmill.md) o una [segheria](../buildings/sawmill.md) entro 40 m dalla strada di casa raddoppia il carico di un coltivatore o di un taglialegna (×2,5 dopo la ricerca avanzata).

## Chiesa e albero di maggio <!-- #church-and-maypole -->

Ogni settima consegna è giorno di riposo. Sulla via del ritorno il contadino visita un luogo di culto tuo o di un alleato entro 50 m, se ce n'è uno:

- **[Chiesa](../buildings/church-stone.md):** prega, e poi porta **12** invece di 10. Più si prega in una chiesa ([Pregare](../commands/pray-at-church.md)), più cresce la sua devozione, e possono aggiungersi fino a 3 unità di carico.
- **[Albero di maggio](../buildings/maypole.md):** balla, e poi coltiva a un ritmo **1,5 volte** maggiore, ma porta i soliti 10.

Il bonus dura fino al giorno di riposo seguente, quando una nuova visita lo rinnova; un contadino che allora non trova un luogo di culto torna ai valori normali. Conta l'ultima visita: chi prega dopo aver ballato perde il bonus del ballo, e viceversa.

## Pericolo <!-- #danger -->

- **Panico.** Un contadino colpito mentre non combatte corre a circa 15 m dall'aggressore e torna al lavoro dopo circa 5 secondi.
- **Difendersi.** I contadini possono attaccare, ma debolmente (5 danni a colpo, 80 punti vita).
- **Milizia.** [Arruolare contadini nella milizia](../commands/convert-to-militia.md) trasforma i contadini in [miliziani](../units/militia.md) per un combattimento, e dopo possono tornare come prima. Una residenza può chiamare alle armi tutti i tuoi contadini in una volta ([Arruolare tutti i contadini nella milizia](../commands/conscript-all-peasants.md)).
- **Riparo.** I contadini possono [presidiare](../commands/garrison.md) il tuo maniero, mastio, castello o palazzo (50 posti).

![Contadini che coltivano, tagliano legna e trasportano, con il pannello delle attività dei contadini aperto](shot:mech-peasants-at-work)

> **wkbai.** Con il giorno e la notte o le stagioni di wkbai attivi, i contadini possono dormire al chiuso di notte e i coltivatori passare l'inverno al riparo: vedi [i contadini di notte e d'inverno](peasant-lodging.md).
