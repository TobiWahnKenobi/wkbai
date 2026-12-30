---
title: Stagioni e tempo
order: 140
translation-of: 531e121ee4e1
---

# Stagioni e tempo <!-- #seasons-and-weather -->

> **wkbai.** Stagioni, temperatura e tempo sono propri di wkbai; il gioco originale non ne ha. Sono disattivati finché non li attivi nella scheda *Stagioni e tempo* della sala ([la scheda del tempo](../ui/frontend/skirmish/weather.md)). Quando sono disattivati, una partita si svolge esattamente come nell'originale. La campagna non li ha mai. La durata delle stagioni, le temperature e il tempo descritti qui sotto sono quelli **classici**; il [clima](climate.md) di una mappa li cambia.

## L'anno <!-- #the-year -->

- **Durata della stagione:** si imposta nella sala (30 minuti per impostazione predefinita). Se sono attivi anche il giorno e la notte, una stagione dura almeno un giorno.
- **Stagione iniziale:** primavera, estate, autunno o inverno.
- **Rigore di ogni stagione:** mite, normale, inclemente o casuale (scelto di nuovo ogni anno; è l'impostazione predefinita).
- **La temperatura** segue la stagione (classico: circa 12 °C a metà primavera, 24 °C in estate, 11 °C in autunno, −3 °C in inverno), oscilla durante il giorno e risente del tempo. Il rigore accentua gli estremi: un inverno inclemente ha una media di circa −9 °C, l'ondata di caldo di un'estate inclemente arriva a 40 °C. L'interfaccia la mostra in °C, °F o K, a tua scelta.

## Tempo <!-- #weather -->

Ogni stagione ha la sua combinazione (classica; un [clima](climate.md) ha la propria): primavera in parti uguali serena, nuvolosa e piovosa, con qualche temporale e un po' di nebbia; estate per lo più serena, con temporali, ondate di caldo e siccità; autunno con nuvole, pioggia e nebbia, e spesso pioggia battente; inverno per lo più nevoso, con nuvole, nebbia e qualche bufera di neve. Le stagioni inclementi portano più spesso il maltempo (pioggia battente, temporali, bufere di neve, ondate di caldo, siccità e burrasche), quelle miti meno.

- **Pioggia o neve** dipende dalla temperatura: neve sotto circa 0,5 °C, pioggia sopra 2,5 °C, acquaneve nel mezzo. Con un clima è il tempo stesso a cambiare con la temperatura, anche a metà di un periodo: pioggia sopra circa 2 °C, **Acquaneve** tra 0 e 2 °C, **Neve** a 0 °C e sotto; allo stesso modo la pioggia battente diventa acquaneve o bufera di neve, e sotto 0 °C i rovesci cadono come neve. Ciò che sta cadendo resiste per mezzo grado in più, così la pioggia non passa di continuo ad acquaneve e viceversa.
- **Ogni quanto cambia** (*Cambi del tempo* nella sala): frequente (da 1 a 4 minuti), normale (da 3 a 10), raro (da 8 a 20), casuale (una parte della stagione; è l'impostazione predefinita) o personalizzato, con tempi scelti da te e i tipi di tempo ammessi. Una stagione che non ha nessuno dei tipi ammessi resta serena. Un clima ha un ritmo suo: il subartico marittimo cambia ogni minuto o due, un deserto mantiene a lungo lo stesso tempo ([quanto in fretta cambia il tempo](climate.md#how-fast-the-weather-changes)), e il tempo procede per fronti: sereno, nuvole, pioggia, rovesci, di nuovo sereno ([tempo a fronti](climate.md#weather-in-fronts)).
- **Il terreno** reagisce: si bagna con la pioggia e si asciuga con il sole e il caldo; la neve si posa sotto 1 °C e sopra si scioglie; l'acqua gela sotto 0 °C; gli alberi seguono le stagioni, con le latifoglie spoglie d'inverno e gli abeti sotto la neve; fiumi e laghi salgono con la pioggia (fino a 1,5 m con la pioggia battente) e calano con il caldo e la siccità.

I [climi](climate.md#showers-sleet-and-gales) hanno altri tre tipi di tempo, che la barra superiore chiama **Rovesci**, **Acquaneve** e **Burrasca**. Il classico non li ha mai.

- **Rovesci** (con schiarite): arriva un rovescio ogni minuto o due, con sole e nuvole sparse nel mezzo. Bagna il terreno e spegne gli incendi finché piove, e fa salire i fiumi meno della pioggia (circa 0,3 m contro 0,5 m). Il vento è fresco e a raffiche (circa 8 m/s).
- **Acquaneve:** pioggia e neve insieme, intorno a 0 °C. Metà cade come pioggia e bagna il terreno, metà come neve, che si posa sotto 1 °C. Le unità sentono di più il freddo, come nella neve e sul terreno bagnato. Fa salire i fiumi quanto i rovesci; il vento è una brezza pungente (circa 7 m/s).
- **Burrasca:** una tempesta di vento asciutta sotto nuvole lacere che corrono: circa 19 m/s, il vento più forte di tutti (quello di una bufera di neve è di 17). Niente pioggia né fulmini, ma un aspro [freddo da vento](#wind); le barche corrono veloci con il vento in poppa e le onde del mare sono alte. Conta come maltempo: le stagioni inclementi la portano più spesso.

## Effetti sulla partita <!-- #effects-on-play -->

- **Marcia lenta.** Il terreno bagnato e innevato rallenta chiunque vada a piedi o a cavallo, fino a 0,55 della velocità nella neve alta. Le barche non vengono rallentate.
- **Freddo.** Sotto circa 2 °C (il freddo si sente di più in una bufera di neve, nella neve, sul terreno bagnato o nel [vento](#wind)) le unità si raffreddano, più in fretta se sono in marcia. Una volta congelate perdono punti vita: lentamente a −8 °C, più in fretta se fa più freddo (a −12 °C muoiono in circa due minuti).
- **Caldo.** Sopra 30 °C (33 °C in una siccità) le unità soffrono allo stesso modo, e perdono punti vita sopra circa 34 °C.
- **Riparo** dal freddo e dal caldo: entro 45 m da un maniero, mastio, castello, palazzo o villaggio terminato, tuo o di un alleato, oppure dentro un edificio. Carretti, macchine d'assedio, barche ed elementali non risentono del tempo.
- **Il raggio visivo** è più corto con nebbia, pioggia e neve, di giorno e di notte ([vedi sotto](#sight-in-bad-weather)).

### Il raggio visivo con il maltempo <!-- #sight-in-bad-weather -->

Il maltempo accorcia il raggio visivo di ogni giocatore, IA compresa, e con esso la parte illuminata della nebbia di guerra. Di giorno, quando il tempo si è stabilito del tutto, un'unità vede all'incirca questa parte del suo raggio abituale:

| Tempo | Raggio visivo di giorno |
|---|---|
| Sereno, nuvoloso, ondata di caldo, siccità, burrasca | intero |
| Pioggia, un rovescio | 0,9 |
| Temporale, acquaneve | 0,8 |
| Pioggia battente, neve | 0,75 |
| Nebbia | 0,6 (da 0,85 a 0,25 con i [tipi di nebbia](#the-kinds-of-fog)) |
| Bufera di neve | 0,5 |

- **Di notte** si aggiunge il buio, fino a un minimo di 0,3, o di 0,25 nella nebbia con i [tipi di nebbia](#the-kinds-of-fog) attivi ([raggio visivo notturno](day-night.md#night-sight)).
- **Vicino a edifici e fuochi** non si perde nulla: ciò che si trova entro 20 m da un edificio terminato, o entro 40 m da uno in fiamme, si vede all'intero raggio.
- **La gittata** resta com'è, ma un arciere tira solo a ciò che vede.

### Nebbia <!-- #fog -->

- **Il raggio visivo** scende a circa 0,6 di giorno (vedi la tabella sopra). È il suo effetto principale: un esercito può avvicinarsi molto di più prima di essere visto.
- **Il vento** cala quasi del tutto, a circa 1 m/s, quando nella sala è impostato in base al tempo: aiuta e ostacola poco le barche, e il freddo da vento quasi non esiste.
- **Gli incendi boschivi** si propagano a circa metà velocità nell'aria umida, e ancora più lentamente senza vento. La nebbia non li spegne.
- **Temperatura:** circa 1 °C in meno nelle stagioni classiche, e tra giorno e notte c'è meno differenza.
- **Non** rallenta, ferisce né congela nessuno. (La nebbia gelida del vescovo sì: [Infliggere il Fimbulvetr](../commands/inflict-fimblewinter.md).)
- **Come arriva:** si infittisce e si dirada in circa mezzo minuto ed è sempre ugualmente densa (a meno che nella sala non siano attivi i [tipi di nebbia](#the-kinds-of-fog)). È più fitta nelle zone basse e si assottiglia salendo. È più comune in autunno e in inverno e, con un clima, vicino al mare, nei boschi e in montagna.

### I tipi di nebbia <!-- #the-kinds-of-fog -->

L'opzione [Tipi di nebbia](../ui/frontend/skirmish/weather.md#kinds-of-fog) della sala, disattivata all'inizio, rende variabile il tempo nebbioso e aggiunge tre nebbie che si trovano solo in certi luoghi:

- **Il tempo nebbioso** porta ogni volta una nebbia diversa: dalla foschia, che lascia circa 0,85 del raggio visivo di un'unità di giorno, alla nebbia fitta, che ne lascia solo 0,25. Quella d'autunno è la più densa, quella d'estate la più sottile, e un clima ha la propria. Arriva meno spesso che con l'opzione disattivata, perché si aggiungono le altre nebbie.
- **La nebbia mattutina** si stende nelle valli, negli avvallamenti e vicino all'acqua dopo una notte calma, serena o nuvolosa. Si raccoglie da circa tre ore prima dell'alba, è più fitta al sorgere del sole e sparisce circa tre ore dopo. È più frequente in autunno. Richiede il giorno e la notte attivi.
- **La nebbia marina** arriva sulla costa con un vento leggero dal mare aperto, fino a circa 350 m nell'entroterra, per lo più in primavera e in estate. Il sole di mezzogiorno la dirada e la respinge verso la riva; un vento forte o la pioggia la fanno sparire.
- **Le nubi sulle colline** coprono le cime di una mappa che ne ha di alte, con pioggia, neve e tempo umido. Più forte è la pioggia, più sono basse.

**Il raggio visivo** è più corto per un'unità immersa in una di queste nebbie, e verso ciò che vi si trova: di giorno scende a 0,6 o 0,65 in una nebbia di media intensità, a 0,4 in una forte e a 0,25 nella più fitta, che è anche il minimo quando si aggiungono notte, pioggia e neve. Conta la più fitta delle due: la nebbia intorno a chi guarda o quella intorno a chi è guardato. Un banco che si trova solo nel mezzo non conta. Un esploratore su una collina limpida vede quindi lontano sul terreno aperto, ma non dentro una valle nebbiosa, e un esercito nella nebbia viene visto tardi e vede poco a sua volta. Ciò che è vicino a edifici terminati e a fuochi si vede all'intero raggio, come di notte. Il raggio visivo dell'IA è ridotto allo stesso modo.

Queste tre nebbie cambiano solo il raggio visivo: vento, temperatura e incendi boschivi dipendono dal tempo. La [riga del tempo](../ui/hud/top-bar.md#weather-line) le nomina, per esempio «Sereno, nebbia mattutina», quando sono in qualche punto della mappa, non solo dove stai guardando.

La [nebbia in lontananza](../options/graphics/view-fog.md) e la [foschia del tempo](../options/graphics/shadows-light.md#weather-haze-air-fog) delle opzioni grafiche sono solo disegnate: non cambiano nulla di ciò che un'unità vede.

### I campi d'inverno <!-- #fields-in-winter -->

- **I campi restano a maggese.** I coltivatori lavorano ma non portano nulla per tutto l'inverno.
- **Il sostentamento** per coltivatore è ridotto: a metà in un inverno mite, a un quarto in uno normale, a zero in uno inclemente ([sostentamento](population-and-food.md#the-food-support)). Il tuo esercito mangia allora dalle scorte.
- **I coltivatori possono svernare al chiuso**, e intanto danno un piccolo bonus a legna e oro ([i contadini di notte e d'inverno](peasant-lodging.md#winter)).

### Temporali <!-- #thunderstorms -->

Un fulmine cade ogni 5-20 secondi (meno spesso se la stagione è mite, più spesso se è inclemente). Può cadere ovunque sulla mappa, sul mare aperto un terzo più spesso che sulla terra. Lo prende ciò che è abbastanza vicino: un albero, una casa o una torre, un tratto di muro o un'unità. Più una cosa è alta, da più lontano lo attira: una torre quindi più di un uomo, e un bosco più di un albero isolato. Altrimenti colpisce il terreno o il mare. Un edificio colpito perde il 6% della sua solidità e prende fuoco; un'unità colpita perde 400 punti vita, e chi si trova entro 12 m resta ferito; un albero colpito si carbonizza e incendia il terreno ai suoi piedi, un fuoco che si propaga come ogni altro ([incendi boschivi](#wildfires)); sotto la pioggia del temporale si consuma prima e si propaga poco. La pioggia del temporale combatte poi l'incendio ([vedi sotto](#rain-and-snow-on-burning-buildings)).

Ogni fulmine si vede come una saetta frastagliata che esce dalla base della nube temporalesca e scende fino al punto colpito. Quasi tutti si ramificano, con qualche ramo più sottile che si protende nell'aria verso il basso e di lato; uno su quattro scende in un unico canale. Un fulmine guizza da una a tre volte lungo lo stesso canale. Il suo lampo bianco-azzurro illumina la terra, gli edifici, la foschia, la pioggia e l'acqua, molto più di notte che di giorno, e la nube si accende dall'interno, fin su nella sua torre. Tra un fulmine e l'altro le nubi temporalesche intorno lampeggiano dall'interno senza saetta, ogni 3-11 secondi; circa un terzo di questi lampi è seguito da un brontolio lontano. Sono solo per gli occhi e per le orecchie e non colpiscono nulla. Il tuono segue il fulmine alla velocità del suono ([Ambiente](../options/ambience.md#thunder)).

### Piene <!-- #floods -->

La pioggia battente fa salire fiumi e laghi. I terreni bassi vicino all'acqua (entro 50 m e a meno di 4 m sopra di essa) possono allagarsi:
- gli edifici che si trovano nella piena perdono lentamente solidità, tanto più quanto più l'acqua è profonda (fino a 2 m);
- le unità in più di 1 m d'acqua di piena annegano, perdendo il 5% dei punti vita al secondo.

Con le [correnti dei fiumi](water-and-currents.md) attive, l'acqua di piena trascina anche via le unità e le ferisce dove è meno profonda.

Sulle mappe di serie le città si trovano al di sopra delle piene, che contano soprattutto sulle rive e sulle mappe personalizzate. Un [clima](climate.md#snowmelt-and-forests) aggiunge lo scioglimento delle nevi in primavera, la piena annuale dell'oasi fluviale e i boschi che frenano le piene.

### Ghiaccio <!-- #ice -->

Con un gelo intenso fiumi e laghi ghiacciano. Quando il ghiaccio è spesso, le unità di terra possono attraversare a piedi acqua di qualsiasi profondità e le barche restano bloccate. Quando si scioglie, chi è ancora sopra l'acqua profonda sprofonda e annega in fretta.

### Rompere il ghiaccio <!-- #breaking-the-ice -->

> **wkbai.** Attivo per impostazione predefinita in una schermaglia con le stagioni; nella sala non c'è un'opzione per disattivarlo.

I colpi d'artiglieria che cadono sul ghiaccio, o che colpiscono un'unità che vi sta sopra, vi aprono un buco. Il suo raggio, dal centro al bordo: la palla di un [trabucco](../units/trebuchet.md) 5,5 m (circa 11 m di larghezza), quella di una [bombarda](../units/bombard.md) 4 m, quella di un [mangano](../units/mangonel.md) 3,5 m (anche quella di una caracca), il razzo di un [lanciarazzi](../units/rocket-launcher.md) 2,5 m. Frecce, proiettili, giavellotti e palle di fuoco non rompono nulla, e nemmeno un colpo che va a segno a più di 4 m sopra il ghiaccio (un'unità su una torre).

- **Cadere dentro:** ogni unità che nel buco si trova sopra acqua profonda (più di 1,5 m) cade e perde subito un decimo della sua salute, poi il 6% al secondo finché resta nell'acqua gelida (i non morti il 12%). Le macchine da guerra perdono il 25% al secondo e affondano. Dove in un buco l'acqua è bassa, le unità la guadano soltanto.
- **Uscire a nuoto:** un'unità che sa nuotare nuota a metà della sua velocità verso il ghiaccio o la riva più vicina su cui può stare. Le unità che non sanno nuotare annegano dove sono, e le creature enormi non sanno uscire a nuoto. I membri di una formazione vengono feriti ma restano nella formazione. L'Arcangelo e Abaddon camminano illesi sul fondo.
- **Annegati:** un'unità che muore nel buco conta tra i nemici uccisi da chi ha tirato, se i loro giocatori sono nemici, e tra gli annegati nelle statistiche.
- **I buchi sulla mappa:** chi cammina li aggira, e una barca in un buco può muoversi.
- **Richiudersi:** finché gela, un buco si richiude dai bordi, tanto più in fretta quanto più il gelo è intenso: quello di una bombarda in circa un minuto e mezzo a -10 °C, in circa 13 minuti a -1 °C. Sopra 0 °C resta aperto; quando il ghiaccio si scioglie, spariscono anche i suoi buchi. Un colpo in un buco che si sta richiudendo rompe di nuovo il ghiaccio nuovo.
- **Disegnato** come ghiaccio rotto: il bordo segue le lastre di ghiaccio, le lastre intorno sono affondate e inclinate con crepe aperte tra l'una e l'altra, e nell'acqua scura galleggiano blocchi alla deriva ([qualità del ghiaccio](../options/graphics/sky-weather.md#ice-quality)). Quando un buco si è richiuso, il ghiaccio nuovo appare per un po' più scuro e sottile. I salvataggi conservano i buchi.

### Incendi boschivi <!-- #wildfires -->

In un'ondata di caldo o in una siccità possono scoppiare incendi sulla terra secca, causati da edifici in fiamme e da frecce infuocate, fuoco greco e colpi incendiari dei trabucchi che cadono a terra. Il fuoco si propaga su erba, campi e sottobosco, non su roccia, sabbia, neve, strade o acqua. Le unità entro 4,5 m dalle fiamme perdono il 4% dei punti vita al secondo; gli edifici accanto possono prendere fuoco. Gli alberi bruciati restano carbonizzati; la loro legna c'è ancora. Con qualsiasi tempo, anche un albero colpito da un [fulmine](#thunderstorms) appicca un incendio, e brucia subito.

Il fuoco passa da un albero all'altro solo se il secondo non è ancora bruciato, più o meno per il primo minuto in cui un albero brucia, e non sotto la pioggia. Gli alberi raggiunti insieme divampano uno dopo l'altro, nel giro di circa 6 secondi. Il terreno sotto un albero in fiamme resta pericoloso per circa 80 secondi, meno sotto la pioggia, anche quando l'erba intorno si è già consumata. Un bosco bruciato non brucia di nuovo, quindi ferma l'incendio successivo come una fascia tagliafuoco. Possono bruciare insieme fino a 100 chiazze di terreno. Gli incendi hanno fiamme basse sull'erba aperta e alte sotto gli alberi. Lasciano il terreno annerito; la traccia svanisce in circa 15 minuti, e la neve la nasconde.

Con il [vento](#wind) gli incendi sono peggiori: scoppiano più spesso, si propagano più in fretta e più lontano, soprattutto sottovento, bruciano più caldi e si consumano prima, e incendiano più spesso gli edifici. Con un vento forte lanciano tizzoni davanti al fronte del fuoco.

### Pioggia e neve sugli edifici in fiamme <!-- #rain-and-snow-on-burning-buildings -->

- **La pioggia spegne gli edifici in fiamme.** Sotto la pioggia il fuoco si spegne da solo: un edificio completamente in fiamme è spento dopo circa 2,5 minuti di pioggia, o circa un minuto di pioggia battente. La pioggia di un temporale sta nel mezzo. Mentre il fuoco si spegne, le fiamme si riducono.
- **La neve sul tetto rallenta un incendio.** Un edificio con il tetto tutto coperto di neve brucia al massimo con metà della forza, e prende fuoco dai vicini meno spesso (una casa circa 1 volta su 20 invece di 1 su 5). Il fuoco scioglie la neve sul proprio tetto, e la neve che cade lo ricopre.

## Vento <!-- #wind -->

Con il [Vento](../ui/frontend/skirmish/wind.md) attivo nella sala (lo è dall'inizio), sulla mappa soffia un vento uguale per ogni giocatore. Funziona con o senza le stagioni, ma quasi tutti i suoi effetti ne hanno bisogno.

- **La direzione** si imposta nella sala o è scelta a caso, per lo più da ovest. Gira lentamente, fino a 35 gradi da una parte o dall'altra, più in fretta nelle tempeste, a meno che nella sala non sia impostata come fissa.
- **La forza** segue il tempo, o è fissa se così impostata nella sala. All'incirca: nebbia 1 m/s, ondata di caldo 3, sereno 3,5, neve 5, nuvoloso 5,5, pioggia 7, acquaneve 7, siccità 7,5, rovesci 8, pioggia battente 10, temporale 14, bufera di neve 17, burrasca 19. Oscilla lentamente intorno a quei valori, e ha raffiche.
- **Con un clima** ([il clima della mappa](climate.md)) il vento prevale dalla direzione che gli dà la latitudine: da nord-est fino a 25° N (gli alisei), da ovest-sud-ovest tra 35° e 63° N (i venti occidentali) e da est-nord-est oltre 73° N (i venti polari orientali), con un passaggio graduale nel mezzo. A sud dell'equatore: da sud-est, da ovest-nord-ovest e da est-sud-est. La stagione delle piogge del monsone soffia da sud-ovest (da nord-ovest a sud dell'equatore). Con la direzione casuale della sala, ogni periodo di tempo porta il proprio vento: per lo più quello prevalente, ogni tanto uno da qualsiasi parte e, in alcuni climi, un secondo vento frequente (i venti da est di Gran Bretagna e Islanda). La pioggia arriva per lo più con il vento prevalente; i periodi sereni, nebbiosi e caldi vengono più spesso da altre direzioni. Spesso un vento dura anche nel periodo seguente, finché il tempo resta umido o secco. Un vento dalla parte opposta porta la sua aria: in un inverno oceanico il vento da est è di qualche grado più freddo di quello da ovest; una direzione scelta nella sala viene mantenuta, anche se il passaggio di un fronte la fa comunque girare per un po' (vedi sotto).
- **Ventosità:** con un clima e la forza in base al tempo, è il clima a rendere tutto più ventoso o più calmo: da 0,6 volte nella foresta pluviale a 1,8 volte in un inverno subartico marittimo, e fino a un quarto in più vicino al mare ([la tabella](climate.md#how-fast-the-weather-changes)).
- **I fronti** lo fanno girare ([tempo a fronti](climate.md#weather-in-fronts)). Quando la pioggia cessa dietro un fronte freddo, il vento gira da 30 a 60 gradi (in senso orario a nord, al contrario a sud) e nelle raffiche soffia fino a metà più forte. Quando arriva la pioggia davanti a un fronte caldo, gira al contrario da 20 a 40 gradi e rinforza un po', in modo più costante. Un temporale lo fa girare fino a 30 gradi da una parte o dall'altra e gli dà raffiche violente; una burrasca lo fa girare da 15 a 35 gradi. La deviazione si riassorbe in circa quattro minuti, le raffiche in circa due.
- **Gli incendi boschivi** si propagano con il vento (vedi sopra).
- **Freddo da vento:** il vento rende il freddo più pungente, di circa 1,5 °C a 5 m/s, 3 °C a 11 m/s e quasi 5 °C a 17 m/s. Le unità allo scoperto si congelano prima, soprattutto in una bufera di neve. Nel caldo il vento le rinfresca un po'. Per i generali IA vale lo stesso.
- **Le barche** vanno più veloci con il vento in poppa e più lente con il vento in prua, anche senza le stagioni ([navi](naval.md#sailing-and-the-wind)).
- **L'aspetto:** nuvole, pioggia e neve, fumo e fiamme, onde del mare, stendardi, alberi ed erba si muovono tutti con il vento. Le onde crescono con la sua forza e con lo specchio d'acqua libero sopravvento (quelle di un lago restano piccole), si allungano con un vento forte e corrono nella sua direzione; si formano in pochi secondi, mentre il mare di una tempesta si placa lentamente. La risacca si frange sulle rive che le onde raggiungono. Lo mostra l'[anemometro](../ui/hud/top-bar.md#wind-gauge).

Con **Effetti sulla partita** disattivato nella sala, il vento si vede soltanto. Le maree del mare sono nella stessa scheda: [Alta e bassa marea](tides.md).


### I non morti <!-- #the-undead -->

La Legione di non morti e l'Orda farneticante non sentono né freddo né caldo, ma il fango le frena molto più dei vivi (fino a un quarto della loro velocità), e l'acqua le fa annegare due volte più in fretta.

![Una città in un inverno inclemente: neve sui tetti, campi a maggese, il fiume ghiacciato](shot:mech-weather-winter)

![Pioggia su un fiume in piena, con la temperatura e il tempo nella barra superiore](shot:mech-weather-flood)

> **wkbai.** I generali IA conoscono il tempo: si riparano dal freddo, tengono da parte il cibo per l'inverno, mandano contadini a spegnere gli incendi causati dai fulmini, ritirano le unità dalle piene e dal ghiaccio che si scioglie.
