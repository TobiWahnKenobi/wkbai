---
title: Addestramento e ricerca
order: 65
translation-of: c2d4a624e5a9
---

# Addestramento e ricerca <!-- #training-and-research -->

## Addestrare unità <!-- #training-units -->

Seleziona un edificio e fai clic sul pulsante di un'unità nel pannello degli ordini ([pannello degli ordini](../ui/hud/command-panel.md)).

- **Il prezzo si paga al clic.** Ogni clic mette in coda un'altra unità dopo le precedenti. Annullando un'unità in coda (clic sulla sua icona nella coda) riottieni il prezzo intero.
- **Stati del pulsante:**
  - acceso: puoi addestrarla adesso;
  - grigio: non puoi ancora permettertela, o hai raggiunto il limite di popolazione; verrà addestrata appena possibile;
  - spettrale: ti manca un edificio o una ricerca (la descrizione comandi dice quale), o il tuo [allineamento](alignment.md) la esclude;
  - con un avviso: addestrandola il tuo esercito supererebbe il sostentamento ([cibo e consumo](population-and-food.md)). Puoi farlo comunque.
- **Tempo di addestramento.** Un'unità cresce nel suo edificio fino ai punti vita pieni, sempre della stessa quantità alla volta, quindi un'unità grande richiede più tempo di una piccola. Lo mostra la barra di avanzamento dell'edificio.
- **Il limite di popolazione** ferma la coda finché lo hai raggiunto ([popolazione](population-and-food.md#the-population-limit)).
- **Punto di raccolta.** Con l'edificio selezionato, fai clic destro sul terreno (o su un albero, una fattoria, una miniera o un fantoccio da addestramento): le nuove unità ci vanno e, se è un lavoro, lo cominciano.

## Ricerca <!-- #research -->

Alcuni edifici offrono **ricerche** (dette anche potenziamenti) invece di unità. Una ricerca si compra una volta sola per giocatore e vale poi per tutte le tue unità, comprese quelle addestrate in seguito.

- Fai clic sul suo pulsante; il prezzo si paga subito e la barra dell'edificio si riempie, un passo al secondo, fino alla fine. Un gong annuncia che è completa.
- Se l'edificio viene distrutto prima che la ricerca finisca, puoi ricominciarla altrove.
- La descrizione comandi del pulsante mostra la ricerca e il suo effetto. Le pagine dei [potenziamenti](../upgrades/index.md) le elencano tutte.

## Armature e armi <!-- #armour-and-weapons -->

La [fucina](../buildings/blacksmith.md) migliora l'armatura e le armi di ogni classe in tre livelli. Ogni livello moltiplica l'attacco o l'armatura della classe:

| Livello | Moltiplicatore | Lo sblocca |
|---|---|---|
| 1 | ×1,15 | la fucina stessa |
| 2 | ×1,3 | un [monastero](../buildings/monastery.md), un [Bosco sacro](../buildings/temple.md) o una [segheria](../buildings/sawmill.md) |
| 3 | ×1,45 | l'[università](../buildings/university.md) |

Le quattro classi si ricercano separatamente:

| Classe | Armatura | Armi |
|---|---|---|
| Fanteria pesante | [Corazza a scaglie](../upgrades/heavy-infantry-scalemail.md), [Cotta di maglia](../upgrades/heavy-infantry-chainmail.md), [Armatura a piastre](../upgrades/heavy-infantry-plate-armour.md) | [Acciaio di Damasco](../upgrades/heavy-infantry-damascene-blade.md), [Acciaio a strati](../upgrades/heavy-infantry-pattern-welded-blade.md), [Acciaio temprato](../upgrades/heavy-infantry-tempered-steel-blade.md) |
| Fanteria leggera | [Armatura di cuoio](../upgrades/light-infantry-leather-armour.md), [Armatura di cuoio indurito](../upgrades/light-infantry-hardened-leather-armour.md), [Armatura ad anelli](../upgrades/light-infantry-ringmail-armour.md) | [Armi con punta di ferro](../upgrades/light-infantry-iron-tipped-weapon.md), [Armi con punta d'acciaio](../upgrades/light-infantry-steel-tipped-weapon.md), [Armi perforanti](../upgrades/light-infantry-armour-piercing-weapon.md) |
| Cavalleria pesante | [Barda di cuoio](../upgrades/heavy-cavalry-leather-barding.md), [Barda di maglia](../upgrades/heavy-cavalry-mail-barding.md), [Barda a piastre](../upgrades/heavy-cavalry-plate-barding.md) | [Ferri di cavallo](../upgrades/horse-shoe.md), [Staffe](../upgrades/stirrup.md), [Destrieri](../upgrades/warhorse.md) |
| Cavalleria leggera | [Gambesone trapuntato](../upgrades/light-cavalry-quilted-hauberk.md), [Barda di maglia](../upgrades/light-cavalry-mail-barding.md), [Barda a piastre](../upgrades/light-cavalry-plate-barding.md) | [Armi con punta di ferro](../upgrades/light-cavalry-iron-tipped-weapon.md), [Armi con punta d'acciaio](../upgrades/light-cavalry-steel-tipped-weapon.md), [Armi perforanti](../upgrades/light-cavalry-armour-piercing-weapon.md) |

I moltiplicatori entrano nel calcolo dei danni ([combattimento](combat.md#hand-to-hand-damage)): armi migliori aumentano l'attacco prima che si tolga l'armatura; un'armatura migliore aumenta ciò che viene tolto.

## Ricerche economiche <!-- #economy-research -->

| Ricerca | Dove | Effetto |
|---|---|---|
| [Aratro pesante](../upgrades/heavy-plough.md), [Finimenti](../upgrades/horse-harness.md), [Rotazione delle colture](../upgrades/crop-rotation.md) | [Sede delle gilde](../buildings/guildhall-stone.md) | sostentamento per coltivatore 6, 10, 15 ([cibo](population-and-food.md#the-food-support)) |
| [Mulino a vento avanzato](../upgrades/advanced-windmill.md), [Segheria avanzata](../upgrades/advanced-sawmill.md) | [Università](../buildings/university.md) | il bonus del mulino o della segheria è ×2,5 invece di ×2 |
| [Visuale condivisa](../upgrades/reconnaissance.md) | [Stazione commerciale](../buildings/trading-post.md) | i tuoi alleati vedono ciò che vedono le tue unità ([nebbia di guerra](fog-of-war.md#allies)) |

![Il pannello degli ordini di una fucina con le ricerche di armature e armi](shot:mech-research-blacksmith)
