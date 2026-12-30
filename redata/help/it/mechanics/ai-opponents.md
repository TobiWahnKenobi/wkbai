---
title: Avversari IA
order: 180
translation-of: 85434996e7f6
---

# Avversari IA <!-- #ai-opponents -->

I giocatori controllati dal computer sono i **generali IA**: signori con un nome, ognuno con il suo ritratto, la sua storia e il suo carattere. Li scegli nella sala, oppure lasci che sia il gioco a sceglierli a caso ([la sala della schermaglia](help:ui/frontend/skirmish)).

## Livelli <!-- #tiers -->

Ogni generale ha un livello, che stabilisce soprattutto quanto possono essere grandi il suo esercito e la sua città:

| Livello | Limite di popolazione |
|---|---|
| **Recluta** | la metà di quello del giocatore umano |
| **Veterano** | tre quarti di quello del giocatore umano |
| **Élite** | il limite intero |

## Carattere <!-- #personality -->

Il carattere di un generale è un insieme di valori, ognuno da 0 a 100. Con l'[Editor dei generali IA](help:ui/frontend/generaleditor) puoi usarli per creare generali tuoi:

- **Guerra:** economia o esercito, incursioni o assedi, via preferita (pagana, rinascimentale o imperiale), fanteria o cavalleria, truppe pesanti o leggere, comando, fervore.
- **Diplomazia:** messaggi servili, neutrali o arroganti, quanto spesso parla e fa offerte, avidità, slealtà, orgoglio, cordialità, loquacità ([diplomazia](diplomacy.md)).

## Come gioca l'IA <!-- #how-the-ai-plays -->

L'IA di *Warrior Kings: Battles* è fatta per lo più di script dei dati di gioco, l'IA «Kingmaker», che wkbai esegue così com'è:

- traccia città e villaggi, manda i contadini al lavoro e costruisce lungo la via che ha scelto;
- per ogni ruolo addestra l'unità migliore che può, e ripiega su altre più economiche quando le mancano l'edificio, la ricerca o i soldi;
- raduna eserciti per difendersi, fare incursioni e assediare, mette presìdi nelle torri e chiama la milizia quando viene attaccata;
- usa i poteri dei sacerdoti, le spie e la diplomazia secondo il suo carattere.

## Le IA tra cui scegliere in wkbai <!-- #wkbais-ai-choices -->

> **wkbai.** Oltre agli script originali, wkbai offre altri modi di far giocare un generale IA:

| Scelta | Dove | Che cosa gioca |
|---|---|---|
| **Gli script Kingmaker** (predefinita) | | gli script dell'originale, con la conduzione della guerra di wkbai: difende il palazzo, le città e i contadini, manda ondate d'attacco proporzionate al limite di popolazione, risponde ai colpi e si ritira quando è in inferiorità |
| **Un'IA Lua** | il pulsante IA della scheda Giocatori, per la posizione IA selezionata ([giocatori](help:ui/frontend/skirmish/players/luaai)) | uno script Lua gioca al posto di quel generale (*Advanced*, fornito con wkbai, o uno di una mod); per lui la conduzione della guerra di wkbai è disattivata |
| **Ministeri** | lo stesso pulsante, per la posizione IA selezionata; anche insieme a un'IA Lua | il generale diventa un governo di ministeri guidato da uno stratega, in aggiunta agli script ([sotto](#the-ministry-ai)) |

- **IA aggressiva** (impostazione della sala, attivata per impostazione predefinita): l'IA Kingmaker costruisce per prime la caserma e la scuderia (con l'[IA dei ministeri](#the-ministry-ai) una caserma e poi le fattorie, prima della scuderia), mantiene un numero minimo di contadini, concentra gli attacchi sul nemico più vicino e distribuisce i coltivatori tra i suoi insediamenti. Se è disattivata, l'IA gioca solo come vogliono gli script dell'originale, cioè in modo molto più passivo.
- **Contadini gratis per l'IA** (impostazione della sala, attivata per impostazione predefinita): ogni IA riceve il prezzo di un contadino, 50 di cibo, ogni 30 secondi per i primi 20 minuti. Disattivala se vuoi un'IA che parta alle tue stesse condizioni ([impostazioni](help:ui/frontend/skirmish/settings/aiFreePeasants)).
- **Tempo e notte:** le IA di wkbai si riparano dal freddo, mettono da parte cibo per l'inverno, spengono gli incendi e a volte aspettano la notte per attaccare ([stagioni e tempo](seasons-weather.md)).
- **In mare:** ogni IA usa le navi quando sulla mappa c'è acqua tra lei e i suoi nemici ([sotto](#the-ai-at-sea)).
- **Arcieri e inseguimenti a vuoto:** un soldato dell'IA rinuncia a inseguire chi non riesce a raggiungere, e gli eserciti dell'IA ignorano i nemici che i loro soldati non possono raggiungere. Quindi non puoi più farli girare in tondo né bloccarli contro l'acqua. Gli arcieri dell'IA che tirano mentre arretrano contano comunque come liberi di difendere la sua base.
- **Chi abbandona** una partita multigiocatore può essere sostituito da un generale IA ([multigiocatore](multiplayer.md)).

## L'IA dei ministeri <!-- #the-ministry-ai -->

> **wkbai.** Si sceglie per ogni posizione IA con il pulsante IA della scheda Giocatori ([giocatori](help:ui/frontend/skirmish/players/luaai)).

Il generale diventa un governo di ministeri (economia, lavoro, costruzioni, ricerca, guerra, informazioni, diplomazia e, in mare, un ammiragliato) guidato da uno stratega, in aggiunta agli script Kingmaker. I ministeri agiscono solo in base a ciò che hanno visto le unità e gli edifici del generale.

- **Che cosa vede:** le tue unità finché sono nel raggio visivo di una sua unità o di un suo edificio (quelli di un alleato non contano), e i tuoi edifici una volta che li ha visti. Un esercito che non ha visto non la allarma, i suoi incursori e arcieri non puntano le unità che non vedono, e le sue spie devono prima aver trovato il tuo palazzo. Due cose le sa anche senza guardare: dove parte ogni giocatore, come mostra la sala, e ciò che serve all'[IA in mare](#the-ai-at-sea) per scegliere sbarchi e bersagli, che è uguale per tutte le IA e non dipende dal raggio visivo.
- **Che cosa ricorda:** ricorda le tue unità anche dopo averle perse di vista, ma si fida sempre meno di un avvistamento man mano che invecchia: quello di un esercito in marcia svanisce in un minuto o due, quello di un edificio dura parecchi minuti. Tiene conto della direzione di un esercito: uno che marcia verso i suoi edifici la preoccupa più di uno che si allontana. Quando il ricordo di un esercito vicino alla sua base è svanito, manda un soldato veloce a ricontrollare. Dimentica un'unità che ha visto morire, una che non c'è più quando rivede il posto e qualsiasi unità non vista da tre minuti. Usa la milizia come vedetta solo quando non ha nessun altro e un nemico è vicino.

- **Guerra:** il ministero della guerra manda i suoi generali in missione: radere al suolo una città, uccidere contadini, tenere impegnato il nemico. Punta a un palazzo nemico solo con almeno 20 soldati liberi; gli eserciti più piccoli radono al suolo altri edifici e fanno incursioni. Difende prima di tutto le sue città e i suoi contadini e, quando viene attaccata, chiama la milizia, ma solo quanta ne serve per colmare i soldati mancanti. Quando i nemici arrivano al suo palazzo, i difensori prima si radunano lì (entro circa 80 m) richiamando chi è rimasto indietro, e contrattaccano solo quando quelli radunati sono abbastanza forti, invece di buttarsi nella mischia uno alla volta. Conta tra i combattenti anche i monaci e le orde, sia in difesa sia in attacco. Addestra soldati prima di costruire altri edifici e mette un esploratore di guardia sulla strada che porta nel suo territorio. Se un esercito nemico sbarca in qualunque punto della sua isola, rinforza la guardia, e richiama le missioni quando chi è sbarcato è più forte di chi è rimasto a casa. Quanto presto richiama le missioni (per una minaccia alla base, un esercito in arrivo, uno sbarco) dipende dal suo carattere: un generale militare resiste più a lungo, uno economico torna prima. In una partita a due, all'inizio non crea più di 60 contadini finché la guardia della base non è pronta, così i soldati arrivano prima; con tre o più giocatori non li limita. Anche la distanza di partenza del nemico più vicino cambia l'apertura: tra 400 e 600 m, in una partita a due senza notti, si ferma a 25 contadini invece di 60; sotto i 400 m costruisce presto, dal minuto 2, una [taverna](../buildings/tavern-wood.md) (e la bottega che le serve) per avere [mercenari](../units/mercenary.md), che costano oro ma niente cibo. **Un assalto precoce alla base:** quando sei o più nemici arrivano entro 250 m dal suo palazzo e superano di metà la forza della difesa, tutti i suoi contadini tranne cinque prendono le armi come miliziani e combattono finché non è passato un minuto dall'ultimo nemico visto; finché cinque o più dei suoi soldati sono liberi, la conduzione della guerra li lascia combattere invece di rimandarli al lavoro. Passato il pericolo, i miliziani senza nemici vicini tornano contadini e rientrano nei campi. **Alle porte del palazzo:** quando lì il nemico è più forte di tutti i suoi soldati, i contadini che lavorano nei dintorni scappano invece di continuare a lavorare in mezzo ai nemici. Dopo un'incursione che ha danneggiato diversi edifici, fino a cinque contadini alla volta li riparano.
- **Campagne contro il palazzo:** dal minuto 25 circa, quando sa dove si trova un palazzo nemico, gli prepara contro un esercito da campo di almeno 30 soldati, più grande se la guardia è forte. Il suo generale riceve un elenco: i soldati che ancora mancano, uno o due zappatori e due o tre arieti, più un mangano se è un generale che ama gli assedi. Il generale mette da parte per quel solo elenco una quota delle entrate, che nient'altro può spendere, e la usa per gli acquisti. Mentre l'esercito si raduna, gli zappatori costruiscono gli arieti (o un trabucco, se è stato ricercato) al punto d'incontro, e l'esercito parte con le macchine quando l'elenco è completo, o dopo circa 8 minuti. Nel frattempo escono solo incursioni e diversivi per tenerti occupato, e le spie aspettano la partenza dell'esercito per appiccare i loro incendi.
- **Indole:** quanto si prepara prima di colpire e quanto ricorre all'astuzia dipende dal carattere e dall'allineamento del generale. Un costruttore prepara una campagna più grande e prima di quella rinuncia ai piccoli attacchi; un generale astuto manda un diversivo mentre la campagna si mette in marcia.
- **Economia:** con IA aggressiva attivata, dopo la prima caserma prepara fino a dieci fattorie, prima di costruire la scuderia. Più avanti costruisce altre fattorie appena ha 250 di legna d'avanzo, e un suo contadino inattivo va prima a una sua fattoria senza lavoratori entro circa 200 m, e solo dopo a tagliare legna. Quando il maniero è diventato un mastio, costruisce un [mulino a vento](../buildings/windmill.md) presso un deposito a cui consegnano molte fattorie e una [segheria](../buildings/sawmill.md) presso uno a cui consegnano molti taglialegna, dal lato dei lavoratori, così ci passano davanti tornando; se il mulino la richiede, costruisce prima una sede delle gilde. Mette da parte la legna che serve.
- **Tutte le unità del suo allineamento:** quando le truppe di linea sono pronte, addestra anche unità di supporto (sacerdoti, monaci, druidi, succubi), macchine d'assedio, mostri e spie. Non addestra più unità di supporto di quante ne preveda il suo piano: un giocatore IA imperiale tiene 2 o 3 monaci per ogni monastero, non decine. I suoi zappatori costruiscono lanciarazzi e trabucchi. Le sue unità usano i loro poteri: Possedere, Profanare, le maledizioni e le tempeste, le evocazioni, Far esplodere. Le unità di supporto e le spie accompagnano gli attacchi ai palazzi e alle città, con le macchine d'assedio in testa. Costruisce gli edifici e fa le ricerche che servono a queste unità prima di quanto preveda il piano abituale, quindi le schiera prima, e nelle partite a quattro è più forte. Le unità di supporto restano dietro la linea di combattimento e arretrano quando un soldato si avvicina, le macchine d'assedio tirano prima a torri e forti, e le spie lavorano da sole: sorvegliano le caserme, poi danno fuoco agli edifici meno protetti.
- **Il livello più alto:** risparmia cibo, legna e oro per il prossimo edificio del suo piano e per le ricerche più importanti (Legione di non morti, Evocare Abaddon, Evocare l'Arcangelo, Crociata, Bombarda, Polvere da sparo, Razzi da guerra), intanto estrae più oro, e costruisce l'osservatorio e l'Arcanum che servono alla Legione di non morti. Così, nelle partite lunghe, schiera prima le sue unità più forti.
- **Incursioni:** i suoi incursori puntano prima i monaci del nemico, perché curano i feriti, poi i contadini. I suoi arcieri arretrano davanti ai soldati che si avvicinano troppo, poi tornano a tirare.
- **Inverno:** con le stagioni e i contadini che svernano al chiuso, nel tardo autunno calcola quanti coltivatori le servono per avere 1,5 volte il cibo che consuma, e manda gli altri a tagliare legna fino a primavera ([i contadini d'inverno](peasant-lodging.md#winter)).
- **Le sue colonie:** tiene da parte l'oro che serve al maniero di una colonia o al suo castello, e lo estrae apposta ([l'IA in mare](#the-ai-at-sea)).
- **Attacchi notturni:** se i contadini dormono al chiuso e si sono ritirati per la notte (i suoi, e quindi anche quelli dei nemici), non manda incursioni contro i contadini, ma attacca prima e con un vantaggio minore.
- **Costruzioni:** tiene i suoi cantieri a circa 275 m dal palazzo di un nemico e non fonda villaggi su terreni che i suoi contadini non possono raggiungere a piedi.
- **Diplomazia:** ha memoria. Ciò che perde per mano di un giocatore lascia un rancore (due volte più profondo se di lui si fidava), e i tributi di un giocatore lasciano gratitudine; entrambi svaniscono nel giro di qualche minuto. Un rancore profondo porta alla guerra e attira i suoi attacchi; la fiducia porta offerte di pace e alleanze, e se si fida abbastanza di te accetta le tue offerte. Un generale sleale può rompere un'alleanza con qualcuno di cui non si fida ([diplomazia](diplomacy.md)).

## L'IA in mare <!-- #the-ai-at-sea -->

> **wkbai.** L'IA dell'originale non usa mai le navi.

Ogni IA (gli script Kingmaker, l'IA aggressiva, un'IA Lua e l'IA dei ministeri) legge la mappa. Quando tra lei e i suoi nemici c'è dell'acqua e il mare è la via più breve o l'unica, costruisce un [porto](../buildings/dock-wood.md), crea [cocche](../units/cog.md) e navi da guerra, traghetta gli eserciti, li sbarca su una riva sicura, li riunisce e attacca. Le sue navi da guerra combattono quelle nemiche, attaccano i porti nemici e bombardano la costa.

- **Colonie:** un'IA può insediarsi su altre isole per sfruttarne le risorse. O costruisce sull'isola un maniero suo, dove le è permesso e l'isola ha abbastanza da ripagarlo, o apre una linea di rifornimento via mare: il carretto del villaggio dell'isola fino a un porto, una cocca fino al porto di casa, un carretto fino al maniero ([linee di rifornimento](../commands/set-up-oversea-supply-route.md)).
- **Coloni in mare:** salgono su una cocca che si è fermata vicino a loro, e la cocca si accosta alla riva per quelli che ancora aspettano; se non può, sono loro a raggiungere a piedi la riva lì accanto. Le navi da guerra accompagnano la cocca dei coloni, e se presso un'isola sono andati perduti dei coloni, nessuno ci torna senza due navi da guerra.
- **Un castello prima del solito:** dove un'isola vale un maniero ma l'IA non può ancora costruirlo, costruisce l'edificio che sblocca il mastio e poi quello che sblocca il castello, secondo le regole del gioco; quello del castello aspetta finché non c'è l'oro per pagarlo.
- **I salvataggi** conservano le navi, i traghetti e le colonie di ogni IA (e le missioni in mare dell'IA dei ministeri), quindi una partita caricata riprende da lì.
- **Mappe con isole:** come nell'originale, «Tre isole» e «Quattro isole» non accettano ancora generali IA nella sala.

![L'elenco dei giocatori della sala con tre generali IA di livelli diversi](shot:mech-ai-lobby)
