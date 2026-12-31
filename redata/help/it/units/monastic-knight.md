---
title: Guerriero santo
order: 10
translation-of: 37a2c303dee1
---

# Guerriero santo

<!-- gen:icon -->
![Guerriero santo](game:interface/icons/characters/celestial_knight_upgrade.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Monastic Knight
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 100 cibo, 20 oro |
| Consumo di cibo | 2 |
| Punti vita | 180 |
| Armatura | 12 (fronte 16, fianchi 9, retro 6) |
| Attacco corpo a corpo | 37 ogni 2,5 s |
| Velocità | 8,5 |
| Raggio visivo | 4 (20 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

Il guerriero santo è un cavaliere consacrato del [santo capitolo](../buildings/holy-chapter.md): 180 punti vita, un colpo da 37 ogni 2,5 secondi, velocità 8,5 e una buona armatura su ogni lato (16 sul fronte, 9 sui fianchi, 6 alle spalle), per 100 cibo e 20 oro. È cavalleria pesante che sa anche curare e combattere i demoni.

## Abilità <!-- #abilities -->

- **[Curare](../commands/monastic-knight-heal.md):** costa 10 punti di carica al secondo e cura un alleato entro 5 m di 15 punti vita al secondo (25 dopo la ricerca [Chirurgia](../upgrades/surgery.md)). Una barra di carica piena (30) basta per tre volte, cioè 45 punti vita. Quando il paziente è guarito, passa all'alleato ferito più vicino entro 30 m. Le macchine d'assedio e le altre unità riparabili non si possono curare così.
- **Cura sé stesso** quando è fermo, ferito e senza nemici entro 30 m, finché ha carica.
- **[Esorcizzare i demoni](../commands/exorcism.md):** 20 danni a un'unità demoniaca entro 70 m, ripartiti con i demoni suoi compagni entro 10 m. Costa 15 punti di carica.
- **Protezione sacra:** gli incantesimi nemici (Ammaliare, Possedere, Furia berserker) falliscono sulle tue unità entro 50 m da un guerriero santo. Lui stesso non può essere ammaliato.
- La barra di carica si ricarica di circa 1 al secondo.

## Forte contro <!-- #strong-against -->

- **Arcieri e moschettieri**: 35 a colpo contro un [arciere](archer.md).
- **Macchine d'assedio**: 32 a colpo contro un [mangano](mangonel.md).
- **Armi da tiro**: le frecce fanno poco contro un'armatura di 16 (un [arciere](archer.md) fa 1, una [cacciatrice dell'alba](pagan-archer.md) 4).
- **Incantatori pagani e demoni** come la [succube](succubus.md), che colpisce duramente e di cui blocca gli incantesimi.

## Debole contro <!-- #weak-against -->

- **Picche schierate, dal fronte**: un [guerriero del sole](pagan-pikeman.md) infligge 24 a colpo, e davanti a una linea schierata il guerriero santo si ritira dopo un solo colpo, a meno che non sia a cuneo.
- **Mostri e giganti**: un [elementale di pietra](stone-elemental-large.md) o l'[elefante da guerra imperiale](war-elephant.md) gli sono nettamente superiori.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Santo capitolo](../buildings/holy-chapter.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- costruire: [Santo capitolo](../buildings/holy-chapter.md)
- Solo schieramento imperiale o neutrale: il pulsante scompare appena costruisci questo edificio: [Albero di maggio](../buildings/maypole.md) (la via pagana).
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- Niente: non sblocca edifici, unità o ricerche.
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Catturare](../commands/capture.md)
- [Prendere il carretto](../commands/take-cart.md)
- [Unirsi alla formazione](../commands/join-formation.md)
- [Alt](../commands/halt.md)
- [Attaccare a volontà](../commands/aggression.md)
- [Tenere la posizione](../commands/passivity.md)
- [Interrogare](../commands/interrogate.md)
- [Attaccare](../commands/attack.md)
- [Trasformare truppe in contadini](../commands/military-unit-convert-to-peasant.md)
- [Presidiare](../commands/garrison.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Distribuire razioni (barone Artos, formazione)](../commands/artos-formation-supply.md)
- [Curare](../commands/monastic-knight-heal.md)
- [Esorcizzare i demoni](../commands/exorcism.md)
- [Schierarsi](../commands/formation.md)
- [Allenarsi](../commands/train.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Consigli <!-- #tips -->

- Usa [Curare](../commands/monastic-knight-heal.md) tra una battaglia e l'altra per rimettere in sesto l'esercito; se lo lasci inattivo fuori dalla portata del nemico, si cura da solo.
- Contro i pagani fallo cavalcare con l'esercito: la sua presenza fa fallire gli incantesimi delle succubi nemiche.
- Carica arcieri e macchine d'assedio a [cuneo](../commands/formation.md): il primo colpo vale il triplo.
