---
title: Formazioni
order: 50
translation-of: def62aa13419
---

# Formazioni <!-- #formations -->

![Dodici lancieri in Linea che si girano verso la direzione trascinata](shot:controls-formation-line)

Una formazione è un blocco di soldati che si muove e si gira come un solo uomo. Vedi [Formazioni](help:mechanic/formations) per sapere a che cosa servono.

## Creare una formazione <!-- #making-a-formation -->

1. Seleziona **almeno 8** soldati.
2. Fai clic sul loro pulsante **Schierarsi**.

Prendono posto, rivolti nella direzione in cui guardava la maggior parte di loro. Con meno di 8 non succede nulla.

## Le quattro forme <!-- #the-four-shapes -->

Con una formazione selezionata, il [disco delle formazioni](../ui/hud/command-panel.md#formation-buttons) nella finestra del pannello di selezione ne cambia la forma: Colonna in alto a sinistra, Linea in alto a destra, Cuneo in basso a sinistra, Cerchio in basso a destra.

| Forma | Disposizione |
|---|---|
| **Linea** | Larga e poco profonda: almeno due file, con circa una dozzina di soldati affiancati. |
| **Colonna** | Stretta e profonda, per marciare. |
| **Cuneo** | Uno davanti, poi due, tre, ...: la punta guida gli altri. |
| **Cerchio** | Anelli intorno a un centro vuoto, tutti rivolti verso l'esterno. |

## Selezionare una formazione <!-- #selecting-a-formation -->

- Se punti un membro, si illumina l'intera formazione; con un clic la selezioni tutta. Un clic su un soldato isolato vicino a una formazione seleziona i soldati del suo tipo intorno a lui, ma mai i membri di una formazione.
- Un **clic destro all'interno della formazione selezionata** è uno spostamento verso quel punto, non un ordine rivolto al membro che vi si trova. Un nemico sotto il cursore viene comunque attaccato.
- Un riquadro intorno ai suoi membri seleziona la formazione, non loro.
- **Spazio** porta al suo centro.
- Sopra il pannello, una riga riporta i nemici uccisi e gli eroi della formazione.

## Muoversi <!-- #moving -->

- **Clic destro** sul terreno: il centro della prima fila si ferma su quel punto.
- **Trascinamento con il destro**: all'arrivo è anche rivolta nella direzione in cui hai trascinato, girandosi mentre arriva in marcia ([Orientamento con il trascinamento destro](orders.md#facing-with-a-right-drag)).
- Un **cerchio** non può muoversi: per farlo marciare, cambiane prima la forma.
- Una formazione marcia a tre quarti del passo del suo membro più lento. Le file posteriori seguono il percorso di quella davanti, così il blocco affronta le curve tutto insieme.
- Se parte in una direzione molto diversa, prima si schiera rivolta da quella parte, poi marcia.

## Combattere <!-- #fighting -->

Un membro che entra in combattimento lascia il suo posto; gli altri serrano i ranghi intorno a lui. Quando comincia il combattimento, un semplice spostamento si interrompe. Quando nessun membro è più lontano a combattere, tutti tornano ai loro posti.

## Sciogliersi <!-- #breaking-up -->

- **Alt (H)** su una formazione: si schiera di nuovo dove si trova.
- Una formazione rimasta con **meno di 8** membri si scioglie.
- Il suo pulsante **Sciogliere** la scioglie subito.
- **Schierarsi** con una formazione e unità sciolte selezionate: i membri della formazione entrano in quella nuova.
- **Allenamento:** una formazione o i suoi membri non possono essere mandati ad allenarsi a un [fantoccio da addestramento](../buildings/training-dummy.md). Un soldato che si sta allenando smette quando entra in una formazione.

> wkbai: i posti nelle formazioni sono quelli dell'originale; la marcia lungo un unico percorso comune e la conversione dei ranghi imitano da vicino il comportamento dell'originale.
