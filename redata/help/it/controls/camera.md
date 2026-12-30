---
title: Visuale
order: 20
translation-of: 4ba5dce521a4
---

# Visuale <!-- #camera -->

## Scorrere <!-- #scrolling -->

- **Tasti freccia** o **W A S D:** spostano la visuale avanti, indietro, a sinistra e a destra, lungo il terreno e nella direzione in cui guarda.
- **Maiusc** premuto: velocità tripla (opzione [Più veloce tenendo premuto Maiusc](help:option/shiftScrollFactor)).
- **I bordi della finestra:** con [Scorri ai bordi della finestra](help:option/edgeScroll) attivato, la visuale scorre anche quando il mouse è sul bordo.
- **Velocità di spostamento** ([opzione](help:option/scrollSpeed)) imposta la velocità di entrambi.

## Ruotare <!-- #turning -->

Tieni premuto il **pulsante centrale del mouse** (o **Tast. num. 0**) e muovi il mouse:

- a sinistra e a destra fa ruotare la visuale;
- in su e in giù la inclina, dallo sguardo a picco verso il basso a quello dritto verso l'alto (non con la visuale fissa).

La velocità è **Velocità di rotazione della visuale** ([opzione](help:option/cameraRotationSpeed)).

## Altezza e zoom <!-- #height-and-zoom -->

- **Rotella del mouse:** su e giù, 2 metri a scatto.
- **Maiusc** premuto mentre giri la rotella: a ogni scatto il triplo della distanza (vale la stessa opzione [Più veloce tenendo premuto Maiusc](help:option/shiftScrollFactor) dello scorrimento).
- **Velocità dello zoom (rotella del mouse)** ([opzione](help:option/wheelSpeed)) imposta quanto è ampio uno scatto, con o senza Maiusc.
- **Pulsante laterale premuto** e mouse mosso in su o in giù: su e giù in modo fluido.

## La visuale fissa <!-- #the-fixed-camera -->

Con **Visuale fissa** attivato ([opzione](help:option/fixedCamera), all'inizio disattivata) la visuale si comporta come quella predefinita dell'originale:

- la rotella fa lo **zoom** (con scatti più ampi se premi Maiusc, e secondo la propria opzione di velocità) tra vicino (12 m sopra il terreno, con lo sguardo a 35° verso il basso) e lontano (110 m, 62° verso il basso);
- mentre scorre su colline e valli mantiene la sua altezza, adattandosi con dolcezza;
- il pulsante centrale la fa solo ruotare, mai inclinare.

Senza, la visuale è libera: qualsiasi altezza, qualsiasi angolo.

## Raggiungere un punto <!-- #jumping -->

| Tasto o clic | La visuale va a |
|---|---|
| **Spazio** | La selezione. Premi di nuovo per l'unità selezionata successiva (una formazione conta come una sola tappa, al suo centro). |
| **Clic sulla minimappa** | Quel punto (scivolando, o subito con [Aggancio della visuale](help:option/cameraSnapping)) |
| Il **tasto di un gruppo due volte** (1 ... 0 entro 0,4 s) | Il centro di quel gruppo |
| Un [tasto di selezione](selection.md#selection-keys) (V, I, B, ...) | L'unità o l'edificio scelto |
| **Home** | Il luogo dell'ultimo avviso; di nuovo, quello precedente (fino a quattro) |
| Una voce della **cronologia** (F7), del **registro** o della barra della registrazione | Il luogo di quell'evento |

Ogni spostamento conserva l'altezza e l'angolo della visuale e la muove in modo che il luogo sia al centro.

## Limiti <!-- #limits -->

- La visuale resta sopra la mappa giocabile.
- Non scende mai sotto i **3 m** dal terreno sottostante ([Altezza minima dal suolo](help:option/minHeight)) né sale oltre i **1000 m** ([Altezza massima della visuale](help:option/maxHeight)).
- Fin dove vedi si imposta nelle opzioni della grafica (distanza visiva).
