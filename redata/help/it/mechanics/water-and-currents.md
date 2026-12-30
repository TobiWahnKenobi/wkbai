---
title: Correnti dei fiumi e nuoto
order: 105
translation-of: 2836684c9c3f
---

# Correnti dei fiumi e nuoto <!-- #river-currents-and-swimming -->

> **wkbai.** Le correnti dei fiumi sono proprie di wkbai; nell'originale l'acqua ferma le unità o si lascia guadare, e basta. Arrivano con le stagioni: l'opzione **Correnti dei fiumi** nella [scheda Stagioni e tempo](../ui/frontend/skirmish/weather.md#river-currents) della sala (attiva dall'inizio) compare quando Stagioni e tempo è attivo. Decide l'ospitante, e il gioco le calcola allo stesso modo per ogni giocatore, qualunque siano le sue impostazioni grafiche.

L'acqua in movimento spinge le unità che vi si trovano. Dove è profonda o veloce le ferisce, e queste nuotano verso la riva. La corrente è quella che vedi: i fiumi scorrono lungo il loro corso, più veloci con la pioggia e le piene. L'acqua ghiacciata non ha corrente.

## Quanto è profonda l'acqua <!-- #how-deep-the-water-is -->

- **Bassa:** fino a 0,75 m. Le unità continuano a camminare; le spinge solo l'acqua veloce.
- **Normale:** da 0,75 a 1,5 m, la profondità massima per le unità di terra.
- **Piena:** tutta l'acqua, e la terra allagata, quando i fiumi sono saliti di 0,3 m o più ([piene](seasons-weather.md#floods)).

## Quanto è veloce la corrente <!-- #how-fast-the-water-flows -->

- **Lenta:** quasi tutta l'acqua guadabile con il bel tempo.
- **Normale:** la stessa acqua con pioggia e pioggia battente, che la accelerano, tanto più quanto più sale.
- **Veloce:** i tratti più rapidi di un fiume con la pioggia e nelle piene.

Anche l'autore di una mappa può stabilire la velocità di un fiume (vedi [velocità dei corsi d'acqua](../ui/editor/water.md#waterway-speeds)); il tempo la accelera poi allo stesso modo.

## Effetto <!-- #what-it-does -->

Una volta al secondo, ogni unità nell'acqua in movimento viene spinta lungo la corrente e può perdere una parte dei suoi punti vita:

| Acqua | Lenta | Normale | Veloce |
|---|---|---|---|
| Bassa | nulla | nulla | spinta di 0,4 m al secondo |
| Normale | spinta di 0,5 m/s | spinta di 1 m/s, 0,5% al secondo | spinta di 1,8 m/s, 1,5% al secondo |
| Piena | spinta di 0,6 m/s, 3% al secondo | spinta di 1,2 m/s, 3% al secondo | spinta di 2 m/s, 3% al secondo |

- Lo 0,5% al secondo uccide un'unità in circa 3 minuti, l'1,5% in circa un minuto, il 3% in circa 30 secondi. I non morti perdono il doppio.
- La terra allagata abbastanza in profondità da far annegare le unità le fa annegare come prima ([piene](seasons-weather.md#floods)); la corrente non vi aggiunge nulla.

## Nuotare <!-- #swimming -->

- **Le unità si mettono in salvo a nuoto.** Un'unità trascinata dall'acqua nuota a metà della sua velocità, insieme alla corrente: verso il punto in cui stava andando o, se non aveva ordini, verso la riva più vicina. Una volta all'asciutto, prosegue.
- **Nell'acqua bassa** le unità non perdono l'appoggio: continuano a camminare.
- **Formazioni, barche ed edifici** non vengono trascinati. I membri di una formazione restano comunque feriti.
- **Chi nuota appare in superficie** e si muove a bracciate: il corpo inclinato in avanti con la testa alta, le gambe che scalciano e le braccia che tirano. Le unità in tunica si inclinano meno; le unità a cavallo nuotano in orizzontale, con le zampe del cavallo che remano; l'Orda farneticante affonda fino alle teste. wkbai ricava questi movimenti dalla camminata di ogni unità (l'esploratore ha i suoi nei file del gioco e, se una mod o un modello HD ne ha di propri, vengono usati quelli).

## Chi se la cava diversamente <!-- #who-fares-differently -->

- **Le macchine da guerra** (arieti, bombarde, trabucchi, mangani, torri d'assedio, carretti, il Verme della morte e simili) non sanno nuotare. Dove l'acqua è abbastanza profonda, o in piena, da trascinarle, affondano: perdono il 15% al secondo, portate via a un terzo della velocità della corrente mentre vanno sotto. Nell'acqua bassa vengono solo trascinate un po'.
- **Le creature enormi** (il Behemoth, gli elementali grandi, il Demone ragno) vanno alla deriva con la corrente ma non sanno mettersi in salvo a nuoto, e vengono ferite come tutti.
- **L'Arcangelo e Abaddon** camminano indisturbati sul letto del fiume: l'acqua non li trascina e non li ferisce. Inoltre non annegano più nelle piene e non sprofondano nel ghiaccio che si scioglie, con le correnti attive o no.

## I percorsi e l'IA <!-- #paths-and-the-ai -->

- **I percorsi** aggirano, se possono, l'acqua pericolosa: la strada di un'unità di terra evita l'acqua che la trascinerebbe o la ferirebbe, tanto più quanto più è pericolosa. Un fiume ghiacciato non ha corrente, quindi i percorsi passano dritti sul ghiaccio.
- **I generali IA** portano le loro unità fuori dall'acqua che le ferisce, e le macchine da guerra fuori dall'acqua che le trascinerebbe, sulla terra asciutta più vicina.

## Impostazioni <!-- #settings -->

- **Correnti dei fiumi** (sala): se è disattivata, o senza le stagioni, non succede nulla di tutto questo.
- **Movimenti del nuoto:** `"madeSwimAnimations": false` in `wkconfig.json` ([impostazioni senza menu](../options/config-file.md#madeswimanimations)) impedisce a wkbai di crearli; chi nuota mostra allora la propria camminata, rallentata.
