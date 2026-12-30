---
title: Contadino
order: 10
translation-of: cd5a37419540
---

# Contadino

<!-- gen:icon -->
![Contadino](game:interface/icons/characters/unaligned_peasant.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Peasant
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 50 cibo |
| Punti vita | 80 |
| Armatura | 5 (fronte 1, fianchi 0, retro 0) |
| Attacco corpo a corpo | 5 ogni 2 s |
| Velocità | 4 |
| Raggio visivo | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Il contadino è il lavoratore della tua città. I contadini raccolgono cibo, legna, pietra e oro, li portano in un deposito (10 alla volta), costruiscono ogni edificio e riparano ciò che è danneggiato. A 50 cibo l'uno costano poco e non consumano cibo, ma con 80 punti vita, armatura 1 sul fronte e nulla altrove e un colpo da 5 muoiono in fretta contro qualsiasi soldato.

![Contadini che tagliano legna e coltivano i campi](shot:gamedata-peasants-at-work)

## Abilità <!-- #abilities -->

- **[Arruolare contadini nella milizia](../commands/convert-to-militia.md):** il contadino raggiunge il tuo maniero o villaggio più vicino ed entra nella [milizia](militia.md), senza alcun costo.
- **[Spegnere l'incendio](../commands/extinguish.md):** i contadini spengono i tuoi edifici in fiamme, al massimo due per ciascuno; ogni contadino sceglie l'incendio più vicino entro 70 m e poi passa a riparare l'edificio.
- **[Riparare (unità)](../commands/repair-character.md):** ripara le tue macchine d'assedio, i carri e le barche, 3 punti vita alla volta per 1 legna.
- **[Sacrificio all'Uomo di vimini](../commands/wickerman-sacrifice.md):** per un rito pagano che richiede vittime, il contadino danza fino alla morte; ognuno aggiunge 10 al rito.
- **Panico:** un contadino ferito che non ha l'ordine di attaccare scappa a 15 m da chi lo colpisce.
- **Pericolo dalla magia:** una [succube](succubus.md) nemica può possedere un contadino e farne un eretico, che con le sue prediche fa smettere di lavorare i contadini vicini. Un [sacerdote](priest.md) vi pone fine con [Bruciare un eretico](../commands/burn-heretic.md).

## Forte contro <!-- #strong-against -->

- Nulla. Un contadino combatte solo per difendersi.

## Debole contro <!-- #weak-against -->

- **Tutto.** Cavalleria leggera e razziatori sono i peggiori: un [barbaro vandavar](vandavar.md) ne uccide uno in quattro colpi, e quando un razziatore uccide un lavoratore carico, le merci passano a lui.
- Alla vista dell'[Arcangelo](michael.md), di [Abaddon](abaddon.md) o del [Behemoth](behemoth.md) i contadini fuggono.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Castello imperiale](../buildings/castle-celestial.md), [Castello pagano](../buildings/castle-pagan.md), [Castello rinascimentale](../buildings/castle-tech.md), [Maniero](../buildings/manor.md), [Mastio imperiale](../buildings/keep-celestial.md), [Mastio pagano](../buildings/keep-pagan.md), [Mastio rinascimentale](../buildings/keep-tech.md), [Palazzo imperiale](../buildings/palace-celestial.md), [Palazzo pagano](../buildings/palace-pagan.md), [Palazzo rinascimentale](../buildings/palace-tech.md), [Villaggio](../buildings/village-wood.md)
- **Proviene da:** [Rimandare nei campi](../commands/convert-to-peasant.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Nient'altro che l'edificio che la addestra e il costo.
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Costruisce:** [Maniero](../buildings/manor.md), [Magazzino](../buildings/warehouse-stone.md), [Villaggio](../buildings/village-wood.md), [Fattoria normale](../buildings/standard-farm.md), [Bottega](../buildings/shop-stone.md), [Banca](../buildings/bank.md), [Caserma](../buildings/barracks-stone.md), [Fantoccio da addestramento](../buildings/training-dummy.md), [Scuderia](../buildings/stables.md), [Armeria](../buildings/armoury-stone.md), [Porto](../buildings/dock-wood.md), [Stazione commerciale](../buildings/trading-post.md), [Taverna](../buildings/tavern-wood.md), [Sala dei guerrieri](../buildings/hall-of-warriors.md), [Fucina](../buildings/blacksmith.md), [Albero di maggio](../buildings/maypole.md), [Sede delle gilde](../buildings/guildhall-stone.md), [Chiesa](../buildings/church-stone.md), [Bosco sacro](../buildings/temple.md), [Mulino a vento](../buildings/windmill.md), [Segheria](../buildings/sawmill.md), [Monastero](../buildings/monastery.md), [Tempio della Luna](../buildings/black-mass.md), [Osservatorio](../buildings/observatory.md), [Cattedrale](../buildings/cathedral-stone.md), [L'Uomo di vimini](../buildings/wickerman.md), [Arcanum](../buildings/arcanum.md), [Università](../buildings/university.md), [Scriptorium](../buildings/scriptorium.md), [Statua dell'Arcangelo](../buildings/michael-statue.md), [Torre di guardia](../buildings/watch-tower.md), [Forte](../buildings/fort-wood.md), [Fortezza santa](../buildings/fort-stone.md), [Porta della palizzata](../buildings/stockade-gatehouse-closed.md), [Porta delle mura fortificate](../buildings/unaligned-gatehouse-closed.md), [Porta delle mura merlate](../buildings/technological-gatehouse-closed.md), [Porta dei bastioni](../buildings/celestial-gatehouse-closed.md), [Palizzata](../buildings/stockade.md), [Mura fortificate](../buildings/unaligned-wall.md), [Mura merlate](../buildings/technological-wall.md), [Bastioni](../buildings/celestial-wall.md)
- **Può trasformarsi in, o far apparire:** [Milizia](militia.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Alt](../commands/halt.md)
- [Spegnere l'incendio](../commands/extinguish.md)
- [Entrare nel Portale oscuro](../commands/enter-dark-portal.md)
- [Interrogare](../commands/interrogate.md)
- [Attaccare](../commands/attack.md)
- [Riparare (unità)](../commands/repair-character.md)
- [Terminare l'edificio](../commands/finish-building.md)
- [Prendere il carretto](../commands/take-cart.md)
- [Arruolare contadini nella milizia](../commands/convert-to-militia.md)
- [Raccogliere materiali](../commands/chop-tree.md)
- [Estrarre pietra](../commands/mine.md)
- [Estrarre oro](../commands/mine-gold.md)
- [Coltivare](../commands/farm.md)
- [Commerciare alla bottega](../commands/shop.md)
- [Raccogliere il sacco di risorse (contadino)](../commands/peasant-pick-up-sack.md)
- [Consegnare risorse (a un edificio)](../commands/deliver-resources-to-deliverable-building.md)
- [Presidiare](../commands/garrison.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Sacrificio all'Uomo di vimini](../commands/wickerman-sacrifice.md)
- [Costruire](../commands/build.md)
- [Riparare](../commands/repair.md)
- [Terminare il muro](../commands/finish-wall.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- All'inizio fai addestrare contadini senza sosta al maniero e ai villaggi: più lavoratori subito, più risorse di ogni tipo in seguito.
- Quando arrivano i razziatori, [suona la campana del maniero](../commands/ring-bell.md) per mettere al riparo i contadini, oppure armali con [Arruolare contadini nella milizia](../commands/convert-to-militia.md); disarmati perdono ogni scontro.
- Il contadino costruisce tutti gli edifici della città; macchine d'assedio e trappole sono invece compito dello [zappatore](sapper.md).
- Contro i pagani tieni un sacerdote vicino ai campi per smascherare i contadini posseduti.
