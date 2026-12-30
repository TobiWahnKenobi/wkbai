---
title: Menu
order: 20
translation-of: 1fc7ffee463d
---

# Menu <!-- #menus -->

I menu sono tutto ciò che vedi prima che cominci una partita e quando premi Esc mentre giochi. Usano la grafica, i caratteri e i suoni del gioco originale, disposti per gli schermi larghi di oggi.

![Il menu principale sul tramonto che scorre](shot:frontend-main)

## Le schermate <!-- #the-screens -->

| Schermata | A che cosa serve | Pagina |
|---|---|---|
| Menu principale | Il punto di partenza | [Menu principale](main.md) |
| Carica partita | Salvataggi e registrazioni | [Carica partita](load.md) |
| Campagna | Le tue campagne Kingmaker | [Campagna](campaign.md) |
| Mappa della campagna | Le province di una campagna | [Mappa della campagna](campaign-map.md) |
| Schermaglia | Una partita contro generali IA su qualsiasi mappa | [Sala della schermaglia](skirmish/index.md) |
| Multigiocatore | Ospitare, raggiungere o cercare partite in rete | [Multigiocatore](multiplayer/index.md) |
| Tutorial | Il tutorial interattivo e quattro lezioni | [Tutorial](tutorial.md) |
| Opzioni | Grafica, comandi, audio e altro | [Opzioni](../../options/index.md) |
| Mod | Attivare e disattivare le mod, stabilirne l'ordine | [Mod](mods.md) |
| Editor di mappe | Aprire una mappa per modificarla | [Editor di mappe](map-editor.md) |
| Editor dei generali IA | Creare generali IA tutti tuoi | [Editor dei generali IA](general-editor.md) |
| Riconoscimenti | Le persone dietro il gioco e wkbai | [Riconoscimenti](credits.md) |
| Menu di gioco | Pausa, salvare, caricare, ricominciare, uscire | [Menu di gioco](ingame-menu.md) |
| Salva con nome | Dare un nome a un salvataggio durante la partita | [Salva con nome](save.md) |

## Come funzionano i menu <!-- #how-the-menus-work -->

- **Pulsanti:** un clic su un pulsante acceso lo aziona. Un pulsante grigio non si può ancora usare; la sua pagina dice che cosa manca (scegliere una mappa, scrivere un nome e così via).
- **Elenchi:** un clic seleziona una riga, un doppio clic equivale al pulsante principale della schermata (Carica, Modifica, Unisciti). La rotella del mouse fa scorrere l'elenco. Se le righe non ci stanno tutte, sul bordo destro compare una barra di scorrimento: trascinala, oppure fai clic sulla guida sopra o sotto di essa.
- **Campi di testo:** fai clic su un campo per scriverci; la barretta lampeggiante mostra in quale campo finisce il testo. Backspace cancella, Invio conferma se la schermata ha un pulsante di conferma. Nei campi per i nomi, i caratteri che un nome di file non può contenere (`\ / : * ? " < > |`) vengono ignorati.
- **Schede:** la fila di schede in cima a una schermata passa da una pagina all'altra. Una scheda grigia non è ancora disponibile.
- **Esc** torna indietro di una schermata (nel menu principale non fa nulla). Nelle opzioni Esc equivale ad «Annulla».
- **Dimensioni:** i menu sono disegnati per una finestra di 1920 x 1080 e si adattano alla sua altezza, quindi hanno lo stesso aspetto a qualsiasi risoluzione. Nelle finestre larghe si vede più sfondo ai lati.

## Domande e messaggi <!-- #questions-and-messages -->

- **Domande:** prima di qualcosa che non si può annullare (uscire, eliminare, sovrascrivere, ricominciare) un riquadro dalla cornice dorata ti chiede **Sì** o **No**. Esc equivale a «No». Anche chiudere la finestra fa comparire una domanda: nel menu principale quella di «Esci», in partita aprendo il [menu di gioco](ingame-menu.md#exit-to-windows).
- **Messaggi:** un breve avviso, come «Partita salvata», compare per qualche secondo verso il fondo dello schermo e scompare da solo.

## Lo sfondo e la musica <!-- #the-background-and-music -->

- Il cielo al tramonto e la mappa dietro l'esercito scorrono lentamente; la mappa della campagna ha invece il mare.
- Ogni volta che nei menu non c'è musica, parte uno dei quattro brani del titolo dell'originale, scelto a caso. Anche qui valgono l'interruttore e il volume della musica che trovi in [Audio](../../options/sound.md).
- Prima del primo menu parte il video introduttivo dell'originale, se è nella cartella del gioco. Esc, Spazio, Invio o un clic lo saltano.

> wkbai: il gioco originale non ha le schermate Mod, Editor di mappe e Registrazioni, né la scheda «Stagioni e tempo»: sono proprie di wkbai. Anche la schermata delle opzioni è di wkbai, con molte più impostazioni dell'originale.

## Per chi crea mod <!-- #for-modders -->

Una mod può aggiungere schermate proprie e voci nel menu principale: gli script nella cartella `Lua\FrontEnd` della mod vengono eseguiti dopo i menu del gioco e vi accedono tramite la tabella `UI` (`UI.Screens`, `UI.push`, `MainMenuItems`).
