---
title: Texture
order: 20
translation-of: 432ee4d9daa5
---

# Texture <!-- #textures -->

La modalità **Texture** dipinge le immagini del terreno. La mappa è una griglia di caselle quadrate di 5 m per lato, e ogni casella mostra una texture: erba, terra, roccia, sabbia, neve, il letto di un fiume o una transizione tra due di queste.

Scegli un gruppo e una texture, poi tieni premuto il pulsante sinistro del mouse sul terreno e muovi il mouse. Ogni casella il cui centro è sotto il pennello riceve la texture.

## Gruppo <!-- #group -->

Le texture della mappa sono divise in gruppi, elencati per nome.

- **Materiali:** un solo tipo di terreno, come `GRASS1`, `SAND1`, `SNOW3` o `MOUNTAIN1`.
- **Transizioni:** due materiali che si incontrano, come `CLIFF1-SAND1` o `GRASS1-SNOW4`. Dipingile lungo il confine tra due materiali, così uno sfuma nell'altro invece di incontrarsi con un netto bordo squadrato.

I gruppi sono quelli della serie di texture usata dalla mappa, quindi possono variare da una mappa all'altra.

## L'elenco delle texture <!-- #the-texture-list -->

Le texture del gruppo scelto, ognuna con il suo numero, poi il file dell'immagine e, tra parentesi, la sua posizione in quell'immagine. Fai clic su una per dipingere con essa. Le texture di un materiale sono varianti dello stesso terreno: mescolandole si nascondono le ripetizioni.

## Raggio (m) <!-- #radius-m -->

La dimensione del pennello: da 2,5 a 60 metri. Con 2,5 m dipinge una sola casella.

## Rotazione casuale <!-- #random-turn -->

Dà a ogni casella un proprio quarto di giro. Un campo di un'unica texture sembra allora meno un motivo ripetuto. Se dipingi di nuovo sulle stesse caselle, la loro rotazione non cambia.

## Rotazione <!-- #turn -->

Con **Rotazione casuale** disattivata: i quarti di giro che riceve ogni casella dipinta, da 0 a 3 («1 x 90» è un quarto di giro). Ruota le caselle di transizione finché i loro bordi non combaciano con quelli vicini.

## Capovolgi x e Capovolgi z <!-- #flip-x-and-flip-z -->

Specchiano le caselle dipinte da sinistra a destra (**Capovolgi x**) o dall'alto in basso (**Capovolgi z**). Insieme alle rotazioni danno tutte le posizioni possibili di una casella di transizione.

## Il terreno decide chi può camminarci <!-- #the-ground-decides-who-can-walk-there -->

Ogni gruppo di texture appartiene a un tipo di terreno, e il tipo di terreno decide chi può starci sopra. Le unità di terra non possono stare su terreno **Coastline** (linea di costa), **Desert Mountain** (montagna desertica), **Desert Rock** (roccia desertica), **Grass 'n' Water** (erba e acqua), **Mountains** (montagne), **River Bed** (letto di fiume) o **Water** (acqua). Dipingere significa quindi anche progettare il livello:

- una fascia di terreno di montagna è un muro che nessun esercito può attraversare;
- un varco lasciato in essa è un passo, da cui un esercito è costretto a transitare.

Dopo aver dipinto, usa [Controlla](saving.md#check): ti dice se un giocatore non è raggiungibile via terra.

Il terreno conta anche per le fattorie: una fattoria è fertile, normale o arida a seconda del terreno su cui è costruita ([risorse](../../mechanics/resources.md#farms-and-the-ground)).

> wkbai: l'editor dipinge ciò che scegli. Non controlla che le caselle vicine combacino, quindi guarda i confini da vicino.
