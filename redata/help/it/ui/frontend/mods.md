---
title: Mod
order: 80
translation-of: 20256ab7471d
---

# Mod <!-- #mods -->

La gestione delle mod elenca tutte le mod trovate da wkbai e ti permette di attivarle o disattivarle una per una e di stabilirne l'ordine.

![La schermata Mod con alcune mod in elenco](shot:frontend-mods)

## Da dove vengono le mod <!-- #where-mods-come-from -->

- **Archivi:** i file `.bcp` accanto al `data.bcp` del gioco, nella cartella del gioco.
- **Cartelle:** la cartella `data\` nella cartella del gioco e ogni cartella di mod dentro la cartella `mods` (l'impostazione `modsPath` in `wkconfig.json` può indicare un'altra cartella, vedi [impostazioni senza menu](../../options/config-file.md#modspath)).
- Il `data.bcp` del gioco viene sempre caricato per primo, sotto tutte le mod. Lo ricorda la seconda riga della schermata.

## L'elenco delle mod <!-- #the-list-of-mods -->

Una riga per ogni mod, con il nome e la versione, e sotto la descrizione (o il tipo di mod) e le campagne che porta con sé. Se una mod attiva ha un problema, al posto della descrizione il problema compare in rosso sotto il nome. Se le mod non ci stanno tutte, scorri l'elenco con la rotella del mouse.

## Attivare e disattivare <!-- #on-and-off -->

Il primo pulsante di ogni riga imposta la mod su **Attivato** o **Disattivato**. Una mod disattivata è in grigio e non viene caricata.

## Su e giù <!-- #up-and-down -->

**Su** e **Giù** spostano una mod nell'elenco. Appena ne sposti una, l'elenco diventa il tuo ordine di caricamento: una mod più in basso prevale su quelle sopra ogni volta che cambiano lo stesso file. La riga in cima alla schermata dice quale ordine è in uso.

## Applica <!-- #apply -->

Carica le mod così come le mostra ora l'elenco. Si accende quando hai cambiato qualcosa. Le modifiche non valgono finché non lo premi.

## Ordine originale <!-- #original-order -->

Torna alla regola del gioco originale: ogni file viene dall'archivio o dalla cartella che ne ha la copia più recente, qualunque sia l'ordine dell'elenco. È acceso solo mentre è in uso il tuo ordine; dopo, premi «Applica».

## Indietro <!-- #back -->

Torna al [menu principale](main.md) senza applicare le modifiche in sospeso. Esc fa lo stesso.

## Consigli <!-- #tips -->

- Se due mod si contendono lo stesso file, metti più in basso quella che vuoi far prevalere.
- Nel multigiocatore, una mod che cambia le regole del gioco deve coincidere con quella dell'ospitante; le mod che cambiano solo l'aspetto o i suoni sono libere. Quanto essere severi lo decide l'ospitante, vedi [le impostazioni dell'ospitante](multiplayer/host.md#mods).

> wkbai: il gioco originale non ha una gestione delle mod; legge semplicemente tutti gli archivi e la cartella `data`, e prevale il file più recente. In wkbai questo comportamento rimane come «Ordine originale».
