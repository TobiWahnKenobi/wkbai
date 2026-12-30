---
title: La schermata di gioco
order: 10
translation-of: b824286c97cd
---

# La schermata di gioco <!-- #the-in-game-screen -->

![L'intero schermo durante una schermaglia, con un contadino selezionato](shot:hud-overview)

Il campo di battaglia riempie la finestra. L'interfaccia sta lungo i bordi, così il centro resta libero.

## Le parti <!-- #the-parts -->

| Dove | Che cosa | Pagina |
|---|---|---|
| Lungo il lato superiore | **La barra superiore.** A sinistra: Impostazioni, Obiettivi della missione, Diplomazia globale, Diplomazia e Tributi. A destra: il tuo colore, la popolazione, il cibo, la legna e l'oro. | [Barra superiore](top-bar.md) |
| Sotto la barra superiore, a sinistra | **La riga della velocità:** la velocità di gioco, o «In pausa». | [Barra superiore](top-bar.md#game-speed-line) |
| Sotto la barra superiore, a destra | **La riga del tempo:** ora del giorno, stagione, tempo e temperatura, quando sono attivati. | [Barra superiore](top-bar.md#weather-line) |
| In alto a destra, sotto le risorse | **L'anemometro:** da dove viene il vento e quanto è forte, se nella partita c'è il vento. | [Barra superiore](top-bar.md#wind-gauge) |
| Sotto la barra superiore, al centro | **Gli avvisi:** notizie diplomatiche e tributi, nel colore del giocatore interessato. | [Chat e avvisi](chat.md#notices) |
| In alto a sinistra | **Il menu di costruzione** (se è selezionato un costruttore) o **i pulsanti di addestramento e ricerca** (se è selezionato un edificio). | [Pulsanti degli ordini](command-panel.md) |
| In basso a sinistra | **Il pannello di selezione:** l'unità o l'edificio selezionato che ruota nella sua finestra, i punti vita, il nome e i valori, con i pulsanti degli ordini lungo il bordo. | [Pannello di selezione](selection-panel.md) |
| In basso a sinistra, nel pannello di selezione | **Il disco delle formazioni** (se è selezionata una formazione). | [Pulsanti degli ordini](command-panel.md#formation-buttons) |
| In basso a destra | **La minimappa** con i suoi quattro pulsanti, e sopra i tubi delle **attività dei contadini**. | [Minimappa](minimap.md), [Attività dei contadini](peasant-activity.md) |
| A sinistra, a un decimo dell'altezza dall'alto | **Le righe della chat** (multigiocatore). | [Chat e avvisi](chat.md) |
| Sul campo di battaglia | Anelli della vita, barre della vita degli edifici, nomi degli eroi, cerchi di portata, bandiere degli ordini. | [Sul campo di battaglia](world-markers.md) |
| Ovunque | **Finestre:** testi e istruzioni del gioco, obiettivi della missione, finestre della diplomazia, statistiche e cronologia. | [Finestre di testo](text-windows.md), [Finestre della diplomazia](diplomacy-window.md), [Statistiche e cronologia](chronicle.md) |

Anche il puntatore del mouse cambia, a seconda di che cosa farebbe un clic destro: vedi [Cursori](cursors.md).

## Descrizioni comandi <!-- #tooltips -->

Tieni fermo il mouse per un attimo su un pulsante qualsiasi e compare una descrizione con il suo nome. I pulsanti degli ordini dicono perché in quel momento non si possono usare (per esempio «oro insufficiente»), con le parole dei dati di gioco.

## Nascondere l'interfaccia <!-- #hiding-the-interface -->

**F3** (azione [Mostra o nascondi l'interfaccia](../../controls/keys.md#windows-and-tools)) nasconde la barra superiore, i due pannelli in basso, la minimappa, i pulsanti degli ordini, le barre della vita e i nomi degli eroi. Premilo di nuovo per farli ricomparire. Le finestre aperte, come le statistiche, restano. È utile per catturare immagini o per guardare una battaglia.

## Quando l'interfaccia è bloccata <!-- #when-the-interface-is-locked -->

Durante alcune scene della campagna e dei tutorial (un'introduzione, un finale) lo script del livello disattiva l'interfaccia:

- la barra superiore e i pannelli scompaiono;
- il gioco non reagisce a clic e tasti, quindi non puoi selezionare, dare ordini o spostare la visuale;
- **Esc** apre comunque il menu di gioco, e la finestra della scena accetta ancora i clic, quindi il suo pulsante «OK» ti restituisce l'interfaccia.

Una registrazione non è mai bloccata.

## Fotogrammi al secondo <!-- #frames-per-second -->

Con **Mostra gli fps** attivato ([opzione](help:option/showFps)), un piccolo riquadro scuro sotto la riga della velocità mostra i fotogrammi al secondo e il tempo per fotogramma («60 FPS 16.40 ms (p99 18.20)»). Il secondo numero è il tempo medio per fotogramma; p99 è il tempo dei fotogrammi più lenti.

## Controllo da agente <!-- #agent-control -->

Quando un giocatore ha attivato il controllo da agente, tutti vedono in alto al centro una striscia dorata: «[AGENT] Controllo da parte di agenti attivo per:» e i nomi. Vedi [Strumenti per sviluppatori e trucchi](../../controls/developer-tools.md#agent-control).

## Dimensioni dello schermo <!-- #screen-size -->

L'interfaccia è pensata per una finestra larga almeno 1024 pixel. In una finestra più stretta la barra superiore si rimpicciolisce per starci. **Dimensioni dell'interfaccia**, nelle opzioni, ridimensiona tutta l'interfaccia per gli schermi ad alta risoluzione.

> wkbai: la disposizione è quella dell'originale, con aggiunte proprie di wkbai: le righe della velocità e del tempo, i nomi delle unità e i nemici uccisi, il ritratto che ruota, le barre della vita degli edifici e i conteggi colorati delle attività dei contadini.
