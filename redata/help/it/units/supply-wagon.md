---
title: Carro di rifornimenti
order: 10
translation-of: 69f1cf69dbd0
---

# Carro di rifornimenti

<!-- gen:icon -->
![Carro di rifornimenti](game:interface/icons/characters/unaligned_supply_wagon.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Supply Wagon
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 100 cibo, 150 legna |
| Consumo di cibo | 1 |
| Punti vita | 100 |
| Armatura | 5 (fronte 5, fianchi 3,75, retro 0,5) |
| Attacco corpo a corpo | 5 ogni 2 s |
| Velocità | 3,3 |
| Raggio visivo | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Il carro di rifornimenti è ospedale da campo e carro delle munizioni insieme. Cura con il tuo cibo le truppe ferite che ha intorno, ne ricarica le barre di carica e può raccogliere sacchi di merci. Costa 100 cibo e 150 legna, ha 100 punti vita ed è lento (velocità 3,3); come gli altri carri non può entrare nei boschi o nel terreno roccioso. Le frecce gli fanno poco: subisce solo un quarto del loro danno.

## Abilità <!-- #abilities -->

- **[Distribuire razioni (carro di rifornimenti)](../commands/supply.md):** il carro raggiunge un alleato ferito e poi, ogni secondo, cura di 5 punti vita ogni alleato ferito entro 30 m (circa 8 dopo la ricerca [Chirurgia](../upgrades/surgery.md)). Ogni cura ti costa 1 cibo. Si ferma quando nei dintorni non c'è più nessun ferito o quando finisci il cibo. Macchine d'assedio, elementali e altre unità che non si possono curare vengono saltati.
- **[Distribuire razioni (formazione)](../commands/formation-supply.md):** lo stesso per ogni membro ferito di una tua formazione.
- **Rifornimento:** le tue unità entro 25 m (50 m con la [logistica](../upgrades/logistics.md)) ricevono 10 punti di carica in più ogni 5 secondi, e così arcieri, moschettieri e macchine d'assedio recuperano molto più in fretta le munizioni. Un'unità con l'ordine [Rifornire di munizioni](../commands/resupply.md) si porta a 10 m dal carro e lì viene curata.
- **[Raccogliere il sacco di risorse](../commands/supply-wagon-pick-up-sack.md):** carica le merci dei sacchi (fino a 800) e le porta in un deposito.
- **Di scorta**, cura gli alleati feriti entro 15 m dall'unità che protegge.

## Forte contro <!-- #strong-against -->

- Nulla in combattimento (un colpo da 5).

## Debole contro <!-- #weak-against -->

- **Qualsiasi soldato**, soprattutto la cavalleria. È una preda facile: il gioco lo considera uno dei bersagli migliori della cavalleria pesante.
- **Macchine d'assedio**: è anche il loro bersaglio migliore.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Magazzino](../buildings/warehouse-stone.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Nient'altro che l'edificio che la addestra e il costo.
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Alt](../commands/halt.md)
- [Interrogare](../commands/interrogate.md)
- [Distribuire razioni (formazione)](../commands/formation-supply.md)
- [Distribuire razioni (carro di rifornimenti)](../commands/supply.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Raccogliere il sacco di risorse (carro di rifornimenti)](../commands/supply-wagon-pick-up-sack.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Consegnare risorse (a un edificio)](../commands/deliver-resources-to-deliverable-building.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- In una lunga campagna tieni un carro di rifornimenti subito dietro la formazione: i soldati non dovranno tornare a casa a curarsi e non resteranno senza frecce.
- Tieni d'occhio il cibo: ogni punto vita curato ne costa.
- Fallo sorvegliare da qualche lanciere; perderlo lontano da casa lascia l'esercito senza cure.
