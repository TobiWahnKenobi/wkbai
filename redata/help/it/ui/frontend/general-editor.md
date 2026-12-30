---
title: Editor dei generali IA
order: 100
parent: ui/frontend/editors
translation-of: f876286db083
---

# Editor dei generali IA <!-- #ai-general-editor -->

Crea generali IA tutti tuoi. Un generale salvato qui si aggiunge a quelli del gioco nell'elenco della sala della schermaglia (sotto il suo livello) e può capitarti come avversario nella campagna. L'IA Kingmaker legge i suoi quattordici tratti del carattere per decidere come costruire, combattere e trattare con gli altri giocatori.

![L'editor dei generali IA](shot:frontend-generaleditor)

## Ritratto <!-- #portrait -->

L'immagine del generale nella sala e nei messaggi che manda durante la partita. **<** e **>** scorrono i ritratti; il contatore in mezzo indica a quale sei e quanti sono.

## Nome <!-- #name -->

Il nome del generale, fino a 32 caratteri: fai clic sulla casella e scrivilo (per un nuovo generale è vuota). È anche il nome del file, quindi i caratteri che un nome di file non può contenere vengono ignorati. «Salva generale IA» richiede un nome. In qualunque [lingua](help:option/language) il nome appare come l'hai scritto; si traducono solo i nomi dei generali del gioco.

## Livello <!-- #tier -->

Il pulsante sotto le frecce del ritratto, **Livello: …**: il livello del generale, **Recluta**, **Veterano** o **Élite**. Un clic passa al successivo. La sala della schermaglia elenca il generale sotto questo livello, e la campagna assegna i generali in base al livello.

## Via <!-- #path -->

Il pulsante sotto il livello, **Via: …**: quale delle tre vie del gioco segue il generale, **Pagano**, **Rinascimentale** o **Imperiale**. Un clic passa alla successiva.

## Tutto a caso <!-- #randomise-all -->

Dà a ogni cursore un valore casuale e sceglie un ritratto a caso. Nome, livello, via e storia non cambiano.

## Condotta militare <!-- #military-behaviour -->

Sette cursori da 0 a 100, ognuno con il suo valore. Un cursore con due estremi pende verso l'uno o verso l'altro; 50 è il centro.

- **Economia - Esercito:** far crescere la città o far crescere l'esercito.
- **Razzie - Assedio:** incursioni piccole e rapide o attacchi in piena regola alle città.
- **Pagano - Rinascimentale - Imperiale:** quale delle tre vie della ricerca preferisce.
- **Fanteria - Cavalleria:** soldati a piedi o a cavallo.
- **Pesante - Leggera:** truppe con armature pesanti o truppe leggere e veloci.
- **Comando:** quanto è bravo a guidare i suoi eserciti.
- **Fervore:** con quanta foga si getta nella mischia.

## Condotta diplomatica <!-- #diplomatic-behaviour -->

Altri sette cursori, per come il generale tratta gli altri giocatori quando la diplomazia è consentita.

- **Leccapiedi - Neutrale - Arrogante:** umile e accomodante, equilibrato oppure altezzoso.
- **Frequenza diplomatica:** quanto spesso fa offerte e cambia le sue relazioni.
- **Avidità:** quanto vuole in cambio, per esempio in tributi.
- **Slealtà:** con quanta facilità rompe un'alleanza.
- **Orgoglio:** quanto gli pesa un'offesa.
- **Cordialità:** quanto è ben disposto verso gli altri.
- **Loquacità:** quanto spesso manda messaggi.

## I tuoi generali <!-- #your-generals -->

Il pulsante a sinistra di «Elimina» scorre i generali che hai creato e ne carica i valori, così puoi cambiarli. Mostra il nome del generale che stai modificando oppure, mentre ne crei uno nuovo, **I tuoi generali (n)** con quanti ne hai creati. Finché non ne hai salvato nessuno dice **I tuoi generali: ancora nessuno** ed è grigio.

## Elimina <!-- #delete -->

Elimina il generale che stai modificando, dopo averti chiesto conferma. Si possono eliminare solo i generali creati da te.

## Nuovo generale IA <!-- #new-ai-general -->

Comincia un nuovo generale: tutti i cursori di nuovo a 50, il primo ritratto, Veterano, Rinascimentale, senza nome né storia.

## Storia <!-- #background -->

La casella lunga sopra «Salva generale IA»: la storia del generale, fino a 200 caratteri, facoltativa. La sala della schermaglia la mostra accanto al ritratto quando il generale è scelto o si trova sotto il mouse.

## Salva generale IA <!-- #save-ai-general -->

Salva il generale (un messaggio lo conferma). Se usi il nome di un generale che hai già creato, lo sostituisci. Il file finisce nella tua cartella utente (`%APPDATA%\wkbai\saved\Warrior Kings Game Set\AI Generals`), mai nella cartella del gioco.

## Indietro <!-- #back -->

Torna alla schermata [Editor](editors/index.md). Le modifiche non salvate vanno perse.

## Consigli <!-- #tips -->

- Nel multigiocatore i generali creati dall'ospitante vengono inviati a tutti gli invitati, così tutti giocano con lo stesso elenco.
- Per provare un generale, prepara una schermaglia, seleziona una posizione IA nella [scheda Giocatori](skirmish/players.md) e scegli il generale sotto il suo livello.

> wkbai: la finestra dell'originale ha anche una casella «casuale» per ogni cursore e un elenco di personalità per i messaggi in chat; wkbai per ora non ha né l'una né l'altro.
