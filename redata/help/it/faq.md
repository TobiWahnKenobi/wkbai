---
title: Domande e risposte
order: 920
translation-of: aec137de788a
---

# Domande e risposte <!-- #questions-and-answers -->

Risposte brevi alle domande più comuni, ciascuna con un link alla spiegazione completa.

## Per cominciare <!-- #getting-started -->

**Mi serve il gioco originale?**
Sì. wkbai non contiene nessuna parte di *Warrior Kings: Battles*; legge i file della tua copia ([installare wkbai](install.md)).

**wkbai modifica la cartella del gioco?**
No. Si limita a leggerla. Salvataggi, impostazioni e tutto il resto vanno nella cartella di wkbai e nella tua cartella personale ([file e cartelle](files.md)).

**Funziona su Linux o su Mac?**
Non ancora: per ora wkbai gira solo su Windows a 64 bit.

**Perché il primo avvio è così lento?**
wkbai prepara una volta i suoi shader per la tua scheda grafica e li conserva. Gli avvii successivi sono molto più rapidi ([risoluzione dei problemi](troubleshooting.md#the-game-runs-slowly)).

**Come torno alle impostazioni predefinite?**
Chiudi wkbai ed elimina `wkconfig.json` nella sua cartella. Perdi anche i tuoi tasti, e wkbai cerca di nuovo il gioco ([risoluzione dei problemi](troubleshooting.md#wkbai-doesnt-start)).

## Giocare <!-- #playing -->

**Da dove comincio?**
Dalla [tua prima schermaglia](getting-started.md), o dai [tutorial](ui/frontend/tutorial.md).

**Come trovo aiuto su un pulsante o un'unità?**
Portaci sopra il cursore e premi F1, oppure fai clic destro e scegli Guida ([usare la guida](using-help.md)).

**Posso cambiare i tasti?**
Sì, tutti, con due tasti per azione ([Tastiera](options/controls/keyboard.md)).

**Posso caricare i miei salvataggi del gioco originale?**
Sì. wkbai legge e scrive i salvataggi nel formato dell'originale ([salvataggi e registrazioni](mechanics/saves-and-replays.md)).

**Posso continuare una campagna cominciata nel gioco originale?**
No. wkbai conserva le campagne in file propri e non può leggere i profili dell'originale ([Campagna](ui/frontend/campaign.md)).

**Perché è notte? Perché i miei campi sono spogli?**
Hai attivato il giorno e la notte o le stagioni nella [scheda Stagioni e tempo](ui/frontend/skirmish/weather.md) della sala. All'inizio sono disattivati. Vedi [giorno e notte](mechanics/day-night.md) e [stagioni e tempo](mechanics/seasons-weather.md).

**Perché i miei contadini smettono di lavorare la sera?**
Con il giorno e la notte attivi possono dormire al chiuso di notte, e i coltivatori possono passare l'inverno al riparo ([i contadini di notte e d'inverno](mechanics/peasant-lodging.md)).

**Ci sono dei trucchi?**
Non i codici da chat dell'originale. In una schermaglia puoi attivare la [Modalità trucchi](ui/frontend/skirmish/weather.md#cheat-mode), che apre gli [strumenti per sviluppatori e trucchi](controls/developer-tools.md). In multigiocatore non è mai disponibile.

**Posso rendere il gioco più veloce o più lento?**
Sì, con + e − del tastierino numerico: ogni pressione raddoppia o dimezza la velocità ([barra superiore](ui/hud/top-bar.md)).

**Posso rivedere una partita?**
Attiva Registra partita nelle impostazioni della sala prima di cominciare, poi apri Carica partita > Registrazioni ([salvataggi e registrazioni](mechanics/saves-and-replays.md#recordings)).

## Avversari e multigiocatore <!-- #opponents-and-multiplayer -->

**I generali IA sono troppo passivi, o troppo forti. Che cosa posso cambiare?**
Il loro livello, IA aggressiva, l'IA dei ministeri o un'IA in Lua, nella sala ([avversari IA](mechanics/ai-opponents.md)).

**Posso giocare contro chi ha il gioco originale?**
No. wkbai ha un proprio gioco in rete; il servizio online dell'originale, GameSpy, non esiste più ([Multigiocatore](mechanics/multiplayer.md)).

**Come gioco via Internet?**
Ospita una partita e dai il tuo indirizzo ai tuoi amici, oppure usa un server per trovare le partite ([Multigiocatore](ui/frontend/multiplayer/index.md), [opzioni Online](options/online.md), [ospitare un server Nakama](multiplayer/nakama-server.md)).

## Mod e aspetto <!-- #mods-and-the-look -->

**Posso usare mod come WKB Plus?**
Sì. wkbai le carica come fa l'originale, e nella sua schermata Mod puoi attivarle, disattivarle e metterle in ordine ([Mod](ui/frontend/mods.md)).

**Può avere l'aspetto dell'originale?**
Sì. Imposta `enhancedGraphics` su `false` in `wkconfig.json` ([impostazioni senza menu](options/config-file.md#enhancedgraphics)), oppure metti le opzioni grafiche sul livello Originale ([grafica](options/graphics/index.md)).

**Il mio computer è lento. Che cosa conviene abbassare?**
[Su un computer più lento](options/graphics/index.md#on-a-slower-computer) elenca le impostazioni a partire da quelle che aiutano di più.

## Problemi <!-- #problems -->

**wkbai si è bloccato. E adesso?**
Ha salvato un rapporto sull'arresto e ti ha detto dove. Vedi [quando wkbai si blocca](troubleshooting.md#when-wkbai-crashes).

**wkbai è fatto dagli autori del gioco?**
No. È un progetto indipendente di appassionati, non affiliato a Black Cactus Games né ai titolari dei diritti di *Warrior Kings* ([informazioni su wkbai](about.md)).
