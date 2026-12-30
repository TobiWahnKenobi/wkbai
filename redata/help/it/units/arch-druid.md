---
title: Arcidruido
order: 10
translation-of: 7f581ea970e1
---

# Arcidruido

<!-- gen:icon -->
![Arcidruido](game:interface/icons/characters/Pagan_Arch_Druid.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Arch Druid
```

<!-- facts:static -->
| | |
|---|---|
| Costo | 250 cibo, 150 oro |
| Consumo di cibo | 3 |
| Punti vita | 60 |
| Armatura | 5 (fronte 2, fianchi 0, retro 0) |
| Attacco corpo a corpo | 10 ogni 2 s |
| Velocità | 5 |
| Raggio visivo | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Ruolo <!-- #role -->

L'arcidruido è il più potente mago pagano e viene dal [tempio della Luna](../buildings/black-mass.md); ogni giocatore può averne uno solo. Risveglia elementali da alberi, rocce e oro, trasforma i nemici in alberi, li avviluppa, li maledice e protegge le tue truppe dalle frecce. In combattimento vale poco: 60 punti vita, armatura 2 sul fronte e un colpo da 10.

## Si addestra in / costruito da <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Si addestra in:** [Tempio della Luna](../buildings/black-mass.md)
<!-- /gen:trained -->

## Requisiti <!-- #needs -->

<!-- gen:needs -->
- Solo schieramento pagano o neutrale: il pulsante scompare appena costruisci questo edificio: [Chiesa](../buildings/church-stone.md) (la via imperiale).
<!-- /gen:needs -->

## Porta a <!-- #leads-to -->

<!-- gen:leads -->
- **Può trasformarsi in, o far apparire:** [Elementale di legno](wood-elemental.md), [Elementale di pietra](stone-elemental-large.md), [Elementale d'oro](gold-elemental-large.md)
<!-- /gen:leads -->

## Ordini <!-- #commands -->

<!-- gen:commands -->
- [Risvegliare l'elementale di legno](../commands/awaken-wood-elemental.md)
- [Risvegliare l'elementale di pietra](../commands/awaken-stone-elemental.md)
- [Risvegliare l'elementale d'oro](../commands/awaken-gold-elemental.md)
- [Germoglio verde](../commands/greengrow.md)
- [Pelle di corteccia](../commands/barkskin.md)
- [Avviluppare](../commands/entangle.md)
- [Catturare](../commands/capture.md)
- [Alt](../commands/halt.md)
- [Creare un portale oscuro](../commands/dark-portal.md)
- [Interrogare](../commands/interrogate.md)
- [Bruciare un infedele](../commands/burn-unbeliever.md)
- [Riparare (somma sacerdotessa)](../commands/high-priestess-repair.md)
- [Entrare nel Portale oscuro](../commands/enter-dark-portal.md)
- [Maledire](../commands/curse.md)
- [Attaccare](../commands/attack.md)
- [Trasformare truppe in contadini](../commands/military-unit-convert-to-peasant.md)
- [Presidiare](../commands/garrison.md)
- [Salire a bordo](../commands/board-vessel.md)
- [Rifornire di munizioni](../commands/resupply.md)
- [Proteggere la prossima unità selezionata](../commands/guard.md)
- [Fuggire](../commands/run-away.md)
- [Muovere](../commands/move.md)
<!-- /gen:commands -->

## Abilità <!-- #abilities -->

I suoi incantesimi consumano una barra di carica da 200 che parte vuota e si riempie da sola di circa 1 punto al secondo: servono quindi circa 190 s per riempirla del tutto. I carri di rifornimenti non la riempiono. Gli incantesimi arrivano a 70 m. Ogni suo elementale in vita rallenta la barra: un elementale di legno di un quarto, uno di pietra di un terzo, uno d'oro della metà. Con 4 elementali di legno o 2 d'oro la barra si ferma.

- **[Risvegliare l'elementale di legno](../commands/awaken-wood-elemental.md):** 75 punti di carica, su qualsiasi albero. L'albero si rimpicciolisce per 15 s e diventa un [elementale di legno](wood-elemental.md): 200 punti vita, colpi da 40, armatura 15 su tutti i lati, velocità 5. Non serve alcun edificio.
- **[Risvegliare l'elementale di pietra](../commands/awaken-stone-elemental.md) / [Risvegliare l'elementale d'oro](../commands/awaken-gold-elemental.md):** su un affioramento di pietra o un giacimento d'oro, che si consuma. Il costo è la pietra o l'oro che vi resta, quindi un giacimento pieno da 200 richiede la barra piena. Più grande è il giacimento, più grande è l'elementale: da uno pieno ne nasce uno con 500 punti vita e colpi da 100. Serve un [Arcanum](../buildings/arcanum.md).
- **[Germoglio verde](../commands/greengrow.md):** 100 punti di carica, 35 m. Trasforma in alberi un'unità nemica e fino a 3 suoi compagni entro 7 m. Serve l'[Uomo di vimini](../buildings/wickerman.md). Il demone ragno, il verme della morte, il Behemoth, Abaddon e l'arcidruido stesso sono immuni.
- **[Avviluppare](../commands/entangle.md):** 70 m. Le unità nemiche entro 20 m dal bersaglio restano bloccate e perdono 4 punti vita ogni 3 s. Resta intrappolato anche chi entra nell'area. Dura 30 s; le unità che ne escono riprendono a muoversi.
- **[Pelle di corteccia](../commands/barkskin.md):** su una tua unità entro 70 m e su quelle vicine a lei entro 20 m. Per 20 s frecce e giavellotti fanno loro solo un quarto dei danni. Costa 5 punti di carica per unità, ma per lanciarla ne servono 150 nella barra. Ogni unità può riceverla una sola volta per partita.
- **[Maledire](../commands/curse.md):** 45 punti di carica. Il bersaglio e i suoi 7 compagni più vicini entro 10 m fanno metà danni, nel corpo a corpo e a distanza, per 30 s. Annulla anche una benedizione.
- **[Creare un portale oscuro](../commands/dark-portal.md):** 60 punti di carica. Apre 10 m davanti a lui un passaggio verso un tuo contadino posseduto (li crea la [succube](succubus.md)), che diventa l'uscita. Resta aperto circa 120 s, o finché non sono passate unità per un totale di 1200 punti vita. Serve un [Arcanum](../buildings/arcanum.md).
- **[Bruciare un infedele](../commands/burn-unbeliever.md):** raggiunge un contadino che predica l'eresia e lo brucia.
- **Incantesimi a vuoto:** le maledizioni, gli avviluppamenti, le possessioni e le evocazioni dei nemici falliscono se il bersaglio è un'unità entro 50 m da lui.

Quando l'arcidruido muore, i suoi elementali tornano ciò che erano: quelli di legno alberi, quelli di pietra e d'oro mucchietti di pietra o d'oro.

## Forte contro <!-- #strong-against -->

- **Eserciti ammassati.** Avviluppare e Germoglio verde agiscono sui gruppi, e Maledire dimezza i danni di un intero blocco.
- **Macchine d'assedio e truppe lente**, che non riescono a liberarsi da Avviluppare; il gioco lo considera efficace contro le macchine d'assedio.
- **Arcieri**, grazie a Pelle di corteccia sulle tue truppe e alla sua armatura contro le frecce: una freccia gli fa solo circa 2 danni.

## Debole contro <!-- #weak-against -->

- **Chiunque lo raggiunga.** 60 punti vita e armatura 2: un cavaliere gli fa 27 danni a colpo e il proiettile di un moschettiere 18.
- **Moschettieri e cavalleria**: i proiettili ignorano la sua armatura contro le frecce, e i cavalieri gli arrivano addosso prima dei suoi incantesimi.
- **Religiosi nemici.** Un [sacerdote](priest.md), un [vescovo](bishop.md), un pezzo del re, una chiesa o un tempio entro 50 m dal suo bersaglio fanno fallire Maledire e Avviluppare, e la carica va persa. Un [inquisitore](inquisitor.md) gli fa danni doppi con il fuoco sacro e può esorcizzarlo.

## Consigli <!-- #tips -->

- Puoi averne uno solo: tienilo dietro la tua linea e fuori dalla gittata dei moschettieri.
- Risveglia presto un elementale di legno: è il meno caro e non richiede ricerche.
- Avviluppa i nemici, poi bersagliali o caricali mentre sono bloccati.
- Germoglio verde e gli incantesimi di pietra, oro e portale richiedono edifici opposti (l'[Uomo di vimini](../buildings/wickerman.md) esclude l'[Arcanum](../buildings/arcanum.md) e viceversa): scegli la tua via.
