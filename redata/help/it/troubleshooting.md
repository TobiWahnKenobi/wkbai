---
title: Risoluzione dei problemi
order: 910
translation-of: 1d550d0ce6fb
---

# Risoluzione dei problemi <!-- #troubleshooting -->

Che cosa fare quando wkbai non si avvia, si vede male, è lento o si blocca.

## wkbai non si avvia <!-- #wkbai-doesnt-start -->

- **Il file «data.bcp» non è stato trovato:** wkbai non sa dov'è il gioco. Imposta `gamePath` in `wkconfig.json` ([installare wkbai](install.md#when-wkbai-cant-find-the-game)).
- **«Il file delle impostazioni wkconfig.json non è leggibile»:** il file delle impostazioni contiene un errore, spesso una virgola, una virgoletta o una parentesi graffa che manca dopo una tua modifica. Il messaggio dice dove. Correggilo, oppure elimina `wkconfig.json`: wkbai si avvia allora con le impostazioni predefinite e scrive un nuovo file. Perdi impostazioni e tasti, e wkbai cerca di nuovo il gioco.
- **Si chiude subito senza messaggi:** guarda il [log](#the-log) nella sua finestra di testo, e controlla che `wkconfig.json` non contenga errori come quelli descritti sopra.
- **Si avvia sulla scheda grafica sbagliata,** o non si avvia più da quando hai cambiato [Renderer](options/system.md#renderer): apri `wkconfig.json` e imposta `"diligentBackend": "d3d12"` (o `"vulkan"`) per scegliere il renderer, e `adapterIndex` per scegliere la scheda ([impostazioni senza menu](options/config-file.md#adapterindex)).

## Problemi grafici <!-- #graphics-problems -->

- **«Scheda grafica non disponibile»:** la scheda grafica si è fermata (il driver è stato reimpostato o la scheda si è bloccata) e wkbai non può continuare a disegnare: perciò lo segnala e si chiude, invece di interrompersi di colpo. Il log riporta il motivo indicato da Windows. Se succede di nuovo, abbassa le impostazioni grafiche o aggiorna il driver. (Direct3D 12.)
- **Problemi con un renderer** (zone nere, sfarfallio, un arresto durante il caricamento di una mappa): passa da Direct3D 12 a Vulkan o viceversa in [Opzioni > Sistema](options/system.md#renderer) e riavvia. Aggiorna anche il driver della scheda grafica.
- **Texture del terreno nere o sbagliate:** forse wkbai scambia il gioco per il primo *Warrior Kings*. Imposta `"gameVersion": 2` in `wkconfig.json` ([gameVersion](options/config-file.md#gameversion)).
- **Immagine sfocata su uno schermo ad alta risoluzione:** attiva [Piena risoluzione dello schermo (DPI alti)](options/system.md#full-display-resolution-high-dpi), e regola [Dimensioni dell'interfaccia](options/system.md#interface-size) se poi l'interfaccia è troppo piccola.
- **Immagini spezzate:** attiva [V-sync](options/system.md#v-sync).
- **Qualcosa è diverso dall'originale:** con [enhancedGraphics](options/config-file.md#enhancedgraphics) impostato su `false` il gioco è disegnato come nell'originale, senza gli effetti di wkbai.

## Il gioco è lento <!-- #the-game-runs-slowly -->

- Attiva [Mostra gli fps](options/system.md#show-fps) per vedere i fotogrammi al secondo.
- Abbassa prima le impostazioni grafiche più pesanti: [su un computer più lento](options/graphics/index.md#on-a-slower-computer) le elenca in ordine. L'[upscaling](options/graphics/anti-aliasing.md#upscaling-amd-fsr) dà il guadagno maggiore con la minima perdita.
- **Il primo avvio e il primo caricamento di una mappa sono lenti:** wkbai prepara una volta i suoi shader per la tua scheda grafica, e di nuovo dopo un aggiornamento del driver o una nuova versione di wkbai; con l'acqua su Ultra possono volerci diversi minuti. Gli avvii successivi sono molto più veloci.
- **Una mappa impiega molto a caricarsi:** [Estendi la mappa](options/graphics/terrain-grass.md#extend-map) crea le terre oltre il bordo della mappa, con Ultra in un tempo che arriva a circa 12 secondi. Con [Conserva le terre lontane sul disco](options/graphics/terrain-grass.md#keep-the-far-land-on-disk) la stessa mappa si carica più in fretta la volta dopo.
- **È la partita stessa a essere lenta** (le unità si muovono piano, la riga della velocità mostra meno della velocità scelta): il computer non riesce a tenere il passo della simulazione. È raro anche con otto giocatori; aiuta ridurre i generali IA.

## Quando wkbai si blocca <!-- #when-wkbai-crashes -->

wkbai scrive un rapporto sull'arresto e ti dice dov'è: un file `crash-<date>-<time>.dmp` nella cartella `crashes` della tua cartella personale, `%APPDATA%\wkbai\crashes` ([file e cartelle](files.md#your-own-folder)).

Per segnalare un arresto:

1. Annota che cosa stavi facendo: la mappa, la schermata, l'ultimo ordine.
2. Allega il file `.dmp` e il [log](#the-log).
3. Inviali al progetto wkbai; `SOURCE.txt` accanto a `wkbai.exe` dice dove si trova.

Il rapporto contiene lo stato del programma al momento dell'arresto, per il debugger di un programmatore. Non contiene file del gioco.

## Il log <!-- #the-log -->

La finestra di testo che si apre con wkbai mostra il suo log: che cosa carica, quale cartella del gioco e quali mod usa, i messaggi della ricerca di partite e gli errori. Se chiudi quella finestra, si chiude anche wkbai.

Per conservare tutto il log in un file, avvia wkbai da un prompt dei comandi nella sua cartella:

```
wkbai.exe > wkbai-log.txt
```

Il log va allora in `wkbai-log.txt` invece che nella finestra, fino all'istante di un arresto.

## Altri problemi <!-- #other-problems -->

- **Una mod dà problemi:** disattivala nella [schermata Mod](ui/frontend/mods.md), o torna all'**Ordine originale**.
- **I tasti non fanno quello che dovrebbero:** [Ripristina tutti](options/controls/keyboard.md#reset-all-to-defaults) nella pagina Tastiera.
- **Durante una scena della campagna non puoi fare clic né spostare la visuale:** il livello ha bloccato l'interfaccia per la sua scena ([quando l'interfaccia è bloccata](ui/hud/index.md#when-the-interface-is-locked)). Il pulsante della sua finestra la sblocca; Esc apre comunque il menu.
- **Gli invitati non riescono a unirsi alla tua partita:** una partita ospitata usa la porta di rete 1234, UDP ([hostPort](options/config-file.md#hostport)). Il tuo firewall deve lasciar passare wkbai. Via Internet, senza un servizio per trovare le partite, la porta deve raggiungere il tuo computer: può essere necessario inoltrarla nel router. Vedi [Multigiocatore](ui/frontend/multiplayer/index.md) e le opzioni [Online](options/online.md).
- **Un invitato sparisce dalla sala:** l'ospitante vede solo che la connessione dell'invitato è finita. Il [log](#the-log) sul computer dell'invitato dice perché, in una riga che comincia con `Lobby: left it:` (il pulsante Indietro, la mappa dell'ospitante non scaricata, invitato respinto).
- **La guida mostra riquadri invece delle immagini:** non sono ancora state catturate sul tuo computer ([usare la guida](using-help.md#the-help-window)).
