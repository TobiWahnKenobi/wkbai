---
title: Sistema
order: 50
translation-of: d8e0cf03733d
---

# Sistema <!-- #system -->

La lingua, la finestra, l'interfaccia grafica e le dimensioni dell'interfaccia di gioco.

![La pagina Sistema](shot:options-system)

## Renderer <!-- #renderer -->

L'interfaccia grafica con cui disegna wkbai: **Direct3D 12** (predefinito) o **Vulkan**. L'aspetto è lo stesso; se una dà problemi con il tuo driver grafico, prova l'altra. Ha effetto dopo il riavvio.

## Lingua <!-- #language -->

La lingua dei menu, dei pannelli e dei messaggi di wkbai, ognuna scritta con il proprio nome. Un clic passa alla successiva, e si vede subito. Ci sono solo le lingue incluse nel tuo wkbai.

- **Anche i testi del gioco originale** (nomi, descrizioni, messaggi) vengono tradotti, se la tua copia del gioco è in inglese. I testi di una copia in un'altra lingua, e quelli delle mod, restano come sono.
- **La [cronologia](../ui/hud/chronicle.md#timeline)**, la sua esportazione, gli annunci, il registro degli eventi delle registrazioni, i nomi dei generali IA e i [nomi, età e nemici uccisi](../mechanics/unit-history.md) delle unità seguono anch'essi la lingua.
- **«Incompleta: alcune parti sono in inglese»:** alcuni testi non sono ancora tradotti e appaiono in inglese.
- **«Tradotto da una macchina»:** nessuno ha ancora controllato alcune delle traduzioni. Il file `redata\lang\TRANSLATING.md` nella cartella di wkbai spiega come dare una mano.
- **In multigiocatore** ogni giocatore ha la propria lingua. Ciò che i giocatori scrivono in chat resta come l'hanno scritto.

In una nuova installazione wkbai [sceglie la lingua o te la chiede](../install.md#the-language). Dopo cambia solo quando la cambi tu, non con un aggiornamento. Le impostazioni di un wkbai precedente, di quando non aveva ancora le lingue, restano in inglese finché non ne scegli un'altra.

Questa guida ha una scelta propria, la [lingua della guida](../using-help.md#the-help-window).

## Modalità schermo <!-- #display-mode -->

- **Finestra** (predefinito): una finestra che puoi spostare e ridimensionare.
- **Schermo intero senza bordi:** una finestra senza cornice grande quanto il desktop; passare ad altri programmi è rapido.
- **Schermo intero:** lo schermo passa al gioco, alla risoluzione del desktop.

Ha effetto subito.

## V-sync <!-- #v-sync -->

Attivato (predefinito): ogni fotogramma aspetta lo schermo, così l'immagine non si spezza mai e il gioco non supera la frequenza di aggiornamento dello schermo. Disattivato: i fotogrammi escono appena sono pronti; utile per misurare la velocità, ma l'immagine può spezzarsi.

## Limite di fotogrammi al secondo <!-- #frame-rate-limit -->

**Disattivato** (predefinito): il gioco disegna tanti fotogrammi al secondo quanti ne permettono il V-sync e il tuo computer. Da **30** a **240**: al massimo quel numero. Un limite più basso mantiene la scheda grafica più fresca e silenziosa e fa risparmiare energia, per esempio su un portatile. Se è attivo anche il V-sync, conta il più basso dei due. Ha effetto subito.

`"fpsLimit"` in wkconfig.json accetta qualsiasi valore da 10 a 1000, e 0 per disattivarlo. Il test delle prestazioni nelle opzioni gira senza il limite.

## Mostra gli fps <!-- #show-fps -->

Disattivato per impostazione predefinita. Attivato: i fotogrammi al secondo e i tempi dei fotogrammi appaiono nell'angolo in alto a sinistra.

## Piena risoluzione dello schermo (DPI alti) <!-- #full-display-resolution-high-dpi -->

Disattivato per impostazione predefinita. Su uno schermo che Windows ingrandisce (125%, 150% e così via):

- **Disattivato:** Windows ingrandisce la finestra di wkbai, quindi il gioco disegna alla risoluzione più bassa e appare meno nitido.
- **Attivato:** il gioco disegna alla vera risoluzione dello schermo, e viene invece ingrandita l'interfaccia (vedi Dimensioni dell'interfaccia).

Ha effetto dopo il riavvio.

## Dimensioni dell'interfaccia <!-- #interface-size -->

Quanto è grande l'interfaccia di gioco (pannelli, pulsanti, testo): **Automatico** (predefinito), oppure da **100%** a **200%**. Automatico usa l'ingrandimento dello schermo quando Piena risoluzione dello schermo è attivata, altrimenti 100%. I menu si adattano sempre all'altezza della finestra. Ha effetto dopo il riavvio.

## Cerca nuove versioni una volta al giorno <!-- #look-for-new-versions-once-a-day -->

Disattivato finché non dici di sì: wkbai lo chiede una volta, prima del menu principale. Attivato: una volta al giorno, quando compare il menu principale, wkbai legge da GitHub un piccolo file che indica la versione più recente. Se la tua è precedente, [te lo dice il menu principale](../ui/frontend/main.md#new-versions).

- **Non viene scaricato né installato nulla.** La nuova versione la prendi tu, dalla sua pagina.
- **Che cosa vede GitHub:** l'indirizzo IP del tuo computer e il nome «wkbai», nient'altro su di te.
- **Senza connessione** non succede nulla, e wkbai riprova al prossimo avvio.
- **In grigio:** il tuo wkbai è arrivato senza questa funzione, per esempio da Nexus Mods, le cui regole non la consentono senza chiedere prima. In quel caso non chiede e non cerca mai.

> wkbai: tutte queste impostazioni sono proprie di wkbai.
