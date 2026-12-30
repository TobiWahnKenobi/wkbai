---
title: Alta e bassa marea
order: 106
translation-of: 3d4056041a30
---

# Alta e bassa marea <!-- #ebb-and-tide -->

Con [Alta e bassa marea](../ui/frontend/skirmish/wind.md#ebb-and-tide) attiva nella sala (lo è dall'inizio), il mare aperto cala e risale due volte per giorno di gioco, allo stesso modo per ogni giocatore. L'acqua della mappa, come l'ha disegnata il suo autore, è il livello più alto che la marea raggiunge: da lì può solo scendere, quindi la terra, gli edifici e i porti sulla riva non vengono mai sommersi.

## Il giorno e il mese della marea <!-- #the-tides-day-and-month -->

- **Due alte e due basse maree per giorno di gioco.** Con il giorno di 20 minuti, l'alta marea arriva circa ogni 10 minuti. La luna sorge ogni giorno un po' più tardi, e l'alta marea ritarda con lei.
- **Marea viva e marea morta:** con la luna nuova e la luna piena l'ampiezza è massima (marea viva): dal livello dell'acqua della mappa fino all'intera escursione. Con la mezza luna è minima (marea morta): circa un terzo dell'escursione (37%), quindi anche l'alta marea resta un po' sotto il livello della mappa.
- La [riga del tempo](../ui/hud/top-bar.md#weather-line) mostra la marea, per esempio «Marea crescente, alta fra 1,5 h (marea viva)» (ore di gioco).

## Dove c'è la marea <!-- #where-the-tide-runs -->

- **Solo il mare aperto** ha la marea, cioè il mare che arriva al bordo della mappa. Laghi, fiumi e acque chiuse non ne hanno. Risalendo la foce di un fiume la marea si smorza in poche caselle, così l'acqua non forma un gradino.
- **L'escursione** (dall'alta alla bassa marea viva) è di circa 1,5 m su una costa aperta. Bassi fondali e baie ne hanno di più, fino a 3 m; un mare quasi circondato dalla terra ne ha meno, fino a un quarto di metro.
- Una mappa può stabilire le proprie escursioni e l'ora dell'alta marea, per ogni regione di mare ([il pannello Maree dell'editor](../ui/editor/tides.md)).
- La marea finisce al bordo della mappa: il mare disegnato al di là resta al livello della mappa.

## Secche e passaggi <!-- #flats-and-crossings -->

- Le unità attraversano l'acqua di mare profonda fino a 1,5 m, come un guado. Con la bassa marea emergono le secche e i banchi di sabbia davanti alla riva: le unità ci camminano sopra, e i loro percorsi vi passano quando è più breve.
- Con l'alta marea le secche tornano mare. Mentre la marea sale, i percorsi evitano le secche; mentre scende, vi passano.

## Tagliati fuori dalla marea <!-- #cut-off-by-the-flood -->

Un'unità ancora sulle secche quando l'acqua risale oltre 1 m (0,5 m per i non morti) si trova nell'acqua profonda. Perde il 5% dei punti vita al secondo (i non morti il 10%; le macchine d'assedio affondano) e nuota verso la terra più vicina su cui può stare, come in una [piena](seasons-weather.md). Riporta a riva le tue unità prima che la marea cambi.

## Barche in secca <!-- #boats-aground -->

Una barca ha bisogno di 0,8 m d'acqua. Dove la marea calante ne lascia meno, si arena: non può muoversi finché l'acqua non torna (a 0,9 m), e nel frattempo è un bersaglio facile. I percorsi delle barche evitano l'acqua troppo bassa. Un porto in acque basse può restare irraggiungibile per un po' con la bassa marea ([navi](naval.md)).

## I generali IA <!-- #the-ai-generals -->

L'IA conosce la marea: ritira le unità dalle secche prima che l'acqua torni, rimanda un attacco attraverso le secche fino al riflusso (al massimo 4 minuti) e sbarca le truppe solo dove l'acqua resterà abbastanza profonda.

## Che aspetto ha <!-- #how-it-looks -->

- La superficie del mare si abbassa con la marea, e affiorano il fondale e le secche.
- Il terreno lasciato dall'acqua è scuro e bagnato, con pozze negli avvallamenti e un riflesso di cielo e di sole; la fascia appena sopra l'acqua che cala è la più bagnata.
- Quando c'è la neve, arriva fino all'acqua, a qualunque altezza sia la marea: le secche lasciate dal riflusso sono bianche come la terra, non scure.

> wkbai: il gioco originale non ha maree. Con Alta e bassa marea disattivata, o su una mappa senza mare aperto, il mare resta al livello della mappa. Salvataggi e registrazioni conservano le impostazioni della marea; il livello dipende dall'orologio della partita, quindi ogni computer vede la stessa marea.
