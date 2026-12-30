---
title: Pannello di selezione
order: 30
translation-of: 23a471581f1c
---

# Pannello di selezione <!-- #selection-panel -->

![Il pannello di selezione con un lanciere selezionato](shot:hud-selection-panel-soldier)

Il pannello rotondo nell'angolo in basso a sinistra mostra la **prima** unità o il primo edificio **selezionato**. Se selezioni una tua formazione, il [disco delle formazioni](command-panel.md#formation-buttons) con le sue quattro forme riempie la finestra, come nel gioco originale; oltre a esso si vede solo la riga della formazione [sopra il pannello](#over-the-panel). In una registrazione, dove il disco non accetta ordini, e per la formazione di un altro giocatore, una formazione di un solo tipo mostra uno dei suoi membri (immagine, punti vita e valori), e una di più tipi una figura per ogni tipo, affiancate e in parte sovrapposte, ognuna in rotazione. Se non è selezionato nulla, mostra **ciò che è sotto il mouse**, tuo o del nemico: così ti basta puntare un soldato nemico per valutarlo.

I [pulsanti degli ordini](command-panel.md#knuckle-buttons) della selezione stanno lungo il bordo del pannello.

## Il ritratto <!-- #the-portrait -->

La finestra del pannello mostra l'unità o l'edificio come un piccolo modello 3D che ruota lentamente (un giro ogni 12 secondi) al centro del rosone di vetro. Un soldato è centrato sul corpo, così una lancia lunga o uno stendardo non lo spostano di lato. La finestra stessa è disegnata come una vetrata colorata.

> wkbai: il ritratto e il vetro richiedono la grafica migliorata; con il renderer di base la finestra mostra solo il disegno del pannello.

## Punti vita <!-- #hit-points -->

Sotto il cuore: **punti vita attuali / punti vita massimi**, per esempio «45/60». Per un edificio indicano la solidità, che cala quando viene danneggiato e quando brucia.

## Nome, età e nemici uccisi <!-- #name-age-and-kills -->

wkbai dà un nome ai soldati di cui conserva la storia:

- **il nome** sotto l'immagine dell'unità nella finestra, con un'ombra che lo rende leggibile sul vetro. Un **eroe** ha il nome in oro, e sotto «alla nascita …» con il suo nome originario;
- sotto i punti vita, **l'età e i nemici uccisi**: «Età: 4:12, 7 nemici uccisi +2». L'età è in minuti di gioco, oppure in giorni se sono attivati giorno e notte, o in anni (a partire da 25) con le stagioni. «+2» conta gli edifici che ha distrutto.

L'età è sempre quella complessiva dell'unità: un salvataggio la conserva. Un'unità di un salvataggio fatto prima che wkbai tenesse queste storie risulta nata all'inizio della partita.

I contadini non hanno una storia. Vedi [Storia delle unità ed eroi](help:mechanic/unit-history).

## Esperienza <!-- #experience -->

L'esperienza di un soldato riempie un **arco di 16 segmenti luminosi** lungo il lato destro della finestra. Ogni segmento vale un sedicesimo dell'esperienza massima che può accumulare.

## Le righe dei valori <!-- #the-stat-rows -->

Le righe a sinistra, ognuna con un'icona e un numero, dipendono da che cosa viene mostrato:

| Che cosa si vede | Righe |
|---|---|
| **Un soldato** | Scudo: l'armatura frontale. Spada: i danni corpo a corpo (manca per le unità che sanno solo tirare). Arco: i danni a distanza, se ne ha. |
| **Un mercante** | Le merci e l'oro che trasporta. |
| **Un contadino o un carretto** | Il cibo, la legna, l'oro e la pietra che trasporta. |
| **Un edificio** | Solo i punti vita. |

**Potenziamenti:** quando la tua ricerca su armature o armi migliora un valore di un soldato, il numero ne indica la parte: «8+2» significa 8 suoi e 2 dal potenziamento.

## Sopra il pannello <!-- #over-the-panel -->

Una breve riga appena sopra il pannello:

- **una formazione** (o uno dei suoi membri): «Formazione: 212 nemici uccisi · eroi: Sigurd il Valoroso»;
- **più unità selezionate:** quella con più nemici uccisi, «Migliore: Sigurd il Valoroso, 64 nemici uccisi».

## Che cosa non mostra <!-- #what-it-doesnt-show -->

Per un nemico travestito (una spia vestita come uno dei tuoi contadini) non appare nulla: il pannello lo tradirebbe.

![Il pannello con un contadino che trasporta legna](shot:hud-selection-panel-peasant)
