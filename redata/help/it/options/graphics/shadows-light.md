---
title: Ombre e luce
order: 30
translation-of: ae94f15125e2
---

# Ombre e luce <!-- #shadows-and-light -->

Le ombre del sole e l'altra luce che cade sul territorio: quella dei fuochi, quella del cielo e quella che rimbalza dal suolo e dai muri.

![Grafica > Ombre e luce](shot:options-lighting)

## Ombre degli edifici <!-- #building-shadows -->

Attivato (predefinito): edifici e alberi proiettano ombre alla luce del sole. Disattivato: nessuna ombra, e le impostazioni che ne dipendono non sono disponibili.

wkbai dà ombre anche alle cose immobili che nell'originale non ne hanno: rovine ed edifici distrutti (anche quelle del cerchio di pietre), affioramenti di pietra, giacimenti d'oro, relitti, alberi caduti, sassi, ceppi, portali, l'osservatorio, la bottega della pietra, la taverna di campagna, il piedistallo della statua, il fantoccio da addestramento, il carro di rifornimenti rotto e i giganti.

## Luce nelle ombre degli edifici <!-- #light-in-building-shadows -->

Con Ombre degli edifici: quanta luce resta nelle ombre, da 0 (nero) a 1 (nessuna ombra). Predefinito 0,71, quello dell'originale.

## Ombre delle mura <!-- #wall-shadows -->

Con Ombre degli edifici; attivato in modo predefinito. Anche mura e palizzate proiettano ombre. Nell'originale non ne hanno.

## Dettaglio delle ombre degli edifici <!-- #building-shadow-detail -->

Con Ombre degli edifici: quanto sono nitide le ombre.

- **Originale** (predefinito): come nell'originale.
- **Alto:** due volte più fini.
- **Molto alto:** quattro volte più fini.

La mappa delle ombre più fine ha effetto dalla prossima mappa. **Costo:** più memoria grafica e un po' più di tempo per disegnare le ombre.

## Ombre dei personaggi <!-- #character-shadows -->

Attivato (predefinito): le unità proiettano ombre. In wkbai le proiettano anche galline, pecore, carretti, contadini al lavoro nei campi e scudieri, che nell'originale ne sono privi.

## Ombre reali dei personaggi <!-- #real-character-shadows -->

Con Ombre dei personaggi e Ombre degli edifici; attivato in modo predefinito. Le unità proiettano ombre con la loro vera forma, che si muovono con loro, al posto della macchia scura rotonda che l'originale mette sotto ognuna.

## Ombre in ray tracing <!-- #ray-traced-shadows -->

Con Ombre degli edifici; disattivato in modo predefinito. Le ombre che edifici, alberi e unità gettano al sole vengono tracciate raggio per raggio invece che disegnate da una mappa delle ombre, quindi sono esatte a qualsiasi distanza e mai squadrettate. Richiede una scheda grafica con ray tracing; vedi [Grafica](index.md#ray-tracing). **Costo:** meno lavoro di prima per il processore, ma di più per la scheda grafica: nel test delle prestazioni di wkbai, circa 5–6 ms in più di tempo della scheda grafica per fotogramma rispetto alla mappa delle ombre che sostituiscono (10 ms in tutto invece di 4,4, Radeon RX 6900 XT). Dove è il processore a frenare il gioco, come sul computer di prova, il gioco va comunque più veloce; con una scheda grafica più debole può rallentare.

## Ombre di contatto <!-- #contact-shadows -->

Attivato (predefinito): le piccole ombre nei punti in cui i piedi delle unità, le staccionate e i muri toccano il suolo, che le ombre normali sono troppo grossolane per mostrare. **Costo:** basso.

## Ombre degli alberi al suolo <!-- #tree-ground-shadows -->

Attivato da Basso in su (disattivato con Originale). La mappa delle ombre del sole copre solo un tratto davanti alla telecamera, quindi gli alberi più lontani restavano senza ombra. Con questa opzione ognuno di loro riceve un'ombra morbida al suolo, quella del piede e quella della chioma dalla parte opposta al sole, scura quanto le ombre normali, che compare gradualmente dove quelle finiscono. Non viene usata con le [ombre in ray tracing](#ray-traced-shadows), che danno già un'ombra a ogni albero. **Costo:** basso.

## Luce dei fuochi <!-- #light-from-fires -->

Attivato (predefinito): i fuochi illuminano il suolo e i modelli intorno a sé: edifici in fiamme, frecce infuocate, incantesimi di fuoco, fino a 16 alla volta. Con [Fuoco](#fire) su Basso o Alto la luce è più arancione, tremola e ondeggia con le fiamme; su Alto è anche più forte e arriva più lontano quanto più un edificio è danneggiato. I fuochi vicini condividono un'unica luce più grande, un albero in fiamme illumina un'area più ampia e le finestre illuminate conservano la loro luce accanto a un grande fuoco. Di giorno il sole sovrasta la luce dei fuochi; di notte è più forte. Molti fuochi vicini non illuminano il suolo più di pochi.

## Fuoco <!-- #fire -->

L'aspetto dei fuochi.

- **Originale:** le immagini delle fiamme del gioco originale.
- **Basso:** fiamme disegnate che salgono e guizzano, immerse nell'edificio che brucia invece che davanti a esso, con fuliggine che si dirada e svanisce salendo, e una colonna di fumo sopra l'edificio in fiamme.
- **Alto** (predefinito): le fiamme di Basso, più fini, con un alone intorno a ogni fuoco, una colonna di fumo più densa e l'aria calda che tremola sopra le fiamme.

Con Basso e Alto le fiamme si piegano e vanno alla deriva con il [vento](../../mechanics/seasons-weather.md#wind), e un albero in fiamme manda su un'unica colonna di fumo. La [luce dei fuochi](#light-from-fires) è più arancione, tremola e ondeggia con le fiamme. Basso e Alto richiedono i renderer migliorati; senza, i fuochi appaiono come con Originale. Il fuoco è solo una questione d'aspetto: non cambia nulla nella partita, e le registrazioni restano le stesse.

## Luce dal cielo <!-- #light-from-the-sky -->

Attivato (predefinito): il territorio e i modelli sono illuminati dai colori del cielo in base a quanto cielo «vedono», quindi le valli, gli spazi tra le case e i lati in ombra sono più scuri e prendono la tinta del cielo; dove il cielo è nascosto, supplisce la luce del sole riflessa dal suolo. Disattivato: la regola semplice dell'originale, che lascia ogni pendio almeno un po' illuminato. **Costo:** circa 0,3 ms.

## Luce indiretta (GI dinamica) <!-- #bounced-light-dynamic-gi -->

Con Luce dal cielo. La luce del sole, della luna, del cielo e dei fuochi rimbalza dal suolo e dagli edifici su ciò che li circonda, con il colore della superficie da cui rimbalza.

- **Disattivato** (predefinito): solo il rimbalzo semplice di Luce dal cielo.
- **Basso:** dal suolo e dagli edifici, una volta.
- **Alto:** anche dalle unità, due volte, raccolta da più lontano.
- **Ultra:** come Alto, e in più di notte le finestre illuminate, i fuochi e le lampade degli edifici danno luce vera dal punto in cui si trovano, nel loro colore.

**Costo:** Basso circa 0,1 ms, Alto circa 0,2–0,3 ms; le luci delle finestre di Ultra aggiungono qualche centesimo.

## Intensità della luce indiretta <!-- #bounced-light-strength -->

Con Luce indiretta attivata: quanto è forte il rimbalzo, da 0 a 3, predefinito 1.

## Intensità della luce delle finestre (Ultra) <!-- #window-light-strength-ultra -->

Con Luce indiretta su Ultra: quanto è forte la luce di finestre, fuochi e lampade, da 0 a 3, predefinito 1, oltre al rimbalzo.

## Distanza delle luci notturne <!-- #night-light-distance -->

Fin dove arriva, dal punto che stai guardando, la luce di finestre, lampade, torce e fuochi: da 100 a 600, predefinito 240. Le luci brillano a piena forza fino al 70% di questa distanza e poi sfumano, così compaiono e scompaiono gradualmente mentre ti sposti. Una distanza maggiore costa un po' di più con Luce indiretta su Ultra.

## Foschia del tempo (nebbia nell'aria) <!-- #weather-haze-air-fog -->

Attivato (predefinito): la foschia in lontananza segue il tempo. L'aria asciutta e limpida dopo la pioggia ti fa vedere lontano; una giornata estiva umida o torrida è più velata; pioggia, neve e pioggerella accorciano la vista, soprattutto la pioggia battente e la bufera; la polvere di una siccità rende l'aria calda e velata; e in una mattina di nebbia questa ristagna nelle valli. Le nuvole e le terre lontane sfumano nella stessa foschia, che in ogni direzione prende il colore del cielo, più luminosa verso il sole. Anche il cielo si fa più lattiginoso con la foschia. Disattivato: la nebbia come prima, alla stessa distanza con qualsiasi tempo. Non ha effetto quando è attivato Senza nebbia o Distanze della nebbia a scelta, né in una partita con [giorno e notte e stagioni](../../ui/frontend/skirmish/weather.md) entrambi disattivati nella sala.

- **Costo:** molto basso.

## Banchi di nebbia (tipi di nebbia) <!-- #fog-banks-kinds-of-fog -->

Attivato (da Alto in su): in una partita con [Tipi di nebbia](../../ui/frontend/skirmish/weather.md#kinds-of-fog) attivato nella sala, la nebbia mattutina, la nebbia marina e le nubi sulle cime delle colline vengono disegnate dove si trovano, come banchi con una sommità. Disattivato: una nebbia bassa e sottile su tutta la mappa sostituisce la nebbia mattutina e quella marina, e le nubi sulle colline non vengono disegnate. Le regole sono le stesse in entrambi i casi: dove c'è nebbia si vede poco lontano, disegnata o no. Richiede Foschia del tempo; con [Senza nebbia](view-fog.md#fog-off) o [Distanze della nebbia a scelta](view-fog.md#own-fog-distances) attivato, nessuna di queste nebbie viene disegnata.

- **Costo:** basso, e nullo finché non c'è una nebbia di questo tipo.

## Occlusione ambientale <!-- #ambient-occlusion -->

Attivato (predefinito): gli angoli, il suolo sotto gli edifici e gli spazi tra le cose sono un po' più scuri, come nella luce vera. **Costo:** basso.

## Intensità dell'occlusione ambientale <!-- #ambient-occlusion-strength -->

Con Occlusione ambientale attivato: quanto si scuriscono quei punti, da 0 (per niente) a 1, predefinito 0,7. Il raggio d'azione si imposta nel [file delle impostazioni](../config-file.md#ssaoradius).

> wkbai: l'originale ha le ombre degli edifici (con il dettaglio Originale, senza le mura), le ombre rotonde delle unità e la sua illuminazione semplice. Tutto il resto di questa pagina è un'aggiunta di wkbai.
