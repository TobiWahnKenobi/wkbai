---
title: Assedio
order: 110
translation-of: d3fe60d2ce65
---

# Assedio <!-- #siege -->

Edifici e mura sono robusti. Una spada o una lancia toglie a un edificio solo **0,1** a colpo, quindi un esercito senza macchine d'assedio può metterci un'eternità ad abbattere una sola casa. Per espugnare una città servono gli strumenti giusti.

## Danni agli edifici <!-- #structural-damage -->

I danni agli edifici si calcolano separatamente da quelli alle unità. Alcuni esempi dai dati di gioco:

| Attaccante | Danni agli edifici |
|---|---|
| soldati, contadini | 0,1 a colpo |
| [Zappatore](../units/sapper.md) | 20 a colpo |
| [Ariete](../units/battering-ram.md), [Bestia fomoriana](../units/rock-thrower.md) | 40 a colpo |
| Palla del [mangano](../units/mangonel.md) | 40 |
| Palla della [bombarda](../units/bombard.md) | 50 |
| Palla del [trabucco](../units/trebuchet.md) | 65 |
| [Lanciarazzi](../units/rocket-launcher.md) | 135 a colpo, i razzi 250 vicino al punto d'impatto |
| [Elefante da guerra imperiale](../units/war-elephant.md), elementali grandi | da 80 a 100 |
| [Arcangelo](../units/michael.md), [Abaddon](../units/abaddon.md) | 150 |

Anche il fuoco fa danni continui ([edifici e costruzione](buildings-and-construction.md#fire)).

## Macchine d'assedio <!-- #siege-engines -->

- **Gittata.** Le macchine d'assedio tirano lontano (un mangano 90 m, una bombarda 150 m, un trabucco 160 m, i razzi 200 m) ma non possono colpire ciò che è vicino: meno di 15 m per un mangano, 20 m per un trabucco o una bombarda, 25 m per i razzi.
- **Messa in posizione.** Un trabucco si monta sul posto e lì resta: non può muoversi. Un lanciarazzi va smontato ([Agganciare](../commands/limber.md), 5 secondi) per spostarlo e [piazzato](../commands/unlimber.md) per tirare. Mangani e bombarde tirano subito.
- **Danni ad area.** Le pietre colpiscono chiunque entro 8 m dal punto in cui cadono, compresi i tuoi uomini ([combattimento](combat.md#splash-and-friendly-fire)). Resta ferito anche chi costruisce o ripara un edificio colpito.
- **Il fuoco greco** (ricerca del trabucco) incendia gli edifici entro 10 m.
- **Le munizioni** finiscono; le ripristina un [carro di rifornimenti](../units/supply-wagon.md).
- **Proteggile.** Le macchine d'assedio sono lente e deboli da vicino. La cavalleria leggera e le truppe da corpo a corpo fanno presto a sbarazzarsi di una macchina senza scorta.

## Superare e sfondare le mura <!-- #getting-over-and-through-walls -->

- **[Torre d'assedio](../units/siege-tower.md):** accostata a un muro, permette alle truppe che contiene di [scavalcarlo](../commands/scale-siege-tower.md) e di scendere dall'altra parte.
- **Gli [zappatori](../units/sapper.md)** scavano [mine esplosive](../buildings/explosive-mine.md) (ricerca nell'armeria) sotto mura ed edifici e le fanno esplodere. Uno zappatore nemico può [disinnescare](../commands/defuse-mine.md) una mina.
- **Le [spie](../units/spy.md)** possono incendiare gli edifici ([Appiccare il fuoco](../commands/arson.md)) e [far saltare le porte](../commands/blow-open-gates.md).
- **Una strada sbarrata:** quando i soldati non possono raggiungere il bersaglio perché un muro o un edificio nemico sbarra loro la strada, attaccano quel muro o quell'edificio. Arcieri e moschettieri gli tirano contro.

## Difendersi <!-- #defending -->

- **Le mura** arrivano con la città. Le ricerche della sede delle gilde trasformano la tua palizzata in mura di pietra e poi nelle mura rinascimentali e imperiali ([Potenziamento a mura fortificate](../upgrades/stockade-to-unaligned-wall.md), [Potenziamento a mura merlate](../upgrades/unaligned-wall-to-technological-wall.md), [Potenziamento a bastioni](../upgrades/technological-wall-to-celestial-wall.md)).
- **Le porte fortificate** lasciano uscire le tue truppe e tengono i nemici davanti alle mura. Le apri e le chiudi dal loro pannello.
- **Torri e forti** tirano quando hanno un presidio ([presidi](buildings-and-construction.md#garrisons)). Il presidio viene cacciato fuori, illeso, quando l'edificio scende sotto il 10%.
- **Ripara** le mura con i contadini ([Riparare il muro](../commands/repair-wall.md)), anche sotto attacco.

![Un trabucco e dei mangani bombardano un muro di pietra, protetti da armigeri](shot:mech-siege-trebuchet)

> **wkbai.** Né nell'originale né in wkbai si può camminare in cima alle mura: le truppe della torre d'assedio scendono a terra al di là del muro.
