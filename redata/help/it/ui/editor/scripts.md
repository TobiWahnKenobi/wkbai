---
title: Script
order: 70
translation-of: 1b8c1e8feba3
---

# Script <!-- #scripts -->

La modalità **Script** collega la mappa agli script di una missione. Una mappa per schermaglie non ne ha bisogno.

Un livello non ha trigger propri. Indica un **file dei dati di gioco**, ed è quel file a contenere i trigger della missione. I trigger trovano gli oggetti del livello tramite gli **alias**: elenchi di oggetti con un nome, che i dati di gioco dichiarano e il livello riempie.

L'editor non scrive i trigger. Li scrivi tu nel file dei dati di gioco, fuori dal gioco.

## File dei dati di gioco <!-- #game-set-file -->

Il file con cui viene salvato il livello. Per cambiarlo, scrivi il nuovo file e fai clic su **Usa per il livello salvato**. I dati di gioco in uso non cambiano subito: quelli nuovi verranno caricati la prossima volta che si carica il livello salvato.

## Alias <!-- #aliases -->

«Alias (31 dichiarati nei dati di gioco)»: tutti gli alias dichiarati nei dati di gioco, ognuno con il numero di oggetti che contiene. **Filtro alias** accorcia l'elenco. Fai clic su un alias per sceglierlo; la riga sotto dice quanti oggetti contiene e quanti sono selezionati.

Prima seleziona gli oggetti, con lo strumento **Seleziona, sposta, ruota** della modalità [Oggetti](objects.md#select-move-turn) o facendo clic su di essi sulla mappa.

## Aggiungi la selezione e Togli la selezione <!-- #add-the-selection-and-take-the-selection-out -->

Mettono gli oggetti selezionati nell'alias scelto, o li tolgono.

## Seleziona i suoi oggetti <!-- #select-its-objects -->

Seleziona gli oggetti dell'alias, così puoi vederli.

## Svuotalo <!-- #empty-it -->

Toglie tutti gli oggetti dall'alias scelto.

Le modifiche agli alias si possono annullare e vengono salvate con la mappa.
