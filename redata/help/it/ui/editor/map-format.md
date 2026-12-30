---
title: Il formato di mappa di wkbai
order: 95
translation-of: 86a650713c5f
---

# Il formato di mappa di wkbai <!-- #wkbais-map-format -->

wkbai conserva le mappe che crea in un formato proprio: una **cartella di mappa**, `<name>.wkbai`, che contiene insieme la mappa, il suo livello e la sua acqua. L'[editor di mappe](index.md) salva in una cartella di questo tipo, e wkbai gioca sia le mappe del gioco originale sia le cartelle di mappa. Questa pagina è per chi crea mappe; per giocarne una ti basta trovarla in [Schermaglia](../frontend/skirmish/settings.md#the-map-list).

## Perché una cartella <!-- #why-a-folder -->

- **Una sola cosa da condividere.** La mappa, il suo livello e il suo progetto dell'acqua viaggiano insieme.
- **Le modifiche a mano restano separate.** La cartella conserva ciò che è stato modificato a mano in strati propri, sopra ciò da cui la mappa è stata creata. Quando la mappa viene rigenerata dalla sua fonte (da uno strumento, o dopo un'importazione), le pennellate sulle altezze, le caselle dipinte e gli oggetti spostati restano.
- **Niente vecchi limiti.** Laghi in qualsiasi numero, altezze più fini, una velocità per ogni fiume e scarpate che attraversano dritte la diagonale della griglia ([sotto](#cliffs-across-the-diagonal)).

Il gioco originale non può leggere le cartelle di mappa. Per giocare una mappa nell'originale usa [Esporta per l'originale](saving.md#export-for-the-original).

## Che cosa c'è in una cartella di mappa <!-- #whats-in-a-map-folder -->

| File | Che cosa contiene |
|---|---|
| `map.json` | Le impostazioni della mappa: dimensioni, bordo, scala delle altezze, cielo, sole e nebbia, le texture, il materiale del terreno, i giocatori, se vuoi un giorno, stagioni e tempo propri (vedi sotto) e, se vuoi, il piano da cui nasce il territorio ([il territorio da un piano](#the-land-from-a-plan)) |
| `heights.png` | Le altezze, come immagine in grigio a 16 bit con un punto per ogni angolo di una casella di 5 m; il nord è in alto |
| `heights.hand.png` | Ciò che i pennelli dell'editor hanno aggiunto alle altezze |
| `layers\source.png` | Una mappa di altezze o un territorio reale da cui sono state ricavate le altezze (facoltativo, vedi [mappe di altezze e territori reali](#heightmaps-and-real-land)) |
| `tiles.hand.json` | Le caselle dipinte a mano |
| `water.json` | I laghi (in qualsiasi numero) e il [progetto dell'acqua](water.md): superficie, regioni marine, corsi d'acqua con le loro velocità, cascate |
| `level.txt` | Il livello: giocatori, oggetti, zone, alias, e quali oggetti sono nati dalle regole della mappa e quali a mano |
| `minimap.png` | L'immagine della minimappa (facoltativa) |
| `build\` | Creata da wkbai, da non modificare mai (vedi [la cartella build](#the-build-folder)) |

I file sono semplice JSON, testo e immagini PNG, quindi chi crea mappe può modificarli anche con altri strumenti.

## Dove le trova wkbai <!-- #where-wkbai-finds-them -->

- `saved\Maps` nella tua [cartella personale](../../files.md#your-own-folder), dove salva l'editor;
- la cartella `Maps` di una [mod](../../mechanics/mods.md) attivata;
- `saved\Maps` nella cartella del gioco.

La sala della schermaglia e l'editor di mappe elencano ogni cartella una sola volta. Una cartella chiamata «2 Player Green Vale» compare tra le mappe per schermaglie come «Green Vale (2)» e il filtro Giocatori la trova; con qualsiasi altro nome è in fondo all'elenco, con il filtro su Tutte, con un posto per giocatore per ognuna delle sue partenze. Un livello con lo stesso nome di una cartella non viene elencato di nuovo.

## Il giorno e il tempo propri della mappa <!-- #the-maps-own-day-and-weather -->

Il `map.json` di una mappa può contenere un blocco `environment`: se la mappa ha giorno e notte e quanto dura un giorno, l'ora e la luna con cui comincia, se ha le stagioni, quanto durano, quale viene per prima e quanto sono rigide, ogni quanto cambia il tempo e quale tempo può fare, e la `latitude` della mappa (gradi, da -75 a 75, negativa a sud; 47 se manca), che determina il percorso del sole e la durata del giorno ([Sole e latitudine](latitude.md)); poi `fog` (in una partita con [Tipi di nebbia](../frontend/skirmish/weather.md#kinds-of-fog) attivato nella sala: `strength` per il tempo nebbioso, `morning`, `sea` e `hills`, ciascuno fissato a quell'intensità da 0 a 1 per tutta la partita; se mancano, decide il tempo; la mappa non può attivare i tipi di nebbia), `climate` (la chiave di un clima: `oceanic`, `continental`, `mediterranean`, `steppe`, `desert`, `river oasis`, `monsoon`, `rainforest`, `subarctic`, `maritime subarctic` (anche `maritime` o `subpolar oceanic`), oppure `classic`; `auto` lo ricava dalla latitudine e dalle caselle, e lo stesso vale per una cartella di mappa senza `climate`; [Clima](climate.md)), `warmCurrent` (`true` per una corrente marina calda al largo della costa della mappa, come la Corrente del Golfo: stagioni più miti, soprattutto gli inverni oltre i 40° nord o sud, e un clima marittimo più a nord; [il clima della mappa](../../mechanics/climate.md#how-the-map-sets-its-climate)), e `tides`: l'escursione di marea viva di una costa aperta in metri, l'ora dell'alta marea e un'escursione per ogni regione marina ([Maree](tides.md)). Una nuova partita sulla mappa avviata dalla sala comincia con questi valori al posto delle impostazioni della [scheda Stagioni e tempo](../frontend/skirmish/weather.md) rimaste ai valori predefiniti. Un'impostazione cambiata nella sala resta come è stata scelta lì.

## Il territorio da un piano <!-- #the-land-from-a-plan -->

Invece di dipingere a mano ogni collina, chi crea la mappa (o un assistente IA) può descrivere il territorio in `map.json` e lasciare che wkbai ne ricavi le altezze:

- **`terrain`:** il territorio in generale: l'altezza di base, il livello del mare e la larghezza delle spiagge, quanto è accidentato (rumore) e quanto l'hanno consumato l'acqua e le intemperie (erosione).
- **`features`:** un elenco di forme, ognuna in una posizione in metri, come quando si posizionano gli oggetti: **hill** (collina), **range** (una dorsale lungo una linea, attraversata da passi), **plateau** (altopiano, con rampe per salirvi), **valley** (valle), **basin** (conca), **coast** (costa), **island** (isola), **river** (fiume, con guadi), **pass** (passo), **terraces** (terrazze) e **flat** (un punto in piano, per esempio per una base). Ognuna può avere un nome e una nota che dice a che cosa serve («base del giocatore 1», «il guado»).

`wkbai --author terrain "<folder>"` trasforma il piano in `heights.png`: prima le forme, poi le asperità e l'erosione, e per ultimi passi, rampe e letti dei fiumi, così restano percorribili. Lo stesso piano con lo stesso seme dà sempre lo stesso territorio. Dove c'è il mare, l'acqua della cartella riceve un lago. Il comando risponde con i numeri del territorio: le altezze, quanto è ripido, quanta parte possono percorrere le unità (la maggior parte può stare su pendii fino a 45 gradi) e, per ogni forma, se è riuscita come richiesto: un altopiano abbastanza piano per costruirvi, un passo o una rampa non troppo ripidi, un fiume che non scorre mai in salita. `wkbai --author terrain-stats "<folder>"` dà gli stessi numeri per il territorio com'è adesso.

**Fiumi con acqua:** un fiume del piano con `"water": true` (e, se vuoi, una `"speed"` in metri al secondo) riceve anche la sua acqua: un'unica superficie in pendenza che scende lungo il suo corso, con rapide, cascatelle e cascate dove il terreno precipita ([cascate](../../options/graphics/water.md#waterfalls)). `grade` leviga il letto in una discesa uniforme su quel numero di metri; `"trough": false` tralascia l'ampia valle che altrimenti scava per prima, per i fiumi in un territorio reale che ha già le proprie valli. L'acqua non sta mai sopra le sue sponde, e i laghi del territorio conservano i loro bordi. Dove il terreno accanto è piatto e più basso dell'acqua, riceve una bassa sponda naturale (al massimo mezzo metro sopra l'acqua), così l'acqua finisce lungo la curva del fiume e non a gradini seguendo la griglia delle caselle. Dove la sponda dovrebbe alzarsi di più di 0,75 m, il terreno resta com'è; il resoconto della compilazione (`terrain.generated.riverBanks`) conta quei punti e ne nomina uno ogni 50 (`leftLowAt`).

**Le modifiche a mano restano.** Il piano scrive sempre e solo `heights.png`. Ciò che hai cambiato con i [pennelli delle altezze](terrain.md) è in `heights.hand.png`, che non viene mai toccato e si aggiunge sopra come prima.

## Il terreno dalle regole <!-- #the-ground-from-rules -->

Anche le texture del terreno possono nascere da regole, in `ground` di `map.json`: un modello (temperato, nordico o secco), il materiale dove non vale nessuna regola e un elenco di regole, di cui vince la prima che vale. Una regola nomina un materiale (come erba, roccia, sabbia o neve) e dice quando si applica: in base all'altezza, all'altezza sul mare, alla pendenza, alla curvatura del terreno, all'umidità, alla vicinanza a un fiume o al mare, a una maschera dipinta e così via. `wkbai --author materials "<folder>"` dipinge le caselle in base a esse: sceglie un materiale per ogni punto, poi per ogni casella un'immagine i cui lati combaciano con quelli delle vicine secondo le regole dei bordi dell'archivio di texture, così un terreno passa nell'altro senza stacchi. Le caselle dipinte a mano restano. Il comando risponde con la quantità di ogni materiale e con i punti in cui le caselle non combaciavano, con `--png` anche come mappa vista dall'alto. `wkbai --author material-presets` elenca i materiali e i modelli.

Un materiale è un misto di terreni, come nelle mappe originali: grandi chiazze dai bordi frastagliati e altre più piccole sparse tra di esse. `patchScale` imposta la dimensione delle chiazze più grandi, e il peso di ogni terreno ne stabilisce la quota. L'erba, per esempio, è per lo più GRASS1, con GRASS3 e un po' di GRASS4. Quasi tutti gli altri materiali incorporati hanno un secondo terreno a piccole chiazze: spiaggia (SAND2, SAND3), terra coltivata (GRASS2, GRASS1), prato (GRASS3, GRASS2), erba secca e brulla (GRASS3), pendio (ROCK1), erba rocciosa (GRASS1), ghiaione (GRASS5) e fango (GRASS1). Dove si incontrano tre di questi terreni, li uniscono le [transizioni generate](#generated-transitions).

## Transizioni generate <!-- #generated-transitions -->

Le texture del gioco non hanno transizioni per molte coppie di terreni, come dall'erba alla roccia o dalla sabbia al pendio, e nessuna per tre terreni che si incontrano in una casella. Dove le regole del terreno ne richiedono una, wkbai la crea:

- **Create sul tuo computer:** fuse dalle immagini del gioco (quelle del pacchetto HD quando è attivato) la prima volta che una partita carica le sue texture del terreno; la prima volta ci vuole un po' (ne crea diverse in parallelo, su tutti i core del processore tranne uno). Intanto la schermata di caricamento mostra «Creazione delle transizioni del terreno (una volta sola)» con un conteggio e una barra propria, e la finestra continua a rispondere; la sala della schermaglia non le crea più quando si apre (aspetta la schermata di caricamento della partita). Quando una cartella di mappa viene [compilata](#the-build-folder), le crea anche la sua finestra «Preparazione della mappa» (nella sala della schermaglia e nell'editor di mappe), dedicando loro gran parte della barra. Sono conservate in `saved\Maps\Map_Textures\Generated` nella tua cartella utente. Vengono ricreate al caricamento successivo quando cambia un'immagine da cui derivano, per esempio quando attivi o disattivi il pacchetto HD o le immagini del terreno di una mod. Se elimini quella cartella, vengono rifatte tutte. Non vengono mai distribuite, e le transizioni del gioco hanno sempre la precedenza; una generata colma soltanto una combinazione che al gioco manca.
- **Bordi esclusi dalle regole:** due immagini che le regole dei bordi dell'archivio di texture non ammettono fianco a fianco vengono accettate comunque, quando i loro pixel combaciano tanto da non mostrare stacchi.

Con entrambe, le caselle in cui nessuna immagine si adatta sono rare: qualche decina sulle grandi mappe di territori reali e collinosi, dove prima erano migliaia. Il resoconto della compilazione continua a nominarle.

## Basi dalle regole <!-- #bases-from-rules -->

`players` e `bases` di `map.json` dispongono le basi dei giocatori quando la mappa viene compilata:

- **Partenze:** la `start` di ogni giocatore è un punto in metri, oppure `"auto"` perché lo scelga la compilazione (`bases.auto` per tutti i giocatori che non ne hanno una). Le partenze scelte sono il più lontano possibile l'una dall'altra, distanti dal bordo della mappa e dall'acqua, su un terreno abbastanza piano e ampio per costruirvi.
- **Il centro cittadino** (un maniero, se `base` non ne nomina un altro) va nel punto più vicino alla partenza in cui le regole del gioco permetterebbero a un contadino di costruirlo, rivolto verso il centro della mappa, con una città propria, così il giocatore può costruirvi case intorno fin dal primo minuto.
- **Edifici:** `buildings` (quelli di un giocatore, oppure `bases.buildings` per tutti) elenca con che cos'altro comincia ogni base: quanti, a che distanza dal centro cittadino e da quale lato (verso il centro della mappa, dalla parte opposta o in una direzione). Ognuno va nel punto più vicino permesso dalle regole del gioco, lasciando libero un passaggio davanti alla porta del centro cittadino.
- **I contadini** stanno in file davanti alla porta.

Il resoconto della compilazione (`bases`) dice dove sono finiti ogni partenza, centro cittadino ed edificio, e nomina quelli che non hanno trovato posto.

## Boschi e risorse dalle regole <!-- #woods-and-resources-from-rules -->

`scatter` di `map.json` dispone alberi e risorse secondo regole ogni volta che la mappa viene compilata, assegnandoli al Neutral Player (giocatore neutrale): foreste su materiali scelti, con densità, distanza tra gli alberi, raggruppamento, pendenza e distanza dalle basi, fino a un massimo; oro e pietra in gruppi vicino alle basi o sparsi per la mappa.

- **Foreste secondo l'habitat:** una regola con `habitat` fa crescere la foresta dove gli alberi crescerebbero davvero: a chiazze sul terreno buono, di più sui pendii in ombra che su quelli assolati, più facilmente vicino all'acqua ma non in file lungo di essa, sempre più rada verso le alture, con radure, e mai su rive intrise d'acqua. `cover` imposta la quota di territorio coperta da foresta; la regola rispetta un tetto di alberi per chilometro quadrato (`maxPerKm2`, 700 in modo predefinito, più o meno quanti ne hanno le mappe originali), così i boschi restano fitti dove ci sono invece di essere radi ovunque.
- **Risorse eque:** i gruppi vicino alle basi (`fair`, attivato in modo predefinito) sono disposti allo stesso modo per ogni base: lo stesso numero, della stessa grandezza, alle stesse distanze; cambia solo il lato.
- **Altre regole** possono seguire l'umidità del terreno (`moisture`) o uno strato dipinto (`densityMask`). La mescolanza di alberi di una foresta può cambiare con l'altezza (`objectsHigh`) o seguire uno strato dipinto con `"highMask"` (per esempio un'immagine di dove si trovano i pini). Nulla viene messo sull'acqua, su terreno ripido, su un altro oggetto, accanto a un edificio o in una città. Prima si dispongono le risorse vicino alle basi, poi il resto. Il resoconto della compilazione conta ciò che è stato piazzato, per ogni regola e per ogni base.

## Terre lontane allegate <!-- #stored-far-land -->

Una cartella di mappa può portare con sé il territorio che la circonda: `farland.png` (altezze a 16 bit, il nord in alto) e `farland.json` (dove si trova l'angolo sud-ovest, la dimensione delle celle, l'altezza minima e massima e il livello del mare). Con [Estendi la mappa](../../options/graphics/terrain-grass.md#extend-map) attivato, intorno alla mappa viene disegnato quel territorio al posto di colline e coste inventate, raccordandosi a partire dal bordo della mappa.

## Indicazioni per le terre lontane <!-- #hints-for-the-far-land -->

Anche senza terre lontane allegate, una mappa può dire che cosa c'è oltre i suoi bordi: `farland` di `water.json` è un elenco di indicazioni che Estendi la mappa segue. Ognuna ha un `kind`, una direzione (`toward`: un punto della bussola come `"east"` oppure dei gradi; il nord è il lato alto della mappa) e l'ampiezza dell'angolo che copre, visto dal centro della mappa (`spread`, 90 gradi in modo predefinito):

- **`sea`:** mare oltre quel lato, con una costa propria; `level` ne imposta l'altezza dove la mappa non ha un mare suo.
- **`land`:** terra asciutta, niente mare.
- **`mountains`:** alte catene montuose.
- **`lowland`:** terra dolce, senza le colline aspre.
- **`river`:** il fiume che esce dalla mappa più vicino ad `at` (o tutti quelli su quel lato), proseguendo, piega verso quella direzione.

`from` imposta a quale distanza dal bordo (in caselle, almeno 8) l'indicazione ha piena forza, e `weight` quanto è forte. Una mappa senza indicazioni mostra le terre lontane come prima.

## I controlli sull'acqua <!-- #the-water-checks -->

Quando una cartella di mappa viene compilata, la sua acqua viene controllata, e il resoconto della compilazione (`water`) e `wkbai --author describe` elencano ciò che è stato trovato, con le posizioni in metri:

- **Laghi:** quanto è grande e profondo ciascuno, e se è il mare o un lago. Un lago che trabocca dal bordo della mappa, finisce nella valle accanto ben oltre il punto in cui è dipinto, allaga più di metà della mappa o sommerge un lago più basso è un avviso, e lo è anche una pozza: un lago grande ma profondo ovunque meno di un metro.
- **Fiumi:** quanta parte del corso di ciascuno ha acqua, il suo tratto asciutto più lungo, ogni punto in cui l'acqua sale verso valle (uno sbarramento di traverso) e la sua velocità. Le caselle dipinte come fiume che restano asciutte vengono nominate.
- **Cascate e rapide:** ogni cascata che verrà disegnata, con larghezza e dislivello, ogni cascata posizionata che non disegna nulla e i tratti ripidi disegnati come acque bianche.
- **I fiumi che escono dalla mappa** e ogni indicazione per le terre lontane; un'indicazione di fiume dove nessun fiume esce dalla mappa è un avviso.

## Controlli su posizioni ed equilibrio <!-- #placement-and-fairness-checks -->

Il resoconto della compilazione (`placement`, `fairness`) e `wkbai --author describe`, anche per le mappe originali, controllano gli oggetti:

- **Posizioni:** ogni edificio secondo le regole di costruzione del gioco, come se un contadino lo stesse piazzando lì: terreno, pendenza, spazio e la sua città. Quelli che non le rispettano vengono nominati con la loro posizione. Vengono nominate anche le unità che si trovano dentro un edificio o in acqua profonda, e le risorse sul terreno di un edificio.
- **Equilibrio:** per ogni base, la legna, l'oro, la pietra e il cibo entro 200 m (`bases.fairnessRadiusM`), il terreno che potrebbe coltivare e il rivale più vicino. Se la base più povera ha meno di tre quarti della legna, dell'oro o della pietra di quella più ricca, è un avviso.

I materiali sono dati: `Maps\Materials\All_Textures.json` per le texture del gioco; una mod o una serie di texture porta un proprio file dello stesso tipo per il suo archivio di texture.

## Mappe di altezze e territori reali <!-- #heightmaps-and-real-land -->

- **L'immagine di una mappa di altezze** (`wkbai --author heightmap`): un'immagine in grigio (PNG a 8 o 16 bit, un file grezzo, un `.hgt` SRTM o un GeoTIFF), ritagliata e adattata a un intervallo di altezze, diventa la base del piano (`layers\source.png`). Le forme del piano vengono fuse con essa, quindi vi si possono scavare fiumi e passi.
- **Un territorio reale** (`wkbai --author elevation`): dati altimetrici di un luogo reale, da file GeoTIFF Copernicus GLO-30 o `.hgt` SRTM, oppure per la Gran Bretagna da OS Terrain 50 dell'Ordnance Survey (riquadri `.asc` sulla British National Grid, `"source": "os-terrain-50"`), adattati alla mappa: compressi alle sue dimensioni, con i pendii conservati o resi più ripidi, spianati dove sono troppo ripidi per giocare, e con il mare individuato. wkbai non scarica mai nulla: se i file mancano, `wkbai --author elevation-tiles` nomina i riquadri necessari per quel luogo, dove trovarli, le loro dimensioni e la loro licenza. La licenza dei dati e la citazione che richiede vanno nei riferimenti di `map.json`; conservale quando condividi la mappa. Le mappe di luoghi reali possono riportare altre citazioni, per esempio per i boschi e i fiumi, sotto `region.data`.

## La cartella build <!-- #the-build-folder -->

Prima che una cartella di mappa si possa giocare, wkbai la compila in `build\` al suo interno: una mappa, un livello e l'acqua nella forma che il gioco carica, con un resoconto di ciò che ha trovato. Lo fa da solo quando la cartella è nuova, quando qualcosa al suo interno è cambiato o quando una nuova versione di wkbai compila le mappe in modo diverso (come quella che ha introdotto [il terreno dalle regole](#the-ground-from-rules)), quindi il primo caricamento dopo una modifica dura un po' di più. Nella sala della schermaglia questo avviene in secondo piano, sotto una finestra «Preparazione della mappa» con una barra di avanzamento ([l'elenco delle mappe](../frontend/skirmish/settings.md#the-map-list)). Puoi eliminare `build\` quando vuoi, o tralasciarla quando condividi la mappa; se la includi, la mappa si carica sull'altro computer senza essere compilata di nuovo, purché mantenga il suo nome e il suo posto tra le mappe, nulla al suo interno sia cambiato ed entrambi i computer abbiano la stessa versione di wkbai.

La compilazione numera i giocatori come le mappe originali (il Neutral Player 1026, i giocatori da 1027), così le regole del gioco che nominano un giocatore funzionano anche sulle mappe create in wkbai: per esempio un carretto rimasto senza conducente, la diplomazia dell'IA e gli edifici lungo i sentieri. Le cartelle di mappa compilate da un wkbai più vecchio vengono ricompilate una volta, al loro primo caricamento.

## Scarpate in diagonale <!-- #cliffs-across-the-diagonal -->

Il gioco disegna ogni casella di 5 m come due triangoli. Il gioco originale taglia sempre ogni casella lungo la stessa diagonale, quindi una scarpata o una costa ripida che attraversa la griglia nell'altro senso risulta a denti di sega, un gradino per casella. Sulle mappe di wkbai ogni casella è tagliata lungo la diagonale i cui angoli hanno le altezze più vicine, e una scarpata del genere è un'unica parete dritta; con la [tassellazione del terreno](../../options/graphics/terrain-grass.md#terrain-tessellation) attivata, il terreno arrotondato rispetta quelle pareti. Una scarpata con un'altra angolazione (non lungo una riga, una colonna o una diagonale) fa ancora qualche piccolo gradino; se distribuisci il suo dislivello su qualche metro, si uniforma.

`heights.split` di `map.json` imposta il taglio: `"auto"` quello nuovo, `"fixed"` quello dell'originale. Se manca, le mappe create in wkbai (e le mappe originali salvate dall'editor) usano `"auto"`; le mappe importate (vedi sotto) mantengono `"fixed"`, e le mappe originali stesse sono disegnate come sempre. I pennelli delle altezze dell'editor aggiornano i tagli mentre dipingi.

Anche il gioco segue il taglio:

- **Le unità poggiano sul terreno così com'è disegnato**, quindi nulla fluttua sopra l'angolo tagliato di una scarpata né vi affonda.
- **Sugli angoli tagliati in cima a una scarpata si può camminare:** per una casella in cima la cui metà piatta è in piano conta quella metà. La scarpata vera e propria continua a bloccare, e così la metà piatta ai suoi piedi.
- **Le ombre in ray tracing** cadono dalle scarpate così come sono disegnate.
- **La metà piatta di una casella di scarpata** mostra il terreno dell'altopiano o del fondovalle accanto invece dell'immagine della scarpata, così anche il bordo della scarpata corre lungo la diagonale.

## Importare una mappa originale <!-- #importing-an-original-map -->

`wkbai --author import "<level>"` trasforma una mappa originale (per esempio `2 Player 4 Peaks.lvl`) in una cartella di mappa in `saved\Maps`, con ogni casella com'era. Una mappa importata si gioca esattamente come l'originale. Anche salvando una mappa originale dall'editor se ne ottiene una cartella di mappa, con le tue modifiche.

## Il catalogo e la descrizione <!-- #the-catalog-and-describe -->

Due comandi aiutano chi crea mappe a vedere che cosa può stare su una mappa e che cosa c'è su una mappa. Funzionano senza aprire la finestra del gioco e scrivono la risposta in JSON:

- `wkbai --author catalog`: tutto ciò che può stare su una mappa, letto dai dati di gioco e dagli archivi di texture caricati (quindi comprende le unità e le texture di una mod): ogni unità, edificio e oggetto per tipo, con la sua pianta e ciò che contiene; ogni gruppo di texture del terreno con il suo tipo di terreno, come lo attraversano le unità e quali texture possono confinare con esso; i cieli, gli alberi e i limiti alle dimensioni di una mappa. Le [transizioni generate](#generated-transitions) vengono contate (`generatedGroups`), non elencate con i gruppi del gioco. `--mod <name>` legge una mod, `--mod none` solo il gioco.
- `wkbai --author describe "<map>"`: una mappa, che sia una cartella o un livello originale, in numeri: le dimensioni, le altezze e le pendenze, l'acqua, quanto ha di ogni terreno e gli oggetti per tipo e giocatore. `--png <file>` la disegna anche dall'alto.
- `wkbai --author <folder>` compila una cartella di mappa; il resoconto, con gli eventuali avvisi e le caselle a cui si riferiscono, è `report.json` nella sua cartella `build`.

## Il controllo della mappa e le anteprime <!-- #the-map-check-and-previews -->

`wkbai --author check "<map>"` controlla in un solo passaggio una mappa, che sia una cartella o un livello originale, e nomina ogni problema con la sua posizione in metri, la sua gravità (un errore: la mappa non si può giocare come previsto; un avviso: andrebbe corretto; oppure è solo bene saperlo) e una correzione suggerita:

- **Giocatori:** un giocatore senza unità né edifici, o senza telecamera iniziale.
- **Il territorio:** quanta parte può percorrerne un contadino, che cosa blocca il resto (pendii, terreno, acqua) e le aree isolate dal territorio principale. Un'area isolata con edifici, unità, oro o pietra è un avviso, e la correzione è una rampa per raggiungerla.
- **Vie tra le partenze:** per ogni coppia di partenze, la distanza, la via di terra e di quanto è più lunga, e il suo punto più stretto. Partenze senza una via di terra tra loro sono un errore.
- **Posizioni, acqua ed equilibrio:** come nei [controlli sull'acqua](#the-water-checks) e nei [controlli su posizioni ed equilibrio](#placement-and-fairness-checks), e inoltre il rivale più vicino via terra a ogni partenza, le alture vicino a ogni partenza, i passaggi stretti e quanto è simmetrica la mappa.
- **Stacchi:** le caselle le cui immagini del terreno non combaciano, con il terreno che le raccorderebbe.

`--out <file>` scrive il resoconto in JSON; `--png <file>` disegna i problemi sulla mappa.

`wkbai --author preview "<map>" --dir <folder>` disegna in circa un secondo la mappa dall'alto: il rilievo, dove possono camminare le unità (con le vie tra le partenze e i loro punti più stretti), l'acqua, i cerchi dell'equilibrio intorno alle basi, i problemi e la minimappa. Scrive anche delle inquadrature sopra il terreno per ogni partenza, i primi problemi, ogni lato e l'acqua (le cascate, i laghi e il fiume vicino al centro), per ottenere immagini dal gioco. Il gioco le scatta senza interfaccia, con tempo sereno, con le impostazioni Ultra, le terre lontane e l'intera mappa in vista. Con [`hiddenWindow`](../../options/config-file.md#hiddenwindow) il gioco scatta queste immagini senza mostrare la sua finestra.

## Progettare mappe con un assistente IA <!-- #designing-maps-with-an-ai-assistant -->

La cartella `tools\agent` del codice sorgente contiene un secondo server per assistenti IA come Claude Code, `wkbai_author_mcp.py`, accanto a quello per il [controllo da agente](../../options/agent-control.md). Permette a un assistente di progettare mappe: consultare il catalogo, descrivere mappe esistenti, creare una nuova cartella di mappa, importare una mappa originale, leggere e modificare il `map.json` di una cartella, pianificare e creare il territorio ([il territorio da un piano](#the-land-from-a-plan)), impostare l'acqua (laghi, corsi d'acqua con le loro velocità, mari, cascate e [indicazioni per le terre lontane](#hints-for-the-far-land)) e leggere [i controlli sull'acqua](#the-water-checks), impostare le [maree](tides.md) e leggere che cosa fa la bassa marea viva, impostare il [clima](climate.md) e leggere quale risulta dalla latitudine e dalle caselle della mappa, disporre le [basi](#bases-from-rules) e i [boschi e le risorse](#woods-and-resources-from-rules) e leggere i [controlli su posizioni ed equilibrio](#placement-and-fairness-checks), dipingere il terreno secondo regole ([il terreno dalle regole](#the-ground-from-rules)), inserire una mappa di altezze o un territorio reale ([mappe di altezze e territori reali](#heightmaps-and-real-land)), compilare la mappa, [controllarla e disegnarne le anteprime](#the-map-check-and-previews), con immagini prese dal gioco stesso. Può anche aprire una mappa nel gioco e modificarla lì: altezze (con rampe sulle scarpate), terreno, laghi e oggetti, controllarla, scattare immagini, annullare e salvare. Ogni modifica è un passo da annullare dell'editor di mappe. Tutto questo passa per il [controllo da agente](../../options/agent-control.md#changing-a-map). Prima di usare dati altimetrici reali, ti dice quali file gli servono e da dove vengono, così decidi tu se procurarli. Il gioco che apre funziona con la finestra nascosta, a meno che tu non chieda di vederla. Le sue mappe vanno in una cartella di lavoro propria, oppure in `saved\Maps` nella tua cartella personale, così Schermaglia le elenca. Le note all'interno del file spiegano come configurarlo.

`tools\agent\MAP_AUTHORING.md` è la guida dell'assistente: che cosa chiedere sul clima e sull'acqua, l'ordine dei passi e la regola per cui ogni corso d'acqua nasce da una sorgente e arriva a un lago o al mare. L'unica eccezione è un grande fiume che arriva da oltre la mappa e straripa ogni anno, come il Nilo, dove il clima e la latitudine sono adatti a un'oasi fluviale. `tools\agent\examples` contiene due mappe già svolte, 3 Player Fallen City e una valle del Nilo, come ricette: i passi dell'assistente in ordine, con note su ogni scelta. `run_recipe.py` riesegue una ricetta del genere dall'inizio alla fine.

## In multigiocatore <!-- #in-multiplayer -->

Una cartella di mappa conta come logica di gioco, al pari di un livello: tutti i giocatori devono averne la stessa copia, altrimenti la sala dice che la logica non corrisponde ([le mod in multigiocatore](../../mechanics/mods.md#mods-in-multiplayer)).

> wkbai: il gioco originale non ha cartelle di mappa; le sue mappe sono una mappa `.bcm` e un livello `.lvl` nei suoi archivi. wkbai continua a leggerli, e l'editor può ancora salvarli ([salvare nel formato originale](saving.md#saving-in-the-original-format)).
