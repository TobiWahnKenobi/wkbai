---
title: Vittoria e sconfitta
order: 190
translation-of: a5177036a651
---

# Vittoria e sconfitta <!-- #victory-and-defeat -->

## Modalità Normale <!-- #standard-mode -->

- **Perdi** quando viene distrutto il tuo ultimo maniero, mastio, castello o palazzo. Allora cade anche tutto il resto: le tue unità spariscono e i tuoi edifici crollano. Perdi anche se non ti resta più nulla.
- **Vinci** quando sei l'ultimo giocatore rimasto, o quando tutti quelli rimasti sono tuoi alleati: gli alleati vincono insieme.
- Chi perde lo viene a sapere da un messaggio; puoi restare a guardare il resto della partita, senza nebbia ([nebbia di guerra](fog-of-war.md#settings)), oppure uscire.

### Pezzo del re <!-- #king-piece -->

Con **Pezzo del re** attivo nella sala, ogni giocatore riceve anche un **re**, che all'inizio sta davanti al maniero. Ha l'aspetto del signore della sua fazione e cambia con il tuo [allineamento](alignment.md).

- **Perdi** quando il tuo re viene ucciso, o quando viene distrutta la residenza in cui ha preso dimora. Cambia dimora entrando in un'altra delle tue residenze.
- Tienilo al sicuro: mettilo di presidio in un edificio, fagli la guardia, non mandarlo in guerra.

## Modalità Valhalla <!-- #valhalla-mode -->

Una battaglia senza economia: eserciti comprati prima della partita si contendono delle bandiere.

- **L'esercito:** nella scheda *Arruolamento* della sala ogni giocatore spende **Punti risorsa** (2500 per impostazione predefinita) in compagnie del suo allineamento ([Arruolamento](help:ui/frontend/skirmish/army)). All'inizio tutto sparisce tranne il tuo maniero, e le tue compagnie si radunano lì intorno e si schierano in colonna.
- **Cibo:** cominci con il *Cibo nel Valhalla* (20.000 per impostazione predefinita) per nutrire il tuo esercito; non ci sono fattorie per produrne altro.
- **Vite:** se è impostata *Vite per unità*, un soldato caduto torna come rinforzo ai punti di raduno del tuo maniero finché gli restano vite. *Infinite* (l'impostazione predefinita) fa tornare tutti.
- **Bandiere:** sulla mappa ci sono bandiere catturabili (4 per impostazione predefinita). Per [catturarne](../commands/capture.md) una, portaci accanto un'unità. Ogni bandiera che tieni aggiunge ogni secondo i suoi punti vittoria al tuo punteggio.
- **Vinci** raggiungendo i **Punti per vincere** (10.000 per impostazione predefinita), o se il tuo esercito è l'ultimo rimasto in piedi (con i tuoi alleati).

Le regole delle bandiere sono gli script «King of the Hill» (Re della collina) dei dati di gioco.

> **wkbai.** Lo script di serie diceva al giocatore che raggiungeva i punti per vincere di aver perso, e a chi perdeva di aver vinto. La correzione di wkbai dà la vittoria al giocatore giusto.

## La campagna <!-- #the-campaign -->

Ogni provincia della [campagna Kingmaker](campaign.md) ha i propri obiettivi, che ricevi all'inizio e trovi negli obiettivi della missione (O). Vincendo conquisti la provincia; perdendo torni al menu principale senza aver guadagnato nulla.

![Il messaggio di vittoria dopo la caduta dell'ultimo maniero nemico](shot:mech-victory-message)
