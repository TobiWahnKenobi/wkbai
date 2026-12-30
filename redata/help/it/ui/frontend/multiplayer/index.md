---
title: Multigiocatore
order: 55
translation-of: 306fee31b5f6
---

# Multigiocatore <!-- #multiplayer -->

Gioca con altre persone in una rete locale o su Internet. Da qui ospiti una nuova partita su una mappa, ospiti un salvataggio per continuarlo, ti unisci a una partita tramite il suo indirizzo o ne scegli una dall'elenco di quelle offerte.

![La schermata Multigiocatore, scheda Cerca partite](shot:frontend-multiplayer-games)

## Le schede <!-- #the-tabs -->

- **Nuova partita:** ospitare una nuova partita su una mappa.
- **Carica partita:** ospitare un salvataggio per continuare a giocarlo.
- **Cerca partite:** le partite ospitate da altri, per unirti a una.

## Nuova partita <!-- #new-game -->

L'elenco delle mappe, come nella [sala della schermaglia](../skirmish/settings.md#the-map-list). Scegline una, scrivi il tuo nome e premi **Crea**.

![La schermata Multigiocatore, scheda Nuova partita](shot:frontend-multiplayer)

## Carica partita <!-- #load-game -->

I salvataggi. Scegline uno e premi **Crea**: si apre la [sala della partita salvata](mpload.md), dove decidi chi gioca al posto di ogni giocatore salvato.

## Cerca partite <!-- #find-games -->

Le partite offerte, raggruppate in base a dove sono state trovate: prima la rete locale, poi ogni servizio di ricerca partite online con il suo nome. Un'intestazione dice se un servizio è disattivato, se l'accesso è ancora in corso o se non è riuscito, e perché. L'elenco si aggiorna ogni cinque secondi. Un servizio online richiede un server Nakama: vedi [Ospitare un server Nakama](../../../multiplayer/nakama-server.md).

Per ogni partita vedi:

- **Partita:** il suo nome.
- **Mappa:** la mappa su cui si gioca.
- **Giocatori:** quanti giocatori ci sono e quanti posti ha; «+n spettatori» se si può entrare per guardare.
- **Lucchetto:** «protetta» se serve una password.
- **Mod:** le mod dell'ospitante, in verde se le tue vanno bene, in rosso se non vanno bene. «altra versione» se l'ospitante usa un'altra versione di wkbai.
- **Ping:** quanto impiega un messaggio per andare all'ospitante e tornare.
- L'ultima colonna: **in sala** (non ancora iniziata) o **in corso** (puoi comunque unirti a una partita in corso se c'è un posto libero, o guardarla).

A una partita in grigio non ci si può unire; se la selezioni, in fondo alla schermata leggi il motivo. Fai doppio clic su una partita per unirti.

## Nascondi piene e Nascondi protette <!-- #hide-full-and-hide-locked -->

I due interruttori rotondi sopra l'elenco escludono le partite senza posti liberi e quelle che richiedono una password.

## Aggiorna <!-- #refresh -->

Cerca subito le partite, senza aspettare il prossimo aggiornamento dei cinque secondi.

## Nome <!-- #name -->

Il nome con cui ti vedono gli altri giocatori, fino a 24 caratteri. Viene ricordato per la prossima volta. Serve sia per ospitare sia per unirsi. L'ospitante toglie dai nomi degli invitati gli a capo e gli altri caratteri di controllo, e gli spazi all'inizio e alla fine; un carattere che non è testo valido (di un client difettoso o estraneo) appare come «?», nei nomi come nella chat.

## Indirizzo ospitante <!-- #host-address -->

L'indirizzo del computer a cui collegarsi: un nome o un indirizzo IP, con `:port` se l'ospitante non usa la porta abituale 1234 (per esempio `192.168.1.20` o `example.org:1240`). Gli spazi vengono ignorati. Viene ricordato per la prossima volta; Invio in questo campo ti unisce alla partita.

## Password <!-- #password -->

**Se ospiti:** la password che gli invitati devono dare per unirsi (vuota: può entrare chiunque). **Se ti unisci:** la password dell'ospitante. Appare come asterischi.

## Crea <!-- #create -->

Ospita una partita: dalla scheda «Nuova partita» si apre la [sala dell'ospitante](host.md) sulla mappa scelta; dalla scheda «Carica partita» la [sala della partita salvata](mpload.md). Servono un nome e una mappa o un salvataggio scelto. Non compare nella scheda «Cerca partite».

## Unisciti via IP <!-- #join-ip-address -->

Ti unisce alla partita all'indirizzo dell'ospitante; si apre la [sala dell'invitato](guest.md), che si collega.

## Partecipa <!-- #join-game -->

Nella scheda «Cerca partite»: ti unisce alla partita selezionata (con la password, se ne ha una). È grigio quando non ci si può unire.

## Indietro <!-- #back -->

Torna al [menu principale](../main.md).

## Consigli <!-- #tips -->

- In una rete locale le partite compaiono da sole in «Cerca partite»; non serve scrivere un indirizzo.
- Per ospitare su Internet senza un servizio di ricerca partite, la porta 1234 (UDP) deve arrivare fino al tuo computer; può essere necessario inoltrarla nel router.
- Il servizio di ricerca partite online si configura nella pagina delle [opzioni Online](../../../options/online.md).

> wkbai: il multigiocatore dell'originale passava per GameSpy, che non esiste più da tempo. wkbai ha un proprio gioco in rete, l'elenco delle partite locali, la ricerca di partite online (facoltativa), le password, gli spettatori e l'ingresso nelle partite in corso.
