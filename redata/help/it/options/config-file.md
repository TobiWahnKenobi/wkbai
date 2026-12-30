---
title: Impostazioni senza menu
order: 90
translation-of: 479fcce2e1a5
---

# Impostazioni senza menu <!-- #settings-without-a-menu -->

Tutte le impostazioni sono in un solo file, `wkconfig.json`, nella cartella di wkbai ([file e cartelle](../files.md#wkbais-folder)): wkbai lo legge all'avvio e lo scrive quando premi OK nelle Opzioni. Viene scritto per intero o per niente, quindi un arresto anomalo o un'interruzione di corrente durante la scrittura lascia le impostazioni com'erano. Alcune impostazioni non hanno posto nei menu: servono a configurazioni insolite, o sono gestite dai menu stessi. Puoi modificarle nel file con un editor di testo mentre wkbai è chiuso. Un'impostazione assente dal file ha il suo valore predefinito.

Il file è in formato JSON: nomi tra virgolette, poi due punti e il valore, separati da virgole, per esempio `"introVideo": false,`.

## gamePath <!-- #gamepath -->

La cartella della tua installazione di *Warrior Kings: Battles*, da cui wkbai legge i file del gioco. Predefinito `"."`, la cartella in cui gira wkbai. Se in quella cartella non c'è `data.bcp`, wkbai cerca un'installazione Steam del gioco e vi imposta `gamePath` ([installare wkbai](../install.md#the-first-start)). Scrivi ogni barra rovesciata due volte: `"D:\\Games\\Warrior Kings Battles"`.

## gameVersion <!-- #gameversion -->

Il gioco da cui provengono i file: `2` per *Warrior Kings: Battles*, `0` per l'originale *Warrior Kings*. wkbai lo imposta al primo avvio: una cartella con il programma di *Battles* o il suo `WKB_Plus.bcp` è *Battles*. Se il terreno appare con texture nere o sbagliate, controlla che sia `2`.

## userPath <!-- #userpath -->

La tua cartella personale, dove finiscono salvataggi, registrazioni, campagne e rapporti sugli arresti anomali. Se manca (predefinito), è `%APPDATA%\wkbai`. Vedi [file e cartelle](../files.md#your-own-folder).

## enhancedGraphics <!-- #enhancedgraphics -->

`true` (predefinito): il renderer migliorato di wkbai, necessario a ogni opzione grafica che va oltre quelle dell'originale. `false`: il gioco disegnato come lo disegna l'originale. Ha effetto dopo il riavvio.

## adapterIndex <!-- #adapterindex -->

La scheda grafica da usare quando il computer ne ha più di una, indicata con il suo numero (0, 1, ...). Predefinito `-1`: sceglie il sistema.

## windowWidth e windowHeight <!-- #windowwidth-and-windowheight -->

Le dimensioni della finestra nella [modalità schermo](system.md#display-mode) Finestra, in pixel. Predefinito 1280 x 720.

## ssaoRadius <!-- #ssaoradius -->

Fin dove arriva l'[occlusione ambientale](graphics/shadows-light.md#ambient-occlusion), in unità: predefinito 2,5. La sua intensità è nelle Opzioni ([Intensità dell'occlusione ambientale](graphics/shadows-light.md#ambient-occlusion-strength)).

## fogOfWarBrightness <!-- #fogofwarbrightness -->

Quanto è luminosa, sotto la [nebbia di guerra](help:mechanic/fog-of-war), la terra esplorata che in questo momento nessuna tua unità vede: da 0 (nera) a 1 (luminosa come la terra in vista). Predefinito 0,55.

## stainedGlass <!-- #stainedglass -->

`true` (predefinito): la vetrata del pannello in basso a sinistra è disegnata come vetro vero che rifrange la luce. `false`: come l'immagine piatta dell'originale.

## skyLight <!-- #skylight -->

`true` (predefinito): con [Riflessi di luce sui modelli](graphics/models.md#model-highlights) attivato, la luce intorno ai modelli e i loro riflessi prendono i colori del cielo.

## skyMultiScatterFix <!-- #skymultiscatterfix -->

`true` (predefinito): con il [modello del cielo Fisico](graphics/sky-weather.md#sky-model), il cielo è azzurro chiaro a mezzogiorno e più blu all'alba e al tramonto. `false`: il cielo delle versioni precedenti, blu scuro a mezzogiorno. La foschia, i riflessi e la luce del cielo sono uguali in entrambi i casi.

## modelSpecular <!-- #modelspecular -->

Con Riflessi di luce sui modelli: quanto sono intensi i riflessi sui modelli. Predefinito 1.

## terrainOriginalLight <!-- #terrainoriginallight -->

`true` (predefinito): i pendii rivolti dalla parte opposta al sole restano sempre almeno un po' illuminati, come nell'originale. Vale quando [Luce dal cielo](graphics/shadows-light.md#light-from-the-sky) non è in uso.

## chimneySmoke <!-- #chimneysmoke -->

`true` (predefinito): dai comignoli dei modelli HD che li hanno sale il fumo.

## drips <!-- #drips -->

`true` (predefinito): dai modelli HD che lo prevedono cadono gocce d'acqua.

## forest <!-- #forest -->

`true` (predefinito): gli alberi fermi sono conservati e disegnati dalla scheda grafica, molto più in fretta sulle mappe con grandi foreste ([alberi al vento](graphics/terrain-grass.md#trees-in-the-wind)). `false`: ogni albero è disegnato alla vecchia maniera, uno per uno.

## introVideo <!-- #introvideo -->

`true` (predefinito): prima del menu principale parte il filmato introduttivo dell'originale, se è nella cartella del gioco. `false`: si va dritti al menu.

## playerName <!-- #playername -->

Il tuo nome nelle partite multigiocatore; lo imposta la [schermata Multigiocatore](../ui/frontend/multiplayer/index.md#name).

## joinAddress <!-- #joinaddress -->

L'ultimo indirizzo a cui ti sei unito; lo imposta [Indirizzo ospitante](../ui/frontend/multiplayer/index.md#host-address) nella schermata Multigiocatore. Predefinito `localhost`.

## hostPort <!-- #hostport -->

La porta di rete usata da una partita ospitata, e quella interrogata dall'elenco delle partite locali: predefinito 1234. Gli invitati si uniscono poi con `address:port`.

## hostBind <!-- #hostbind -->

Per chi ospita: l'indirizzo di rete su cui accettare gli invitati, quando il computer ne ha più di uno. Predefinito: tutti.

## modsPath <!-- #modspath -->

La cartella in cui la [gestione delle mod](../ui/frontend/mods.md) cerca le cartelle delle mod. Predefinito `mods`.

## modAllowList <!-- #modallowlist -->

Per chi ospita con **Mod: solo quelle dell'ospitante**: le mod che gli invitati possono avere oltre a quelle dell'ospitante, come elenco dei nomi delle loro cartelle o dei loro id, per esempio `["BetterTrees", "hd-music"]`.

## gfxValidation <!-- #gfxvalidation -->

`true`: l'interfaccia grafica controlla ogni chiamata e segnala gli errori, molto più lentamente. Serve solo a trovare bug grafici. Predefinito `false`.

## madeSwimAnimations <!-- #madeswimanimations -->

`true` (predefinito): le unità senza un'animazione di nuoto propria ne ricevono una che wkbai ricava dalla loro camminata, e mentre nuotano sono disegnate a pelo d'acqua ([nuotare](../mechanics/water-and-currents.md#swimming)). `false`: non ne viene creata nessuna; chi nuota mostra la camminata, rallentata.

## editorSaveFormat <!-- #editorsaveformat -->

Il formato in cui salva l'[editor di mappe](../ui/editor/saving.md#save-map). Se manca (predefinito): la cartella di mappa propria di wkbai, `saved\Maps\<name>.wkbai`. `"original"`: i file del gioco originale, cioè un livello `.lvl` e una mappa `.bcm`, come salvavano le versioni precedenti di wkbai ([il formato originale](../ui/editor/saving.md#saving-in-the-original-format)).

## hiddenWindow <!-- #hiddenwindow -->

`true`: il gioco apre la sua finestra nascosta. Disegna comunque, e le schermate dei test delle prestazioni vengono scattate, ma sullo schermo non appare nulla; serve agli strumenti che creano immagini delle mappe. Predefinito `false`.

## windowTitle <!-- #windowtitle -->

Un nome aggiunto al titolo della finestra, mostrato come `wkbai - <name>`, per distinguere più partite aperte insieme. Se manca: il nome nella variabile d'ambiente `WKBAI_TITLE`, se è impostata; altrimenti il titolo è solo `wkbai`.

## Gestite dai menu <!-- #kept-by-the-menus -->

Nel file ci sono anche queste, scritte dai rispettivi menu: `graphicsPreset` e `graphicsPresetVersion` (la [qualità grafica](graphics/quality.md) con cui sono state salvate le impostazioni, per gli aggiornamenti futuri; cambiarle qui ora non fa nulla), `graphicsPresetNote` (dopo un aggiornamento che ha cambiato Ultra: una nota che la pagina Qualità deve ancora mostrare, una volta sola), `keyBindings` (la pagina [Tastiera](controls/keyboard.md)), `matchmaking` (la pagina [Online](online.md); per il server stesso: [Ospitare un server Nakama](../multiplayer/nakama-server.md)), `disabledMods` e `modLoadOrder` (la [schermata Mod](../ui/frontend/mods.md)) e `agentControl` (la pagina [Controllo da agente](agent-control.md)). Ogni altra voce delle Opzioni è salvata con un nome proprio; il suo id nella guida (`option/<name>`) contiene quel nome.
