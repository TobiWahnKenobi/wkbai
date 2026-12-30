---
title: Mod
order: 230
translation-of: dc624d97d3bb
---

# Mod <!-- #mods -->

Una mod aggiunge file al gioco o ne sostituisce alcuni. wkbai legge le regole dai dati di gioco, quindi una mod può cambiare quasi tutte le regole descritte in queste pagine. Come attivare e disattivare le mod è spiegato in [la schermata Mod](help:ui/frontend/mods).

## Che cosa può cambiare una mod <!-- #what-a-mod-can-change -->

| Tipo | Che cosa cambia |
|---|---|
| **I dati di gioco** (`Warrior Kings Game Set\*.cpp`, `.gsf`) | le regole: unità, edifici, costi, punti vita, danni, ricerche, consumo di cibo, allineamento, vittoria, gli script dell'IA |
| **Mappe e livelli** | nuove mappe, livelli di campagna, scenari; anche le [cartelle di mappa](../ui/editor/map-format.md) proprie di wkbai, nella cartella `Maps` della mod |
| **Modelli, texture, suoni, musica** | l'aspetto e il suono delle cose (wkbai accetta anche texture `.png`, `.dds` e `.ktx2` di qualsiasi dimensione al posto delle originali) |
| **Script Lua** | i menu e l'interfaccia di gioco; nuove voci di menu e nuove schermate |
| **Campagne** (`Campaigns\<id>\campaign.json`, formato 3) | nuove campagne accanto a Kingmaker, o Kingmaker modificata ([creare campagne e missioni](campaigns-and-missions.md)) |
| **Testi** (`Languages\Add\<name>.txt`, formato 3) | nuove righe dei testi del gioco, o righe modificate, tramite chiave (sotto) |
| **IA Lua** (`LuaAI\<name>.lua`) | nuovi giocatori IA, da scegliere per ogni posizione nella sala ([avversari IA](ai-opponents.md)) |

- Una mod contiene solo i propri file. Un file con lo stesso percorso di un file del gioco lo sostituisce.
- Le tabelle dei costi e dei punti vita di questa guida leggono i dati di gioco caricati, quindi mostrano i numeri della mod.
- **Le correzioni di wkbai ai dati di gioco** stanno in una cartella di patch (`Warrior Kings Game Set\wkbai patches`) che viene caricata dopo i dati di gioco. Una mod può sostituire una patch con una sua copia o aggiungerne altre. Le patch attuali correggono il finale di Re della collina, fanno sì che i fulmini scalfiscano soltanto gli edifici, aggiungono il bonus invernale dell'artigianato e fanno in modo che la neve sul tetto protegga un edificio dal fuoco (`Snow and Fire.cpp`, [pioggia e neve sugli edifici in fiamme](seasons-weather.md#rain-and-snow-on-burning-buildings)).
- WKB.exe conosce qualche decina di parole chiave per gli script che nessuno script originale usa. wkbai le supporta tutte, quindi le mod scritte per l'originale che le usano funzionano.

## Sostituire modelli e texture <!-- #replacing-models-and-textures -->

wkbai legge più tipi di modelli e texture dell'originale, quindi una mod può portare una grafica nuova senza i vecchi strumenti del gioco.

- **Modelli glTF:** un file `X.glb` o `X.gltf` accanto a un modello del gioco `X.mesh3`, nello stesso percorso, viene disegnato al suo posto. Può stare in una mod o nella cartella `saved` della [tua cartella](../files.md#your-own-folder). Un modello glTF ha al massimo 65.535 vertici e nessuna animazione propria, e conserva i punti di aggancio del modello originale (bandiere, fumo, il posto in cui compaiono le nuove unità).
- **Esportare i modelli del gioco:** `"exportGltf": ["Warrior Kings Game Set\\Buildings\\Manor"]` in `wkconfig.json` scrive ogni modello di quella cartella e delle sue sottocartelle (o un singolo `.mesh3` indicato lì) come file `.glb` nella cartella `exported` della tua cartella, nel suo stesso percorso. Poi wkbai si chiude. In seguito togli di nuovo l'impostazione. Modifica un modello esportato e mettilo in `saved`, nello stesso percorso, per provarlo, per esempio `saved\Warrior Kings Game Set\Buildings\Manor\Fully Built\DEFAULT.glb`.
- **Mappe dei materiali:** accanto a una texture `T.tga`, i file `T_albedo`, `T_normal`, `T_orm` (occlusione ambientale, ruvidità e metallicità) e `T_emissive` (luce propria, come quella delle finestre accese), ognuno `.png`, `.tga`, `.dds` o `.ktx2`, danno al renderer migliorato più dettagli per ogni modello che usa quella texture. Si vedono meglio con [Riflessi di luce sui modelli](../options/graphics/models.md#model-highlights) attivato. Una mappa `T_height` aggiunge il rilievo ([Parallax occlusion mapping](../options/graphics/models.md#parallax-occlusion-mapping-models)).

Quando le regole di una mod indicano un'immagine per il puntatore del mouse che la mod non contiene, wkbai usa il puntatore normale del gioco e lo segnala nel suo log.

## Mappe dei materiali per il terreno <!-- #material-maps-for-the-ground -->

Anche le immagini del terreno (`Maps\Map_Textures\<name>`, ognuna un atlante di 4 x 4 celle) possono avere mappe dei materiali, accanto all'immagine sostitutiva di una mod nella stessa cartella; ognuna può mancare:

- **`<name>_normal`:** le asperità della superficie come mappa delle normali (+z verso l'esterno, nella disposizione DirectX). Se manca, si usa come prima la mappa dei rilievi del gioco.
- **`<name>_orm`:** occlusione, ruvidità e metallicità, perché il terreno rifletta il sole e il cielo come i modelli. Se manca, il terreno è illuminato come prima.
- **`<name>_height`:** il rilievo per il [Parallax occlusion mapping](../options/graphics/terrain-grass.md#parallax-occlusion-mapping-terrain): il bianco è la superficie, il nero 12 cm più in basso.

Le mappe coprono l'intero atlante con la stessa disposizione dell'immagine, cella per cella. Sfoca e crea le mipmap all'interno di ogni cella, mai oltre il suo bordo, perché le celle sono immagini indipendenti. Vengono lette come dati lineari, non sRGB, e la mappa delle normali dovrebbe corrispondere alle pendenze della mappa delle altezze.

Le [transizioni generate](../ui/editor/map-format.md#generated-transitions) del terreno sono una miscela delle immagini così come vengono caricate, comprese quelle di una mod, e vengono rifatte al caricamento successivo quando una mod ne cambia una. Per rifarle tutte, elimina `saved\Maps\Map_Textures\Generated` nella tua cartella utente.

## Livelli che nominano ciò che manca nei dati di gioco <!-- #levels-that-name-what-the-game-set-lacks -->

Un livello fatto per altri dati di gioco, o per una mod non attiva, può dare ai suoi oggetti ordini o compiti che i dati di gioco con cui giochi non hanno. wkbai lo carica lo stesso:

- **Un ordine che i dati di gioco non hanno** viene tralasciato.
- **Un compito che non hanno** viene sostituito da quello proprio dell'ordine, se c'è, altrimenti viene tralasciato.

Un ordine del tutto privo di compiti, che i dati di gioco di una mod potrebbero definire, viene rifiutato quando lo si dà.

Ogni caso scrive nel log del gioco (la finestra della console, vedi [il log](../troubleshooting.md#the-log)) una riga che comincia con `WARNING:`, con l'oggetto e il nome. Se una mappa si comporta in modo strano, guarda prima lì: spesso vuol dire che una mod necessaria alla mappa è disattivata ([la schermata Mod](../ui/frontend/mods.md)).

## Ordine di caricamento <!-- #load-order -->

- **Ordine originale** (predefinito): come nel gioco originale, di ogni file vince la copia più recente, qualunque sia la mod o l'archivio che la contiene. Mod come WKB Plus contano su questo.
- **Un ordine scelto da te:** sposta una mod in su o in giù nella schermata Mod; da quel momento le mod più in basso nell'elenco prevalgono su quelle sopra.
- Il file `mod.json` di una mod può indicare le mod di cui ha bisogno. Una che manca è mostrata in rosso; la mod viene caricata lo stesso.

## Formato mod 3 <!-- #mod-format-3 -->

Il file `mod.json` di una mod dice per quale formato è fatta (`"wkbai": 3`). Il formato 3 aggiunge due cose:

- **Campagne:** `Campaigns\<id>\campaign.json` nella mod, con le sue missioni ([creare campagne e missioni](campaigns-and-missions.md)). La schermata Mod indica le campagne di una mod, e la schermata della campagna le elenca.
- **Testi tramite chiave:** un file `Languages\Add\<name>.txt`, scritto come il `Language.txt` del gioco (`KEY "text"`), viene unito ai testi del gioco: le chiavi nuove si aggiungono, e una chiave che il gioco ha già viene sostituita. Dai al file il nome della tua mod, perché i file con lo stesso nome si sostituiscono a vicenda come tutti i file del gioco. Un file che è per intero UTF-8 valido viene letto come UTF-8, qualsiasi altro come il testo del gioco stesso.

Le mod di formato 1 o 2, o senza formato, si caricano come prima. Una mod con un formato più recente di quello che il tuo wkbai sa leggere è segnata «fatta per un wkbai più recente» e viene caricata lo stesso.

## Le mod in multigiocatore <!-- #mods-in-multiplayer -->

Ogni computer carica da sé i dati di gioco e la mappa e, per impostazione predefinita, calcola anche l'intera partita ([lockstep](multiplayer.md)), quindi le regole devono coincidere:

- **Le mod di logica** (script dei dati di gioco, mappe, livelli e salvataggi) devono essere le stesse dell'ospitante.
- **Le mod solo estetiche** (modelli, texture, suoni, script dell'interfaccia) sono libere: ogni giocatore può usare le sue.
- **La scelta dell'ospitante** (impostazioni della sala): la stessa logica dell'ospitante (predefinita), l'ospitante invia agli invitati le sue mod di logica per questa partita, nessuna mod, o solo le mod dell'ospitante. A un invitato che non soddisfa la regola viene detto il motivo. Quando l'ospitante invia le sue mod, un invitato il cui computer non riesce a scriverne una (per esempio perché il disco è pieno) non viene ammesso con le mod a metà: il rifiuto della sala dice «Impossibile usare le mod dell'ospitante» e di quale file si tratta. Prima vengono eliminate le mod rimaste da una partita precedente.

![La schermata Mod con due mod attivate](shot:mech-mods-screen)
