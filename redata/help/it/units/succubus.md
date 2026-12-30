---
title: Succube
order: 10
translation-of: 80f8b0ba334f
---

# Succube

<!-- gen:icon -->
![Succube](game:interface/icons/characters/pagan_succubus.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Succubus
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 100 cibo, 50 oro |
| Consumo di cibo | 2 |
| Punti vita | 100 |
| Armatura | 5 (fronte 5, fianchi 3,75, retro 0,5) |
| Attacco corpo a corpo | 15 ogni 2 s |
| Velocità | 3,6 |
| Raggio visivo | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

La succube è una tentatrice pagana del [cerchio di pietre](../buildings/henge.md), per 100 cibo e 50 oro. Gira travestita da contadina, ruba i soldati nemici, li getta in una furia cieca e trasforma i contadini in eretici. Ha 100 punti vita e un colpo da 15, e non compare sulla minimappa.

## Abilità <!-- #abilities -->

- **Carica:** i suoi incantesimi usano una barra di carica di 60, che si ricarica di circa 1 al secondo. Ogni incantesimo ha un raggio di 50 m e fa effetto 4 secondi dopo che l'ha lanciato.
- **[Ammaliare](../commands/charm.md)** (45 punti di carica): un soldato nemico diventa tuo per sempre. Quasi tutte le truppe possono essere ammaliate, cavalieri compresi; non le unità sacre, il clero, l'Arcangelo, gli elementali, le succubi e la legione di non morti.
- **[Furia berserker](../commands/make-baresark.md)** (60 punti di carica): fino a quattro soldati vicino a lei, a partire dai più vicini al bersaglio, vanno in furia per 50 secondi. Sfuggono al controllo del loro giocatore e attaccano ogni unità che hanno intorno, amica o nemica, con un quarto in più di punti vita, danno e velocità d'attacco ma un quarto in meno di armatura. Poi tornano al loro giocatore. Può colpire soldati di qualsiasi schieramento, quindi tieni lontane le tue truppe. Non funziona sui contadini.
- **[Possedere](../commands/possess.md)** (richiede la barra piena): un contadino nemico diventa tuo, travestito da contadino. Può [diffondere l'eresia](../commands/become-heretic.md): i contadini nemici entro 50 m smettono di lavorare e gli si inginocchiano attorno finché un sacerdote non lo brucia.
- **[Profanare](../commands/desecrate.md):** stando accanto a una [cattedrale](../buildings/cathedral-stone.md) nemica, prosciuga la carica che questa accumula per gli atti di Dio.
- **Travestimento:** un [sacerdote](priest.md), un vescovo, un inquisitore, una somma sacerdotessa, un arcidruido o una spia del nemico che la vede la smaschera; si traveste di nuovo quando nessuno di loro può più vederla.
- **Gli incantesimi falliscono** sui bersagli entro 50 m dalle unità sacre o dagli edifici di culto del loro schieramento (sacerdoti, monaci, guerrieri santi, arcidruidi, chiese, cattedrali, monasteri e simili). La carica va persa lo stesso.

## Forte contro <!-- #strong-against -->

- **Soldati nemici costosi**, che ammalia uno alla volta da 50 m.
- **Truppe nemiche ammassate**, che la Furia berserker mette le une contro le altre.
- **L'economia nemica**, con i contadini posseduti e l'eresia.

## Debole contro <!-- #weak-against -->

- **Clero**, che la smaschera e fa fallire i suoi incantesimi; un esorcismo le infligge 100, cioè una succube intera.
- **Qualsiasi soldato che la raggiunga**: ha 100 punti vita e armatura 5.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Cerchio di pietre](../buildings/henge.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Solo schieramento pagano o neutrale: il pulsante scompare appena costruisci questo edificio: [Chiesa](../buildings/church-stone.md) (la via imperiale).
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Profanare](../commands/desecrate.md)
- [Alt](../commands/halt.md)
- [Entrare nel Portale oscuro](../commands/enter-dark-portal.md)
- [Interrogare](../commands/interrogate.md)
- [Furia berserker](../commands/make-baresark.md)
- [Possedere](../commands/possess.md)
- [Attaccare](../commands/attack.md)
- [Trasformare truppe in contadini](../commands/military-unit-convert-to-peasant.md)
- [Presidiare](../commands/garrison.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Ammaliare](../commands/charm.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Usa [Ammaliare](../commands/charm.md) sulle unità migliori del nemico, lontano dai suoi sacerdoti e dalle sue chiese.
- Lancia la [Furia berserker](../commands/make-baresark.md) nel mezzo di un esercito nemico, con i tuoi uomini a distanza.
- Possiedi i contadini ai margini della città nemica e falli predicare.
- Per fermare una succube, tieni un sacerdote con l'esercito: non può nascondersi da lui e vicino a lui i suoi incantesimi falliscono.
