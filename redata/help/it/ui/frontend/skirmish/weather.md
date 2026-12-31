---
title: Scheda Stagioni e tempo
order: 30
translation-of: 80b6e5be6239
---

# Scheda Stagioni e tempo <!-- #seasons--weather-tab -->

Propria di wkbai: un giorno che passa, stagioni che cambiano e un tempo che conta. All'inizio è tutto disattivato, quindi una partita si gioca come nell'originale finché non lo attivi. La metà sinistra regola il giorno e le stagioni, la destra il tempo di ogni stagione.

![La scheda Stagioni e tempo con entrambi attivati](shot:frontend-skirmish-weather)

## Giorno e notte <!-- #day-and-night -->

Attivato: il sole attraversa il cielo e le ombre lo seguono; di notte è buio. Di notte il raggio visivo si accorcia e la nebbia di guerra si avvicina, tranne vicino a edifici illuminati e fuochi. Le impostazioni qui sotto compaiono quando è attivato.

## Giorno (min) <!-- #day-min -->

Quanto durano un giorno e una notte interi, in minuti di gioco: da 2 a 240, all'inizio 20.

## Ora di inizio <!-- #start-hour -->

L'ora in cui comincia la partita, da 0 a 23; all'inizio le 8 del mattino. L'orologio aspetta che la mappa sia caricata sullo schermo di tutti i giocatori, quindi un caricamento lungo non ti ruba la mattinata.

## Luna <!-- #moon -->

La fase della luna, che stabilisce quanto sono chiare le notti, quanto lontano vedono le unità al buio ([vista notturna](../../../mechanics/day-night.md#night-sight)) e quanto sono nette le ombre al chiaro di luna. **Naturale** (all'inizio) comincia con la luna com'era nell'anno 1000 il primo giorno della stagione iniziale e la fa crescere e calare giorno per giorno; le altre otto scelte (da Luna nuova a Falce calante) mantengono una sola fase per tutta la partita. Un clic passa alla scelta successiva.

## Stagioni e tempo <!-- #seasons-and-weather -->

Attivato: l'anno passa per primavera, estate, autunno e inverno, con le loro temperature e il loro tempo: pioggia, tempeste, nebbia, neve, ondate di caldo e siccità. Il tempo ha effetti sulla partita:

- Le unità all'aperto soffrono il freddo (marciare sotto la neve è peggio) e nella grande calura possono morire di sete. Sono al sicuro nei villaggi e nelle residenze loro o dei loro alleati.
- Nebbia, pioggia e neve accorciano la vista di tutti, di giorno e di notte.
- Il terreno bagnato e quello innevato rallentano le unità.
- I fulmini colpiscono le unità e incendiano gli edifici. La pioggia spegne gli edifici in fiamme, e la neve sul tetto rallenta l'incendio.
- I fiumi si ingrossano in primavera e gelano sotto zero in inverno; le piene danneggiano gli edifici e fanno annegare le unità nell'acqua profonda.

Vedi [stagioni e tempo](help:mechanic/seasons-weather) per le regole. Il vento ha una scheda tutta sua ([Vento e maree](wind.md)).

## Stagione (min) <!-- #season-min -->

Quanto dura ogni stagione, in minuti: fino a 600, all'inizio 30. Se «Giorno e notte» è attivato, una stagione dura almeno un giorno.

## Prima stagione <!-- #first-season -->

La stagione in cui comincia la partita: **Primavera** (all'inizio), **Estate**, **Autunno** o **Inverno**.

## Temperatura <!-- #temperature -->

La scala in cui sono indicate le temperature durante la partita: **Celsius** (all'inizio), **Fahrenheit** o **Kelvin**.

## Cambi del tempo <!-- #weather-changes -->

Quanto spesso cambia il tempo:

- **Frequente:** un tempo nuovo ogni 1-4 minuti.
- **Normale:** ogni 3-10 minuti.
- **Raro:** ogni 8-20 minuti.
- **Casuale** (all'inizio): ogni fase dura dal 10 al 35% di una stagione, fra 45 secondi e 10 minuti.
- **Personalizzato:** stabilisci tu il tempo minimo e massimo fra un cambio e l'altro, **Min (min)** e **Max (min)**, da 1 a 120 minuti ciascuno (all'inizio 3 e 10). Il minimo non può superare il massimo. Con «Personalizzato» scegli anche quali tipi di tempo sono possibili (vedi sotto).

Con un [clima](#climate) diverso da «Classico», è il clima a dettare il ritmo ([quanto in fretta cambia il tempo](../../../mechanics/climate.md#how-fast-the-weather-changes)) e questa impostazione lo modifica: **Frequente** riduce la durata di ogni fase a 0,4 volte, **Raro** la raddoppia, **Normale** e **Casuale** mantengono il ritmo del clima. **Personalizzato** mantiene i suoi minuti.

## Tempo possibile <!-- #weather-that-may-come -->

Solo con «Personalizzato»: un interruttore per ognuno dei dieci tipi di tempo (Sereno, Nuvoloso, Pioggia, Pioggia battente, Temporale, Nebbia, Neve, Bufera di neve, Ondata di caldo, Siccità). I tipi propri dei climi rientrano in questi: Rovesci in Pioggia, Acquaneve in Neve, Burrasca in Temporale. Il quando lo decidono sempre le stagioni: la neve solo in inverno, le ondate di caldo solo in estate, e così via. Una stagione in cui non è possibile nessuno dei tipi scelti resta serena, e la scheda indica quale.

## Nuvole <!-- #clouds -->

Con le stagioni disattivate: le nuvole nel cielo, che restano come le hai scelte per tutta la partita. **In base alla nuvolosità** (all'inizio) mostra nuvole di bel tempo sulla parte di cielo indicata da **Nuvolosità**; le altre scelte mostrano il cielo di un certo tempo (Sereno, Nuvoloso, Pioggia e così via). Riguarda solo l'aspetto del cielo; pioggia e neve, con i loro effetti, arrivano solo con le stagioni.

## Nuvolosità <!-- #cover -->

Con «Nuvole» su «In base alla nuvolosità»: quanta parte del cielo è coperta, da 0 a 100%, all'inizio 45%.

## Clima <!-- #climate -->

Con le stagioni attivate. Il clima che le stagioni seguono: durata, temperature e tempo ([il clima della mappa](../../../mechanics/climate.md)). Un clic passa alla scelta successiva.

- **Quello della mappa** (all'inizio): il clima indicato dalla mappa; per una mappa originale, o per una cartella di mappa di wkbai senza clima, quello ricavato dalla latitudine e dalle caselle; qualsiasi altra mappa senza clima usa «Classico».
- **In base a latitudine e mappa:** ricavato dalla latitudine e dalle caselle della mappa, su qualsiasi mappa.
- **Classico (quello del gioco):** quattro stagioni uguali e il tempo descritto in questa pagina.
- **Temperato oceanico**, **Continentale**, **Mediterraneo**, **Steppa**, **Deserto caldo**, **Oasi fluviale (piena annuale)**, **Monsonico (secco e piovoso)**, **Foresta pluviale tropicale**, **Subartico**, **Subartico marittimo:** quel clima, su qualsiasi mappa.

## Latitudine <!-- #latitude -->

Con le stagioni attivate. Quanto a nord o a sud si trova la mappa: ne dipendono il percorso del sole, la durata dei giorni e, se il clima viene ricavato, anche il clima. **Quella della mappa** (all'inizio): la latitudine propria della mappa ([Sole e latitudine](../../editor/latitude.md)). **−** e **+** ne impostano una da 75 S a 75 N, a passi di 1 grado, o di 10 tenendo premuto Maiusc; sotto 75 S si torna a quella della mappa.

## Il tempo di ogni stagione <!-- #each-seasons-weather -->

Con le stagioni attivate, un pulsante per ogni stagione: quanto è inclemente il suo tempo.

- **Mite:** stagioni più dolci, tempeste rare.
- **Normale.**
- **Inclemente:** inverni più freddi, estati più calde, più tempeste, piene e siccità.
- **Casuale** (all'inizio): sorteggiato di nuovo ogni anno.

Sotto ogni stagione la scheda elenca che cosa porta: l'inverno neve, bufere e gelo; la primavera pioggia, tempeste e fiumi in piena; l'estate ondate di caldo, siccità e temporali; l'autunno pioggia, pioggia battente e nebbia. Con un clima, le stagioni portano invece il tempo di quel clima.

## I contadini dormono di notte <!-- #peasants-sleep-at-night -->

Con «Giorno e notte» attivato; attivato all'inizio. Di notte i contadini tornano nelle loro case, nei villaggi, nei manieri e nei castelli, e la mattina escono di nuovo. Un nemico vicino a un edificio sveglia chi ci dorme, ma nessuno lavora prima dell'alba ([i contadini di notte](../../../mechanics/peasant-lodging.md#woken-by-the-enemy)).

## I contadini svernano al chiuso <!-- #farmers-winter-indoors -->

Con le stagioni attivate; attivato all'inizio. Chi lavora i campi passa l'inverno al chiuso, quando non cresce nulla.

## Correnti dei fiumi <!-- #river-currents -->

Con le stagioni attivate; attivato all'inizio. L'acqua in movimento trascina a valle le unità che ci sono dentro e, dove è profonda o veloce, le ferisce. Loro nuotano verso la riva. Pioggia e piene rendono l'acqua più veloce. Vedi [acqua, correnti e nuoto](help:mechanic/river-currents).

## Tipi di nebbia <!-- #kinds-of-fog -->

Accanto all'interruttore «Stagioni e tempo», con le stagioni attivate; disattivato all'inizio. Disattivato: c'è un solo tipo di nebbia, quella del tempo, sempre ugualmente fitta e uguale su tutta la mappa. Attivato: la nebbia del tempo va dalla foschia leggera alla nebbia fitta, e si aggiungono tre nebbie che coprono solo certi luoghi: la nebbia mattutina nelle valli, la nebbia marina sulle coste e le nuvole in cima alle colline. Dove si trovano, accorciano la vista. La nebbia mattutina richiede che sia attivato anche «Giorno e notte». Le tre arrivano anche se «Nebbia» è disattivata in [Tempo possibile](#weather-that-may-come), che riguarda solo la nebbia del tempo. Nel multigiocatore la scelta dell'ospitante vale per tutti. Vedi [i tipi di nebbia](../../../mechanics/seasons-weather.md#the-kinds-of-fog).

## Modalità trucchi <!-- #cheat-mode -->

Solo nella schermaglia, mai nel multigiocatore; disattivata all'inizio. Attivata: in partita **F9** apre un pannello per impostare a piacere l'ora del giorno, la stagione e il tempo. Attiva anche gli altri [tasti dei trucchi](help:key/serverWindow).

> wkbai: niente di tutto questo esiste nel gioco originale, dove la luce e il tempo non cambiano mai. Se qui è tutto disattivato, wkbai si gioca come l'originale.
