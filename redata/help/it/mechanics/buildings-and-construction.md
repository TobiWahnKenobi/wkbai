---
title: Edifici e costruzione
order: 50
translation-of: 59bd1e56ecc8
---

# Edifici e costruzione <!-- #buildings-and-construction -->

## Collocare un edificio <!-- #placing-a-building -->

Scegli un edificio dal menu Esercito, Allineamento o Economia della barra superiore (o con i pulsanti di costruzione di un contadino) e spostalo sul terreno. Le sue caselle sono verdi dove può stare e rosse dove non può; un riquadro rosso sotto il cursore spiega il perché. Con `[` e `]` (i due tasti a destra della P) lo giri di un quarto prima di collocarlo.

- **Il costo si paga quando collochi le fondamenta.** Un edificio con il pulsante grigio aspetta le risorse; un pulsante spento indica l'edificio o la ricerca che ancora manca ([allineamento](alignment.md), [addestramento e ricerca](upgrades-and-research.md)).
- **Gli edifici di città** (caserma, chiesa, botteghe e simili) devono unirsi alla tua **città**: il loro contorno deve arrivare dentro l'area della città o sulle sue mura. All'inizio la città è il terreno del tuo maniero, e cresce con ogni edificio di città: una lunga fila di edifici può quindi portare lontano dal maniero.
- **Le mura crescono da sole.** Ogni nuovo edificio di città spinge in fuori la palizzata, che lo circonda; i vecchi tratti di muro rimasti all'interno spariscono. Sopra una porta fortificata non si può costruire.
- **Una porta fortificata va in un muro.** Puntala su un tratto diritto delle tue mura: si allinea al muro e prende il posto dei pezzi che ha sotto ([collocare gli edifici](../controls/building-placement.md#a-gatehouse-in-a-wall)).
- **Un [villaggio](../buildings/village-wood.md)** dà inizio a un insediamento a sé: deve stare lontano da ogni città.
- **Le fattorie e gli altri edifici di campagna** stanno fuori dalle mura; una città non può crescere attorno a uno di essi.
- Il terreno sotto un nuovo edificio viene spianato.

## Costruirlo <!-- #building-it -->

- I contadini con l'ordine [Costruire](../commands/build.md) innalzano le fondamenta un passo alla volta. Ogni colpo aggiunge una parte fissa della solidità, quindi due costruttori finiscono in metà tempo.
- L'impalcatura delle fondamenta sale con il procedere dei lavori; a solidità piena diventa l'edificio finito, che può svolgere il suo compito.
- Alcuni edifici ne sbloccano altri solo quando sono finiti; altri già quando ne collochi le fondamenta ([allineamento](alignment.md)).

## Solidità, danni e riparazione <!-- #strength-damage-and-repair -->

La salute di un edificio è la sua **solidità** (la barra sopra di esso e il suo pannello).

- **Il suo aspetto:** sopra il 75% intatto, sopra il 33% danneggiato, sotto in rovina.
- **Chi può danneggiarlo:** i soldati comuni scalfiscono appena un edificio (0,1 a colpo). Il lavoro lo fanno le macchine d'assedio, gli zappatori e il fuoco ([assedio](siege.md)).
- **[Riparare](../commands/repair.md):** i contadini riparano un passo al secondo. Riparare un edificio da zero alla piena solidità costa **metà del suo prezzo**; ogni passo costa la sua parte. Se le risorse mancano, aspettano e riprovano ogni 3 secondi.
- **Distrutto:** un edificio a 0 crolla e diventa una rovina che non appartiene a nessuno.
- **Demolire un tuo edificio:** un edificio che elimini restituisce metà del suo prezzo di riparazione, in proporzione alla solidità rimasta; le fondamenta restituiscono ciò che è stato pagato.

## Fuoco <!-- #fire -->

- Le frecce infuocate, il fuoco greco, i razzi, gli incendi appiccati dalle spie e i fulmini danno fuoco agli edifici.
- Un edificio in fiamme perde solidità di continuo, e il fuoco cresce. Può saltare ad altri edifici entro 25 m. I muri non bruciano.
- Un incendio non si spegne da solo: brucia l'edificio fino in fondo, se i contadini non lo spengono. Migliore è la protezione dal fuoco di un edificio, più di rado una freccia infuocata lo incendia.
- **Con le stagioni di wkbai attivate**, la pioggia spegne da sola gli edifici in fiamme (circa 2,5 minuti di pioggia, un minuto di pioggia battente), e la neve sul tetto fa bruciare il fuoco con meno forza e fa sì che si propaghi meno spesso a quell'edificio ([pioggia e neve sugli edifici in fiamme](seasons-weather.md#rain-and-snow-on-burning-buildings)).
- I contadini con l'ordine [Spegnere l'incendio](../commands/extinguish.md) lo spengono. La minimappa segnala gli edifici in fiamme con un cerchio arancione.

## Presìdi <!-- #garrisons -->

In alcuni edifici le unità possono [entrare di presidio](../commands/garrison.md). Da lì le truppe da tiro tirano verso l'esterno. Nel maniero e nelle sue forme successive (mastio, castello, palazzo) entrano solo i contadini, con [Rifugio (suonare la campana)](../commands/ring-bell.md), e il barone Artos; i tuoi soldati entrano nei forti, nelle torri e nelle chiese. La pagina di ogni edificio dice chi può entrare e come tira.

| Edificio | Posti |
|---|---|
| Maniero, mastio, castello, palazzo | 50 |
| Chiesa | 20 |
| Forte di pietra | 20 |
| Forte di legno | 10 |
| Torre di guardia, torri | 5 |

- Un forte tira solo finché c'è qualcuno dentro.
- Quando un edificio scende sotto il **10%** della sua solidità, o viene distrutto, tutti quelli che sono dentro corrono fuori per 10–20 m. Nessuno muore insieme all'edificio.

## Cattura <!-- #capture -->

Nel gioco così com'è si possono catturare solo le bandiere della modalità Valhalla: porta un'unità accanto a una bandiera (entro 5 m) con [Catturare](../commands/capture.md) ([vittoria e sconfitta](victory-conditions.md#valhalla-mode)). Altrimenti gli edifici cambiano proprietario solo tramite gli script di un livello della campagna.

![Una città che cresce: un nuovo edificio collocato in fondo a una strada, la palizzata che si sposta in fuori](shot:mech-city-placement)

> **wkbai.** La regola della città dell'originale è seguita alla lettera, compreso il fatto che un angolo dentro la città conta doppio. wkbai mostra il motivo del rifiuto nel riquadro rosso dell'originale. Nel tempo atmosferico di wkbai un fulmine scalfisce appena un edificio (6% della sua solidità), ma gli dà fuoco.
