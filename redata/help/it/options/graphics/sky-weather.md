---
title: Cielo e tempo
order: 20
translation-of: 033994b517e1
---

# Cielo e tempo <!-- #sky-and-weather -->

Il cielo e le sue nuvole, e quanta parte del tempo viene disegnata. Che tempo fa in una partita, e se le nuvole sono di bel tempo o di tempesta, si sceglie nella [scheda Stagioni e tempo](../../ui/frontend/skirmish/weather.md) della sala; questa pagina decide solo l'aspetto.

![Grafica > Cielo e tempo](shot:options-sky)

## Cielo <!-- #sky -->

Attivato (predefinito): il cielo viene disegnato. Disattivato: dietro il paesaggio non c'è cielo, e Modello del cielo non è disponibile.

## Modello del cielo <!-- #sky-model -->

Come viene disegnato il cielo dietro le nuvole volumetriche:

- **Normale:** il cielo dipinto dell'originale.
- **Fisico** (predefinito): un cielo calcolato dalla posizione del sole: l'azzurro in alto (chiaro a mezzogiorno), la foschia all'orizzonte nei colori stessi del cielo, più calda verso un sole basso, e l'ombra della terra che sale dopo il tramonto. All'alba e al crepuscolo il cielo passa dal giallo del sole al turchese e al blu, e dalla parte opposta al sole sale la fascia scura dell'ombra della terra, con una fascia rosa sopra. Vicino all'orizzonte il sole e la luna sembrano larghi fino a una volta e mezza.

Richiede Cielo attivato e Nuvole su Volumetriche. **Costo:** praticamente nullo.

## Ombre delle nuvole <!-- #cloud-shadows -->

Attivato (predefinito): le ombre delle nuvole passano sul territorio. Disattivato: nessuna ombra delle nuvole, e le impostazioni delle nuvole qui sotto non sono disponibili.

## Nuvole <!-- #clouds -->

Come sono fatte le nuvole. Richiede Ombre delle nuvole.

- **Originale:** le ombre delle nuvole dell'originale, un disegno che scorre sul suolo.
- **Ombre in movimento:** un campo di nuvole che si sposta con il vento; le ombre cadono dove le mette il sole.
- **Raggi di luce:** lo stesso, con raggi di sole che attraversano l'aria tra le ombre.
- **Volumetriche** (predefinito): anche vere nuvole in cielo, illuminate in profondità, con i bordi luminosi verso il sole. Da vicino i bordi appaiono morbidi, da lontano più netti. Il cielo ospita diversi tipi di nuvole a seconda della zona: lunghe file di nubi disposte lungo il vento (com'era all'inizio della partita), greggi di piccoli batuffoli, cumuli tondeggianti e ammassi enormi larghi più di un chilometro. Si formano, si spostano e cambiano con il tempo. La parte inferiore è tanto più grigia quanta più nuvola ha sopra: un velo sottile resta bianco fino alla base, un ammasso alto si fa grigio di sotto e una spessa nube di pioggia diventa scura. Nell'aria umida le nuvole crescono in altezza, in quella secca restano più piatte.

**Banchi e schiarite:** gli ultimi tre tipi non distribuiscono le nuvole in modo uniforme fino all'orizzonte. Banchi più fitti e zone più aperte, larghi qualche chilometro, si spostano con le nuvole, e le ombre a terra li seguono. L'effetto è più o meno marcato a seconda del periodo: una giornata nuvolosa è quasi uniforme, la successiva è spezzata in banchi. Con i rovesci e le burrasche il cielo è sempre spezzato. Con pioggia, neve e acquaneve resta chiuso, al massimo con qualche debole schiarita quando le nubi sono al minimo; la nebbia mantiene la sua coltre uniforme e il temporale le sue torri. È solo l'aspetto: il tempo in sé non cambia.

**Secondo il tempo, l'ora e il vento:** con le stagioni e il tempo della partita attivi, i cumuli sono bassi in una mattina umida e salgono man mano che la giornata si scalda. Sono più piatti prima dell'alba e più alti a metà pomeriggio, soprattutto d'estate. Le coltri chiuse di pioggia e neve seguono appena questo ritmo, le nubi temporalesche per niente. I rovesci portano cumuli alti dalla base scura con il cielo azzurro in mezzo, l'acquaneve una coltre bassa e umida, più scura di quella della neve, e la burrasca nuvole basse e lacerate sotto strie alte. Le nuvole basse si inclinano con il vento, tanto più quanto più soffia forte; i veli alti si spostano più in fretta e un po' a destra del vento sottostante. Anche questo riguarda solo l'aspetto.

**Prima della pioggia e dopo:** in una partita con un [clima](../../mechanics/climate.md) il cielo mostra che cosa sta arrivando. Negli ultimi due minuti e mezzo prima di pioggia, acquaneve o neve, dei veli alti si infittiscono nel cielo; poi sotto di essi si chiude una coltre grigia che si abbassa, e il sole è solo un disco pallido che traspare. Prima di una burrasca o di un temporale arrivano solo i veli. Questo segno manca finché già piove, nevica, c'è un temporale o c'è nebbia, e anche con il tempo classico. Per circa tre minuti dopo che la pioggia, la neve o un temporale hanno lasciato il posto a un tempo più asciutto, i cumuli sono più alti. Anche questo riguarda solo l'aspetto.

**Tramonto e alba:** con il [modello Fisico del cielo](#sky-model), quando il sole è pochi gradi sopra l'orizzonte o appena sotto, le creste delle nuvole e i fianchi rivolti verso il sole si accendono d'oro, poi d'arancio e di rosso man mano che scende, contro corpi grigio-violetti; le nuvole lontane dal sole prendono una sfumatura rosa, i veli alti brillano per ultimi e il cielo basso si fa arancione tutt'intorno. Sotto una tempesta, la pioggia o la neve, o con un cielo tutto coperto, l'effetto è scarso o nullo: il crepuscolo resta di un grigio-azzurro ardesia.

**Costo:** i primi tre non costano quasi nulla (circa 0,1 ms). Quanto costa Volumetriche dipende dalla [qualità delle nuvole](#cloud-quality).

## Qualità delle nuvole <!-- #cloud-quality -->

Con Nuvole su Volumetriche: con quanta finezza vengono calcolate le nuvole.

- **Basso:** a un quarto delle dimensioni dello schermo, con il minor numero di passi.
- **Medio** (predefinito): a metà delle dimensioni.
- **Alto:** a dimensione intera, con più passi.
- **Ultra:** a dimensione intera, con il massimo dei passi e una luce più fine.

Basso e Medio vengono ingranditi alle dimensioni dello schermo in modo uniforme, senza bordi squadrettati.

Su Alto e Ultra l'ombra di una nuvola sul terreno ha la forma della nuvola stessa. Su Basso e Medio dipende solo da quante nuvole ci sono sopra.

Con il [Disegno più veloce delle nuvole](#faster-cloud-drawing), Alto e Ultra ricalcolano a ogni fotogramma un quarto dei pixel delle nuvole e riprendono gli altri dai fotogrammi precedenti, spostati con la telecamera e il vento. Così serve circa un terzo del tempo necessario a calcolarli tutti. In una rotazione molto rapida, i bordi morbidi delle nuvole piccole possono mostrare per un attimo un lieve motivo.

**Costo:** è una delle impostazioni grafiche più pesanti. Con molte nuvole in vista, il cielo e le sue nuvole richiedono circa 1 ms per fotogramma su Basso, 3 ms su Alto e 4 ms su Ultra (fino a 6,5 ms quando il cielo riempie la vista), misurati a 1280 x 720 su una Radeon RX 6900 XT; Medio sta tra Basso e Alto. Un'immagine più grande costa di più. Il cielo nascosto dietro il territorio o sotto l'orizzonte non costa nulla.

## Dettaglio delle nuvole <!-- #cloud-detail -->

Con Nuvole su Volumetriche: quanto sono dettagliate le forme delle nuvole.

A ogni livello la superficie delle nuvole è increspata da sbuffi, con pieghe più scure tra l'uno e l'altro.

- **Basso:** una densità uniforme in tutto lo strato di nubi.
- **Medio** (predefinito): nuvole spesse e sottili; una coltre con parti più dense e altre più rade.
- **Alto:** anche nubi temporalesche a torre sotto ampie incudini.
- **Molto alto:** anche gli sbuffi che si fanno ombra a vicenda, più passi attraverso la nuvola e la luce riflessa dal suolo sottostante.
- **Ultra:** anche la luce diffusa molte volte dentro la nuvola, a seconda della densità in quel punto: il cuore spesso delle nuvole è un po' più luminoso e morbido.

**Costo:** i livelli più alti aggiungono letture di texture per ogni pixel di cielo, e Molto alto e Ultra fanno un quarto di passi in più attraverso le nuvole. Ultra non costa praticamente più di Molto alto.

Da Alto in su un cumulonembo ha un'alta parte centrale che digrada in spalle più basse, con cupole e sporgenze lungo i fianchi, e un'incudine di fibre pettinate dal vento con sacche che pendono al di sotto. Le sue torri vivono di vita propria: quando arriva il temporale, un ammasso basso schizza verso l'alto in circa 12 secondi, la testa si gonfia più del gambo e in cima si allarga un'incudine. Quando è passato, si sciolgono in circa 15 secondi: l'incudine si assottiglia, la torre si abbassa e si allarga, si aprono dei buchi e i bordi si sfilacciano. Le ombre a terra seguono. Tutto questo va secondo il tempo di gioco e quindi si ferma quando la partita è in pausa.

> wkbai: prima di questa versione, Ultra corrispondeva all'attuale Molto alto.

## Nubi su due livelli <!-- #two-levels-of-cloud -->

Con Nuvole su Volumetriche. Attivo: gruppi di piccole nuvole stanno più in alto della base piatta dei grandi cumuli, così le nuvole basse si trovano a due altezze. Una coltre chiusa e un temporale restano di un solo pezzo. Disattivato: tutte le nuvole basse hanno la base alla stessa altezza. I [livelli di qualità](quality.md) lo attivano da Molto alto in su; puoi cambiarlo senza perdere il tuo livello. **Costo:** circa 0,1-0,3 ms.

## Disegno più veloce delle nuvole <!-- #faster-cloud-drawing -->

Con Nuvole su Volumetriche, la [qualità delle nuvole](#cloud-quality) su Alto o Ultra e le [ombre delle nuvole](#cloud-shadows) attivate; altrimenti non è disponibile. Attivo (predefinito): ogni fotogramma ridisegna un quarto dei pixel delle nuvole e riprende gli altri dai fotogrammi precedenti. Disattivato: ogni fotogramma li ridisegna tutti. Disattivalo se le nuvole lasciano scie o sfarfallano, per esempio nelle rotazioni molto rapide. Nessun livello di qualità lo cambia, e puoi cambiarlo senza perdere il tuo livello. **Costo:** con molte nuvole in vista, il cielo e le sue nuvole richiedono circa 3 ms per fotogramma su Alto e 4 ms su Ultra se è attivo, circa 7,6 e 11,2 ms se è disattivato (1280 x 720, Radeon RX 6900 XT).

## Nuvole dall'alto <!-- #clouds-from-above -->

Con Nuvole su Volumetriche; disattivato per impostazione predefinita, e nessun livello di qualità lo cambia. Disattivato: le nuvole svaniscono quando la telecamera sale attraverso di esse, e il terreno sottostante resta libero per giocare. Attivo: con la telecamera sopra le nuvole le vedi dall'alto, distese sul terreno, con le colline davanti a loro. È pensato per schermate e filmati, perché le nuvole nascondono il terreno e tutto ciò che vi si trova. **Costo:** circa 5-8,5 ms per fotogramma finché la telecamera è sopra le nuvole, niente finché è sotto.

## Effetti del tempo e delle stagioni <!-- #weather-and-season-effects -->

Quanta parte del tempo viene disegnata, quando la partita ha [stagioni e tempo](../../ui/frontend/skirmish/weather.md#seasons-and-weather):

- **Basso:** un terzo della pioggia e della neve.
- **Medio:** due terzi; neve su tetti e modelli, modelli bagnati più scuri.
- **Alto** (predefinito): tutto; impronte nella neve e nel fango.
- **Ultra:** pioggia e neve aumentate della metà, e più impronte, che durano più a lungo.

Le piene, la neve e il ghiaccio sul terreno e la luce del giorno e della notte vengono disegnati a ogni livello: fanno parte del gioco, non sono una decorazione. **Costo:** soprattutto per il processore, con pioggia battente o neve fitta.

## Qualità della neve <!-- #snow-quality -->

L'aspetto della neve a terra:

- **Basso:** semplici chiazze bianche.
- **Medio** (predefinito): chiazze più morbide che restano visibili fino in lontananza, più azzurre dove la neve è sottile.
- **Alto:** anche il sole che luccica nella neve.
- **Ultra:** su edifici, alberi e unità, inoltre, la neve si posa seguendo il rilievo delle superfici: sulla parte alta di mattoni e pietre, sulle creste della corteccia e sulle foglie rivolte in su; quando si fa più alta riempie gli incavi di ciò che guarda verso l'alto.

**Costo:** molto basso fino ad Alto; Ultra costa un po' di più sui modelli innevati (qualche lettura di texture in più per pixel).

## Qualità del ghiaccio <!-- #ice-quality -->

L'aspetto dell'acqua ghiacciata:

- **Basso:** un semplice grigio-azzurro.
- **Medio** (predefinito): illuminato, con il cielo riflesso e con crepe.
- **Alto:** anche un riflesso lucido, brina scintillante e bolle imprigionate nel ghiaccio.

Su Medio e Alto il ghiaccio è di un bianco grigiastro pallido, illuminato come il terreno aperto intorno. Quando c'è neve, una spolverata copre il ghiaccio con accumuli più larghi, e il ghiaccio basso lungo le rive resta sotto la neve.

I buchi che l'artiglieria apre nel ghiaccio ([rompere il ghiaccio](../../mechanics/seasons-weather.md#breaking-the-ice)) appaiono a ogni livello come lastre spezzate e blocchi galleggianti, con un'illuminazione piatta su Basso.

**Costo:** molto basso.

## Superfici bagnate dalla pioggia <!-- #wet-surfaces-in-rain -->

Come appaiono bagnati il terreno e tutto ciò che vi sta sopra, sotto la pioggia e finché non si è asciugato:

- **Disattivato:** il suolo e i modelli bagnati sono solo più scuri.
- **Basso:** anche lucidi: il suolo, gli edifici, le unità e i fili d'erba riflettono il cielo e il sole.
- **Alto** (predefinito): anche pozzanghere sul terreno più pianeggiante, con i cerchi delle gocce di pioggia.

## Arcobaleni <!-- #rainbows -->

Attivato (predefinito): può comparire un arcobaleno dalla parte opposta al sole, quando il sole è basso e splende mentre piove o ha appena smesso di piovere.

## Aria tremolante durante le ondate di caldo <!-- #heat-shimmer-in-a-heatwave -->

Attivato (predefinito): durante un'ondata di caldo, di giorno l'aria in lontananza tremola leggermente.

> wkbai: l'originale ha un cielo dipinto e un'ombra delle nuvole che scorre, conservati da Originale. Tutto il resto di questa pagina è un'aggiunta di wkbai.
