---
title: Navi
order: 115
translation-of: 771b0a871874
---

# Navi <!-- #ships -->

## Porti solo senza generali IA <!-- #docks-only-without-ai-generals -->

Il [porto](../buildings/dock-wood.md) compare nel tuo menu di costruzione solo quando nella partita **non gioca nessun generale IA**: nelle partite multigiocatore tra sole persone, o in una schermaglia in cui sei solo sulla mappa. L'IA dell'originale non sapeva usare le navi, perciò i dati di gioco le tolgono quando gioca lei. Un porto richiede un [villaggio](../buildings/village-wood.md).

> wkbai: le sue IA usano le navi per conto loro ([l'IA in mare](ai-opponents.md#the-ai-at-sea)); il tuo pulsante del porto segue comunque la regola dei dati di gioco.

## Imbarcazioni <!-- #boats -->

Il porto costruisce:

| Imbarcazione | Ruolo |
|---|---|
| [Cocca](../units/cog.md) | trasporto di truppe e linee di rifornimento |
| [Corsaro](../units/arrow-boat.md) | scaglia dardi contro navi e coste |
| [Brulotto](../units/fire-boat.md) | una nave da guerra che tira come il corsaro |
| [Caracca](../units/mangonel-boat.md) | scaglia pietre (richiede un'armeria o un Arcanum) |
| [Galeazza](../units/bombard-boat.md) | spara palle di cannone (non con una cattedrale o un Tempio della Luna) |

- Le imbarcazioni navigano solo sull'acqua e il terreno non le rallenta.
- Un'imbarcazione danneggiata si ripara in un porto ([Riparare (in porto)](../commands/docking.md)).
- Se nella sala sono attive le maree, un'imbarcazione in meno di 0,8 m d'acqua si arena finché la marea non risale ([barche in secca](tides.md#boats-aground)).

## Navigazione e vento <!-- #sailing-and-the-wind -->

Se nella sala sono attivi il [vento](../ui/frontend/skirmish/wind.md) e i suoi **Effetti sulla partita** (propri di wkbai), il vento cambia la velocità di un'imbarcazione secondo la rotta. Le navi hanno vele quadre e remi: vanno meglio con il vento in poppa e peggio con il vento in prua:

| Rotta | Vento di 8 m/s | Vento di 16 m/s o più |
|---|---|---|
| Vento in poppa | +25% | +50% |
| Vento al traverso | +12% | +24% |
| Vento in prua | −35% | −65% |

Un'imbarcazione non scende mai sotto il 35% della sua velocità e non supera il 160%. L'[anemometro](../ui/hud/top-bar.md#wind-gauge) mostra come soffia il vento: la freccia indica dove va. Tutto questo vale con o senza le stagioni.

> wkbai: nell'originale il vento non esiste, e le imbarcazioni tengono la stessa velocità su ogni rotta.

## Trasporto di truppe <!-- #carrying-troops -->

- Una cocca porta un **carico di 40**. Ogni passeggero ha un peso: soldati a piedi e contadini 1, quasi tutti i cavalieri 2, carretti, carri, arieti, bombarde e lanciarazzi 5, alcune unità grandi 3 o 4, le creature più grandi da 10 a 15.
- Seleziona le truppe e fai clic destro sulla cocca ([Salire a bordo](../commands/board-vessel.md)), oppure fai in modo che sia la cocca a [imbarcarle](../commands/pick-up-passenger.md). La nave raggiunge il punto della riva più vicino a loro.
- [Sbarcare](../commands/unload-passengers.md) le mette a terra nel punto più vicino in cui possono stare.
- I passeggeri contano ancora nella popolazione e mangiano. Se la cocca affonda, affondano con lei.

## Linee di rifornimento <!-- #supply-routes -->

Una cocca può portare merci da un porto all'altro ([Stabilire una linea di rifornimento via mare](../commands/set-up-oversea-supply-route.md)), come fanno i carretti a terra ([Stabilire una linea di rifornimento via terra](../commands/set-up-overland-supply-route.md)). [Annullare la linea di rifornimento](../commands/clear-supply-route.md) vi pone fine.

![Una cocca imbarca armigeri in un porto](shot:mech-naval-cog)
