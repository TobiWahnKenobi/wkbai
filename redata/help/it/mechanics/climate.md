---
title: Il clima della mappa
order: 141
translation-of: 479e6f8bd754
---

# Il clima della mappa <!-- #the-maps-climate -->

Con le [stagioni](seasons-weather.md) attivate, una mappa può avere un clima: quanto dura ogni stagione, quanto fa caldo, che tempo porta e come si alzano i fiumi. Il clima di una mappa dipende da dove si trova (la sua [latitudine](../ui/editor/latitude.md)) e da ciò che contiene. L'impostazione [Clima](../ui/frontend/skirmish/weather.md#climate) della sala può sceglierne un altro, oppure **Classico**: le quattro stagioni uguali del gioco (circa 12, 24, 11 e −3 °C) con il loro tempo, come descritto in [stagioni e tempo](seasons-weather.md).

## I climi <!-- #the-climates -->

| Clima | L'anno (primavera / estate / autunno / inverno) | Media °C | Tempo |
|---|---|---|---|
| **Temperato oceanico** (Gran Bretagna) | uguale | 9 / 16 / 10 / 4 | pioggia e nebbia tutto l'anno, pochi temporali, poca neve |
| **Continentale** | 20 / 30 / 20 / 30% | 9 / 20 / 8 / −8 | inverni freddi, asciutti e nevosi; temporali estivi; piene al disgelo di primavera |
| **Mediterraneo** | 25 / 35 / 20 / 20% | 15 / 26 / 18 / 10 | estati calde e asciutte, con ondate di caldo e siccità; inverni miti e piovosi, quasi senza neve |
| **Steppa** | 20 / 35 / 20 / 25% | 10 / 24 / 9 / −6 | asciutto; estati calde, inverni freddi e nevosi; fiumi bassi |
| **Deserto caldo** | 25 / 40 / 20 / 15% | 24 / 34 / 26 / 16 | sereno, con ondate di caldo e siccità; temporali rari e violenti; fino a 48 °C |
| **Oasi fluviale** | come il deserto | come il deserto | come il deserto, più la [piena annuale](#the-annual-flood) del fiume |
| **Monsonico** | una stagione secca (60%) e una stagione delle piogge (40%) | 27 / 28 | la stagione secca serena e calda; quella delle piogge con pioggia battente e temporali un giorno dopo l'altro |
| **Foresta pluviale tropicale** | una stagione meno piovosa (35%) e una stagione delle piogge (65%) | 27 / 26 | pioggia, temporali e nebbia tutto l'anno |
| **Subartico** | 15 / 15 / 15 / 55% | 0 / 13 / 0 / −18 | un lungo inverno di neve e bufere; un'estate breve e mite |
| **Subartico marittimo** (Islanda, Fær Øer, coste della Norvegia) | 20 / 20 / 25 / 35% | 2 / 10,5 / 5 / 0,5 | estati fresche; inverni intorno a 0 °C, con pioggia, acquaneve e neve che si alternano; nuvoloso, piovoso e ventoso tutto l'anno, con più burrasche che altrove; il tempo cambia ogni minuto o due |

**Montagne:** su una mappa molto montuosa ogni clima, tranne il monsonico e la foresta pluviale, è anche un clima di montagna: l'inverno è più lungo, ci sono 2 °C in meno, neve e nebbia sono più frequenti, e in primavera il disgelo fa salire di più i fiumi.

Più una mappa è alta sul mare, più è fredda (0,65 °C ogni 100 m); più mare contiene, più le sue stagioni sono miti e più è nebbiosa, ventosa e mutevole; le foreste portano un po' più di pioggia e nebbia, la sabbia e il deserto meno pioggia. Il subartico marittimo tiene già conto del mare nei suoi valori: il mare non lo rende né più mite né più mutevole.

**Conta anche il mare sopravento:** l'aria che arriva su una mappa ha attraversato la terra o il mare dal lato da cui soffia il [vento](seasons-weather.md#wind) dominante. Una mappa conta come mare il valore più grande tra la sua quota complessiva di mare aperto e il 60% del mare da quel lato (più una casella è vicina a quel bordo, più conta). Il mare lungo il bordo sopravento conta molto più dello stesso mare sul lato sottovento.

**Una corrente calda** al largo della costa (come la Corrente del Golfo), che una mappa può indicare nel suo `map.json` ([il formato delle mappe](../ui/editor/map-format.md)): la mappa conta come costa (almeno il 25% di mare) quando si calcola il suo clima, le sue stagioni sono più miti come se ci fosse più mare, e a nord o a sud dei 40° la primavera, l'autunno e l'inverno sono più caldi: a 60° e oltre di 1, 1,5 e 3 °C.

## Rovesci, acquaneve e burrasche <!-- #showers-sleet-and-gales -->

Tutti i climi tranne Classico hanno tre tipi di tempo propri:

- **Rovesci:** scrosci alternati a schiarite. Una parte della pioggia di ogni clima arriva come rovesci (dal 30 al 50%), quasi sempre dopo la pioggia, quando il tempo si rasserena.
- **Acquaneve:** pioggia e neve insieme, intorno a 0 °C.
- **Burrasca:** una tempesta di vento asciutta, frequente soprattutto negli autunni e negli inverni del subartico marittimo e del clima oceanico, rara in estate.

Gli effetti di ognuno sul gioco sono descritti in [stagioni e tempo](seasons-weather.md#weather).

## Quanto in fretta cambia il tempo <!-- #how-fast-the-weather-changes -->

Con un clima, ogni fase del tempo dura quanto una classica (dal 10 al 35% di una stagione, tra 45 secondi e 10 minuti) moltiplicata per il ritmo del clima in quella stagione, ma almeno 20 secondi e al massimo 30 minuti. Su una mappa con molto mare il tempo cambia fino a un quarto più in fretta. L'impostazione [Cambi del tempo](../ui/frontend/skirmish/weather.md#weather-changes) della sala modifica ancora questo valore.

| Clima | Ritmo (primavera / estate / autunno / inverno) | Vento (primavera / estate / autunno / inverno) | Fronti |
|---|---|---|---|
| **Temperato oceanico** | 0,5 / 0,6 / 0,5 / 0,45 | 1,2 / 1 / 1,25 / 1,4 | forti |
| **Continentale** | 0,9 / 1 / 1 / 2,2 | 1 / 0,85 / 0,95 / 1 | medi |
| **Mediterraneo** | 0,9 / 1,8 / 0,8 / 0,7 | 1 / 0,9 / 0,95 / 1,1 | medi |
| **Steppa** | 1 / 1,6 / 1,2 / 2 | 1,2 / 1 / 1,1 / 1,2 | deboli |
| **Deserto caldo** | 2,2 / 2,8 / 2,2 / 2 | 1 / 1 / 0,9 / 0,9 | deboli |
| **Oasi fluviale** | come il deserto | 0,8 | deboli |
| **Monsonico** | secca 1,6, piogge 1,2 | secca 0,8, piogge 1,2 | deboli |
| **Foresta pluviale tropicale** | meno piovosa 0,7, piogge 0,6 | 0,6 | deboli |
| **Subartico** | 0,8 / 0,8 / 0,8 / 1,6 | 1 / 0,9 / 1,1 / 1,1 | medi |
| **Subartico marittimo** | 0,3 / 0,35 / 0,3 / 0,25 | 1,5 / 1,25 / 1,6 / 1,8 | i più forti |

- **Ritmo** sotto 1: fasi più brevi, quindi il tempo cambia più spesso; sopra 1: fasi lunghe e stabili (il sole di un deserto, il gelo di un inverno continentale).
- **Vento:** la forza che il vento ha con ogni tipo di tempo viene moltiplicata per questo valore ([vento](seasons-weather.md#wind)); il mare aggiunge fino a un quarto.
- **Fronti:** quanto il tempo tende a procedere per fronti (sotto).

## Il tempo che procede per fronti <!-- #weather-in-fronts -->

Con un clima, il tempo che verrà dipende da quello che c'è. I tipi di tempo simili si susseguono più spesso: le nuvole vengono prima e dopo quasi tutto; pioggia, pioggia battente e rovesci si seguono a vicenda; un'ondata di caldo lascia il posto a un temporale o alla siccità; la nebbia diventa di rado una burrasca. Nell'arco di una stagione ogni tipo di tempo compare comunque con la frequenza prevista dal clima.

In più il tempo procede per **fronti**: sereno, cielo che si copre, pioggia, rovesci, di nuovo sereno, più spesso che nell'ordine inverso. Un'ondata di caldo finisce in un temporale, poi torna il sereno. Quanto il tempo segua questo schema dipende dal clima (la tabella qui sopra): al massimo nel subartico marittimo e vicino all'oceano, poco nei deserti e ai tropici. Al passaggio di un fronte il [vento](seasons-weather.md#wind) gira e soffia a raffiche. Pioggia e neve si annunciano nel cielo qualche minuto prima ([prima della pioggia](../options/graphics/sky-weather.md#clouds)).

## La stagione secca e la stagione delle piogge <!-- #the-dry-and-the-wet-season -->

Il monsonico e la foresta pluviale non hanno né primavera né inverno: il loro anno è fatto di una **stagione secca** e di una **stagione delle piogge**, e la [riga del tempo](../ui/hud/top-bar.md#weather-line) le chiama così.

## Come la mappa stabilisce il suo clima <!-- #how-the-map-sets-its-climate -->

Il file `map.json` di una mappa può indicarne il clima ([il formato delle mappe](../ui/editor/map-format.md)) o lasciare che lo calcoli il gioco (**In base a latitudine e mappa**):

- **La latitudine** dà la base: foresta pluviale vicino all'equatore, poi monsonico, deserto, mediterraneo (o steppa nell'entroterra), oceanico (o continentale nell'entroterra), e oltre i 58° nord o sud: oceanico su una costa senza neve fino a 64°, subartico marittimo su una costa più a nord o con un po' di neve, e subartico nell'entroterra o dove c'è molta neve.
- **Le caselle** decidono tra questi: molta sabbia o molto deserto danno un deserto, molta neve un clima continentale, una terra arida lontana dal mare una steppa, e una terra arida con un fiume che entra da oltre il bordo della mappa un'oasi fluviale. Nell'estremo nord è costa una mappa con almeno il 20% di mare, contando il mare sopravento (qui sopra); con una corrente calda lo è sempre.

La [sezione Clima dell'editor di mappe](../ui/editor/climate.md) mostra che cosa dice la mappa e perché.

## La piena annuale <!-- #the-annual-flood -->

In un'oasi fluviale il fiume si alza ogni anno da monte, fino a 2,5 m tra la fine dell'estate e l'autunno, qualunque sia il tempo sulla mappa, e poi cala di nuovo. Copre le terre basse lungo il fiume come fa una piena dovuta alla pioggia ([piene](seasons-weather.md#floods)). I campi che ha coperto rendono il **25% in più** per l'anno successivo. I generali IA costruiscono fuori dalle terre soggette alla piena.

## Disgelo e foreste <!-- #snowmelt-and-forests -->

- **Disgelo:** dopo un inverno nevoso i fiumi si alzano in primavera, tanto più quanta più neve c'è (soprattutto nei climi continentale, subartico e di montagna).
- **Le foreste trattengono la pioggia:** su una mappa molto boscosa le piene salgono meno e più lentamente, fino alla metà dell'altezza.

## Le mappe originali <!-- #the-original-maps -->

Le mappe originali hanno latitudini assegnate da wkbai: le province della campagna da 37° N (Samnos) a 52° N (Angland), secondo la loro posizione sulla mappa della campagna; le mappe multigiocatore da 35° N (La battaglia di Abbasid) a 62° N (Picco innevato), secondo il nome e l'aspetto. Con il Clima della sala su **Quello della mappa** hanno il clima calcolato da quella latitudine e dalle loro caselle (per lo più temperato oceanico o mediterraneo). Allo stesso modo si calcola, da latitudine e caselle, il clima delle cartelle di mappa di wkbai che non ne indicano uno nel loro `map.json` (create con l'editor di mappe o con gli strumenti per le mappe). Le altre mappe senza clima, e le partite salvate prima dell'arrivo dei climi, mantengono le stagioni classiche.

> wkbai: il gioco originale non ha né stagioni né clima. Scegli **Classico** nella sala per avere le stagioni com'erano prima dell'arrivo dei climi.
