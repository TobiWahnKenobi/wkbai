---
title: File e cartelle
order: 3
translation-of: 436a4a06c693
---

# File e cartelle <!-- #files-and-folders -->

wkbai usa tre cartelle. Legge la cartella del gioco, tiene le impostazioni accanto a sé e scrive tutto il resto in una cartella personale tua.

## La cartella del gioco <!-- #the-games-folder -->

È la cartella del tuo *Warrior Kings: Battles*, con il suo `data.bcp`. wkbai si limita a leggerla e non ci scrive mai. L'impostazione corrispondente è `gamePath` ([installare wkbai](install.md#when-wkbai-cant-find-the-game)).

Gli archivi (`.bcp`) accanto a `data.bcp` e la cartella `data` del gioco vengono letti come mod, come fa il gioco originale ([la schermata Mod](ui/frontend/mods.md)). Si possono caricare anche i salvataggi nella cartella `saved` del gioco.

## La cartella di wkbai <!-- #wkbais-folder -->

È la cartella in cui è installato wkbai, di solito `%LOCALAPPDATA%\Programs\wkbai`, o quella in cui l'hai estratto (per l'esattezza, la cartella da cui wkbai viene avviato):

- **`wkconfig.json`:** tutte le tue impostazioni, tasti compresi ([impostazioni senza menu](options/config-file.md)).
- **`mods`:** le cartelle delle tue mod, ciascuna con il suo `mod.json`. L'impostazione `modsPath` può indicare un'altra cartella.
- **`redata`:** i menu, gli script dell'interfaccia e le IA in Lua di wkbai, e questa guida. Lasciala com'è: un aggiornamento la sostituisce.

## La tua cartella personale <!-- #your-own-folder -->

`%APPDATA%\wkbai`: scrivilo nella barra degli indirizzi di una finestra di Esplora file per aprirla. Tutto ciò che wkbai scrive va qui:

| Cartella o file | Che cosa contiene |
|---|---|
| `saved\Save_Games` | i tuoi salvataggi ([Salva con nome](ui/frontend/save.md)) |
| `saved\Recordings` | le partite registrate, una cartella ciascuna ([salvataggi e registrazioni](mechanics/saves-and-replays.md)) |
| `saved\Campaigns` | le tue campagne ([Campagna](ui/frontend/campaign.md)), e le campagne create da te in cartelle proprie (`saved\Campaigns\<id>\campaign.json`, [creare campagne e missioni](mechanics/campaigns-and-missions.md)) |
| `saved\Armies` | gli eserciti del Valhalla che hai salvato ([Arruolamento](ui/frontend/skirmish/army.md)) |
| `saved\Warrior Kings Game Set\AI Generals` | i generali IA che hai creato ([Editor dei generali IA](ui/frontend/general-editor.md)) |
| `saved\Unlocked Levels.txt` | i livelli sbloccati da una campagna |
| `saved`, altre cartelle | le mappe che hai fatto nell'Editor di mappe e i file che sostituiscono quelli del gioco (vedi sotto) |
| `crashes` | rapporti sugli arresti anomali ([risoluzione dei problemi](troubleshooting.md#when-wkbai-crashes)) |
| `shadercache` | gli shader preparati per la tua scheda grafica; puoi eliminarla, wkbai li ricrea |
| `farlandcache` | le terre oltre il bordo della mappa, conservate sul disco ([Estendi la mappa](options/graphics/terrain-grass.md#keep-the-far-land-on-disk)); puoi eliminarla |
| `mapcache` | l'acqua, le coste e le zone allagabili di ogni mappa, calcolate una volta e conservate, così la mappa si carica più in fretta la volta dopo; al massimo 512 MB, le mappe non giocate da 90 giorni vengono tolte; puoi eliminarla, wkbai la ricrea (`"mapDataCache": false` in `wkconfig.json` la disattiva) |
| `help\shots` | le immagini mostrate da questa guida, una volta catturate |
| `HostMods` | le mod inviate da chi ospita una partita multigiocatore, solo per quella partita; alla fine wkbai le toglie |
| `chronicles` | le cronologie che hai esportato come Markdown o pagine web ([Esportare](ui/hud/chronicle.md#export)) |
| `exported` | i modelli esportati per creare mod ([mod](mechanics/mods.md#replacing-models-and-textures)) |
| `plugins` | i tuoi plugin per trovare partite e per l'upscaling, se ne hai (i file di AMD per [FSR 4](options/graphics/anti-aliasing.md#amd-fsr-4) vanno invece in `plugins\fsr4` nella cartella di wkbai) |
| `agent` | le immagini catturate da un programma che gioca con il [controllo da agente](options/agent-control.md) |
| `matchmaking.json` | l'identificativo di questo computer per trovare partite online |

**Un file in `saved` sostituisce il file del gioco con lo stesso percorso,** se non lo hanno né il gioco né una mod. Se ne servono anche le mod.

**Un altro posto:** l'impostazione `userPath` in `wkconfig.json` sposta altrove la tua cartella personale, per esempio `"userPath": "D:\\wkbai-files",`. wkbai usa allora quella cartella e non guarda più in `%APPDATA%\wkbai`.

**Da wkbre2:** un tempo wkbai si chiamava wkbre2. Al primo avvio wkbai copia una vecchia cartella `%APPDATA%\wkbre2` in `%APPDATA%\wkbai`. La vecchia cartella resta com'era.

## Copia di sicurezza <!-- #backing-up -->

Per mettere al sicuro le tue partite, copia la cartella `saved` della tua cartella personale e `wkconfig.json` dalla cartella di wkbai. Non serve copiare altro: le altre cartelle si ricreano da sole.
