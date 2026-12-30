---
title: wkbai e il gioco originale
order: 5
translation-of: bca05b8546e3
---

# wkbai e il gioco originale <!-- #wkbai-and-the-original-game -->

wkbai fa girare *Warrior Kings: Battles* con un nuovo motore. Il gioco vero e proprio, con le sue mappe, unità, edifici e regole, viene dalla tua copia. Questa pagina riassume che cosa resta uguale, che cosa aggiunge wkbai e in che cosa è ancora diverso. Ogni punto rimanda alla sua pagina; nelle pagine, ciò che è proprio di wkbai è segnalato da una nota «wkbai».

## Che cosa resta uguale <!-- #what-stays-the-same -->

- **Le regole.** wkbai esegue gli script del gioco (i dati di gioco): costi, punti vita, danni, ricerche, allineamento, gli script Kingmaker dei generali IA e le condizioni di vittoria. Alcune correzioni sono tenute come patch accanto ai dati di gioco ([mod](mechanics/mods.md#what-a-mod-can-change)).
- **Le modalità di gioco:** schermaglia in modalità Normale e Valhalla, Pezzo del re, la [campagna](mechanics/campaign.md) Kingmaker, i [tutorial](ui/frontend/tutorial.md) e il multigiocatore.
- **L'interfaccia:** la disposizione, i menu, i pulsanti, i cursori e le finestre dell'originale ([la schermata di gioco](ui/hud/index.md)).
- **I tasti dell'originale,** come impostazione predefinita ([tasti](controls/keys.md)).
- **I salvataggi** sono scritti nel formato dell'originale, e quelli dell'originale si possono caricare ([salvataggi e registrazioni](mechanics/saves-and-replays.md)).
- **Le mod** fatte per l'originale, come WKB Plus, si caricano come nell'originale ([la schermata Mod](ui/frontend/mods.md)).
- **Con le aggiunte di wkbai disattivate** (niente stagioni, niente giorno e notte, impostazioni grafiche dell'originale) una partita si svolge come nell'originale.

## Che cosa aggiunge wkbai <!-- #what-wkbai-adds -->

**Grafica**

- Direct3D 12 o Vulkan, finestra di qualsiasi dimensione, schermi ad alta risoluzione ([Sistema](options/system.md)).
- Una visuale che abbraccia tutta la mappa, terre oltre il suo bordo, nuova acqua, fiumi che scorrono e cascate, scogliere dritte lungo la diagonale della griglia sulle mappe proprie di wkbai ([scogliere in diagonale](ui/editor/map-format.md#cliffs-across-the-diagonal)), nuvole, erba, ombre, luce dei fuochi e del cielo, ray tracing, anti-aliasing e upscaling ([grafica](options/graphics/index.md)).

**Il mondo**

- [Giorno e notte](mechanics/day-night.md) e [stagioni e tempo](mechanics/seasons-weather.md): neve, pioggia, piene, fiumi ghiacciati, fulmini e incendi boschivi; contadini che dormono di notte e svernano al chiuso ([i contadini di notte e d'inverno](mechanics/peasant-lodging.md)); pioggia che spegne gli edifici in fiamme; se vuoi, [nebbie che si stendono solo nelle valli, sulle coste o sulle cime](mechanics/seasons-weather.md#the-kinds-of-fog); [correnti dei fiumi](mechanics/water-and-currents.md) che trascinano le unità e le fanno nuotare. Tutto è disattivato finché non lo attivi nella sala. Con le stagioni, ogni mappa ha un [clima](mechanics/climate.md) che dipende dalla sua latitudine e dal suo territorio: da oceanico a subartico, desertico, monsonico, con la piena annuale di un'oasi fluviale.
- Un [vento](ui/frontend/skirmish/wind.md) che muove nuvole, pioggia, fumo, onde, alberi ed erba, alza le onde del mare, alimenta gli incendi, raffredda le unità e accelera o rallenta le barche. È attivo dall'inizio; si disattiva nella sua scheda della sala.
- [Alta e bassa marea](mechanics/tides.md) sul mare aperto: secche che affiorano con la bassa marea, unità tagliate fuori dall'acqua che sale, barche in secca. Attiva dall'inizio, nella stessa scheda.
- La nebbia di guerra ricorda gli alberi come li hai visti l'ultima volta ([nebbia di guerra](mechanics/fog-of-war.md#trees)).

**In partita**

- Puoi cambiare ogni tasto, e ogni azione ha due tasti ([Tastiera](options/controls/keyboard.md)).
- Partite più grandi: fino a 10.000 persone per giocatore ([Limite di popolazione](ui/frontend/skirmish/settings.md#population-limit)) e una ricerca dei percorsi veloce, così le partite a otto restano fluide.
- Qualsiasi velocità di gioco: ogni pressione la dimezza o la raddoppia ([barra superiore](ui/hud/top-bar.md)).
- [Storia delle unità ed eroi](mechanics/unit-history.md), [statistiche e cronologia](ui/hud/chronicle.md), barre della solidità degli edifici e nomi degli eroi.
- [Registrazioni](ui/hud/replay-controls.md) di partite intere da rivedere, con una barra di avanzamento che segna le battaglie.

**Avversari**

- Nuove scelte per i generali IA: IA aggressiva, IA dei ministeri e IA in Lua ([avversari IA](mechanics/ai-opponents.md)).
- [Controllo da agente](options/agent-control.md): un programma sul tuo computer può giocare al posto tuo, in modo visibile a tutti.

**Menu e strumenti**

- Una [schermata Mod](ui/frontend/mods.md) con un ordine di caricamento a tua scelta, un [Editor di mappe](ui/frontend/map-editor.md), l'[Editor dei generali IA](ui/frontend/general-editor.md) e questa guida.
- [Un formato di mappa proprio](ui/editor/map-format.md): cartelle di mappa che conservano le modifiche fatte a mano dall'autore, laghi in qualsiasi numero e velocità dei fiumi, con strumenti per importare le mappe dell'originale, elencare che cosa si può mettere su una mappa e descriverne una, e un server per gli assistenti IA che progettano mappe.
- [Molte più opzioni](options/index.md).
- Un multigiocatore con un proprio gioco in rete, un elenco delle partite locali, password, spettatori, la possibilità di unirsi a partite in corso e l'IA che sostituisce chi esce ([Multigiocatore](mechanics/multiplayer.md)).

## Non ancora come nell'originale <!-- #not-yet-as-in-the-original -->

Il lavoro su wkbai continua. In questa versione:

- **Gioco online:** il servizio GameSpy dell'originale non esiste più. wkbai ha un proprio gioco in rete e non può giocare contro il gioco originale ([Multigiocatore](mechanics/multiplayer.md)).
- **Trucchi:** i codici dell'originale, da scrivere in chat, non esistono. wkbai ha invece una modalità trucchi nella sala della schermaglia ([Modalità trucchi](ui/frontend/skirmish/weather.md#cheat-mode)).
- **Le campagne** sono conservate in file propri di wkbai: i profili di campagna dell'originale non si possono caricare ([Campagna](ui/frontend/campaign.md)).
- **Movimento:** tutte le unità di terra seguono le stesse regole sul terreno ([movimento e terreno](mechanics/movement.md)).
- **Voci:** le unità non rispondono a voce quando le selezioni ([selezione](controls/selection.md)).
- **Travestimenti:** la descrizione di un'unità travestita dice che cos'è davvero ([travestimenti e spie](mechanics/disguises-and-spies.md)).
- **Salvataggi:** il piano in corso dell'IA riparte da capo dopo il caricamento ([salvataggi e registrazioni](mechanics/saves-and-replays.md#not-kept-by-a-save)).
- **Impostazioni iniziali della sala:** Senza nebbia di guerra è disattivato all'inizio ([scheda Impostazioni](ui/frontend/skirmish/settings.md)).
