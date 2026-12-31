---
title: Installare e avviare wkbai
order: 2
translation-of: b524ee2ffbae
---

# Installare e avviare wkbai <!-- #installing-and-starting-wkbai -->

wkbai è un nuovo motore per *Warrior Kings: Battles*. Non contiene un gioco proprio: legge mappe, modelli, suoni e regole dalla tua copia del gioco.

## Che cosa ti serve <!-- #what-you-need -->

- **La tua copia di *Warrior Kings: Battles*.** A wkbai serve il suo file `data.bcp`. wkbai non modifica mai la cartella del gioco: si limita a leggerla.
- **Windows a 64 bit.** Per ora wkbai gira solo su Windows.
- **Una scheda grafica e un driver per Direct3D 12 o Vulkan.** wkbai disegna con uno dei due (vedi [Renderer](options/system.md#renderer)).
- **Per il ray tracing (facoltativo):** una scheda grafica in grado di tracciare raggi dai suoi shader. Senza, le impostazioni in ray tracing tornano al metodo ordinario ([ray tracing](options/graphics/index.md#ray-tracing)).

## Che cosa contiene il pacchetto <!-- #whats-in-the-package -->

wkbai ha un programma d'installazione. Ti chiede dov'è il gioco e propone la copia di Steam, se la trova. Installa wkbai solo per il tuo utente di Windows, senza diritti di amministratore, di solito in `%LOCALAPPDATA%\Programs\wkbai`; rifiuta la cartella del gioco stesso. Nel menu Start trovi poi **wkbai** e **wkbai help** (queste pagine nel tuo browser).

La cartella di wkbai contiene:

- `wkbai.exe`, il programma, e i file DLL che gli servono;
- la cartella `redata`: i menu, gli script dell'interfaccia, le IA in Lua e questa guida;
- `LICENSE`, `README.md`, `THIRD-PARTY-NOTICES.md`, la cartella `licenses` e `SOURCE.txt`: le licenze e dove si trova il codice sorgente ([informazioni su wkbai](about.md)).

Se invece hai ricevuto wkbai come file zip, estrailo in una cartella a parte in cui puoi scrivere, per esempio tra i tuoi documenti, e avvialo da lì. In entrambi i casi, tieni insieme tutti questi file.

## Il primo avvio <!-- #the-first-start -->

Avvia **wkbai** dal menu Start, oppure `wkbai.exe` nella sua cartella. Al primo avvio wkbai:

1. **Cerca il gioco.** Se la cartella indicata nelle impostazioni non contiene `data.bcp`, cerca l'installazione Steam di *Warrior Kings: Battles*, nella cartella di Steam e in ogni cartella della libreria di Steam. Quando la trova, la ricorda.
2. **Capisce di quale gioco si tratta.** Una cartella con il programma di *Battles* o il suo `WKB_Plus.bcp` vale come *Warrior Kings: Battles*.
3. **Scrive il file delle impostazioni** `wkconfig.json` nella cartella da cui è stato avviato ([impostazioni senza menu](options/config-file.md)).
4. **Crea la tua cartella personale,** `%APPDATA%\wkbai`, per salvataggi, registrazioni, campagne e rapporti sugli arresti ([file e cartelle](files.md)).
5. **Riproduce il video introduttivo del gioco**, se è nella cartella del gioco, poi mostra il [menu principale](ui/frontend/main.md). Esc, Spazio, Invio o un clic sinistro saltano il video.

### La lingua <!-- #the-language -->

Se wkbai è fornito in più lingue, in una nuova installazione prende la lingua di Windows, purché la traduzione sia completa. Altrimenti, prima del menu principale compare **Scegli la lingua**: fai clic su una. Quelle con la dicitura «Incompleta: alcune parti sono in inglese» sono ancora in traduzione. Puoi cambiarla in qualsiasi momento in [Opzioni > Sistema > Lingua](options/system.md#language).

### Grafica e shader <!-- #graphics-and-shaders -->

Al primo avvio wkbai sceglie anche una [qualità grafica](options/graphics/quality.md#on-the-first-start) adatta alla tua scheda; il [benchmark](options/graphics/quality.md#benchmark) nelle opzioni trova la migliore con una misurazione.

Il primo avvio, e la prima volta che carichi una mappa, richiedono più tempo: wkbai prepara i suoi shader per la tua scheda grafica. Li conserva, quindi gli avvii successivi sono molto più rapidi. Dopo un aggiornamento del driver li prepara di nuovo.

Insieme alla finestra del gioco si apre una finestra di testo. Mostra che cosa sta facendo wkbai (il suo log). Lasciala aperta: se la chiudi, si chiude anche wkbai.

Poi regola il gioco come preferisci nelle [Opzioni](options/index.md), o passa subito alla [tua prima schermaglia](getting-started.md).

## Se wkbai non trova il gioco <!-- #when-wkbai-cant-find-the-game -->

Se il gioco non è in una cartella di Steam, wkbai dice che non riesce a trovare `data.bcp` e si chiude. In questo caso indicagli dov'è il gioco:

1. Chiudi wkbai.
2. Apri `wkconfig.json` (nella cartella di wkbai) con un editor di testo, come Blocco note.
3. Imposta `gamePath` sulla cartella del gioco, quella che contiene `data.bcp`. Scrivi due volte ogni barra rovesciata: `"gamePath": "D:\\Games\\Warrior Kings Battles",`
4. Salva il file e riavvia wkbai.

Puoi anche copiare `data.bcp` (con il resto della cartella del gioco) nella cartella di wkbai: il valore predefinito di `gamePath` è proprio la cartella di wkbai.

## Aggiornare wkbai <!-- #updating-wkbai -->

Ogni versione di wkbai ha due programmi d'installazione:

- **L'aggiornamento** (`…-update-x64.exe`) è piccolo: non include i suoni, che hai già. Trova da solo il wkbai installato. Se non può aggiornarlo, dice perché e non cambia nulla.
- **Quello completo** (`…-setup-x64.exe`) va bene per tutti. Mantieni la cartella che propone.

Prima chiudi wkbai. In entrambi i casi le tue impostazioni e la cartella del gioco restano come sono.

wkbai può [cercare nuove versioni](options/system.md#look-for-new-versions-once-a-day) e avvisarti nel menu principale.

Se hai wkbai come file zip, l'aggiornamento non funziona: estrai la nuova versione sopra la vecchia o in una nuova cartella. Salvataggi, registrazioni, campagne ed eserciti restano nella tua cartella personale, e ogni versione li trova. Se estrai in una nuova cartella e vuoi conservare le impostazioni, copiaci `wkconfig.json`.

> wkbai: il gioco originale ha un programma di avvio, «Game Starter.exe». wkbai non ne ha bisogno: nel suo menu principale ci sono tutte le opzioni e la [gestione delle mod](ui/frontend/mods.md).
