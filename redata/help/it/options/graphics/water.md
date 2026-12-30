---
title: Acqua
order: 40
translation-of: 52b1f4ee4c04
---

# Acqua <!-- #water -->

Mari, laghi e fiumi, e le cascate e cascatelle dove i fiumi scendono di livello.

![Grafica > Acqua](shot:options-water)

## Acqua <!-- #water -->

Come viene disegnata l'acqua. Un clic passa al livello successivo.

- **Originale:** l'acqua dell'originale: due strati della texture dell'acqua della mappa che scorrono uno sull'altro.
- **Disattivato:** una tinta unita.
- **Molto basso:** la texture dell'acqua con onde increspate e il luccichio del sole.
- **Basso:** anche il cielo riflesso (con le [nuvole volumetriche](sky-weather.md#clouds), anche le forme delle nuvole e le celle temporalesche, sui laghi, sul mare e sul ghiaccio; si disattiva con [Nuvole riflesse nell'acqua](#clouds-in-the-water)), acqua profonda più scura, ombre delle nuvole, schiuma lungo le rive, un aspetto diverso per i fiumi e per il mare, e brevi riflessi del territorio.
- **Medio:** l'aspetto del mare aperto di Alto su una superficie piatta, con riflessi più lunghi.
- **Alto** (predefinito): la superficie stessa si muove con le onde, con schiuma sulle creste e nella risacca. Richiede una scheda grafica capace di tassellare; senza, l'aspetto è quello di Medio.

  Le creste bianche dipendono dal vento: nessuna fino alla brezza tesa, di più quanto più soffia forte, di più negli ultimi 150 m prima di una riva su cui corrono le onde e di meno al largo. Una cresta che si frange è bianca al centro e lascia dietro di sé una rete di fili di schiuma strappati. La sua luminosità segue la luce, quindi di notte non brilla.
- **Molto alto:** a metà tra Alto e Ultra.
- **Ultra:** onde più fini fino a maggiore distanza, e i riflessi più lunghi. Dodici onde di lunghezze indipendenti corrono intorno alla direzione del vento, così non si nota alcun motivo che si ripete.

**Costo:** in una vista con un grande fiume e una cascata, Originale ha richiesto 4,8 ms per fotogramma, Alto 5,4 e Ultra 5,7 (acqua e cascate insieme, Radeon RX 6900 XT); da allora le onde di Ultra sono diventate circa un terzo più veloci. Con l'acqua su Ultra, il primo avvio di una nuova versione di wkbai può durare diversi minuti, mentre il suo shader viene preparato per la tua scheda grafica; gli avvii successivi usano quello salvato.

**Il mare lontano:** con [Estendi la mappa](terrain-grass.md#extend-map), il mare oltre il bordo della mappa ha onde e increspature secondo la forza e la direzione del vento, fino all'orizzonte: con la calma riflette il territorio, con vento forte l'immagine riflessa si spezza. L'acqua vicina sfuma in quella lontana con la distanza, quindi dove finisce la mappa non si vede alcun bordo né rettangolo, e l'acqua lontana non diventa uno specchio.

## Fiumi che scorrono <!-- #flowing-rivers -->

Con Acqua su Basso o superiore; attivato in modo predefinito. I fiumi scorrono verso valle invece di incresparsi sul posto, seguendo i corsi della mappa. **Costo:** non misurabile. Quando si carica una mappa con molti fiumi, calcolare la corrente richiede un momento.

## Cascate <!-- #waterfalls -->

Le cascate e cascatelle dove i fiumi dipinti scendono di livello, e le rapide, cascatelle e cascate dei fiumi in pendenza di una cartella di mappa ([fiumi con acqua](../../ui/editor/map-format.md#the-land-from-a-plan)):

Le rapide sono disegnate come acqua che corre: teste bianche, fili di schiuma lungo la corrente e lingue limpide tra l'uno e l'altro.

- **Disattivato:** nessuna (non ne ha nemmeno l'originale).
- **Basso:** il velo d'acqua che cade e le cascatelle.
- **Medio:** anche schiuma sull'acqua sottostante e un po' di nebbiolina.
- **Alto** (predefinito): anche la trasparenza del velo, che si strappa in filamenti sempre più veloci mentre cadono, più nebbiolina e spruzzi. Il velo trasparente richiede Acqua su Basso o superiore.
- **Ultra:** i dettagli più fini, un velo che ondeggia, cerchi che si allargano dalla sua base, tutta la nebbiolina e tutti gli spruzzi.

**Costo:** è compreso in quello dell'acqua qui sopra; solo dove si vede una cascata.

## Riflessi sull'acqua in screen space <!-- #screen-space-water-reflections -->

Con Acqua su Basso o superiore; attivato in modo predefinito. L'acqua riflette il territorio, gli edifici e le unità sopra di essa, per quanto si vedono sullo schermo. Disattivato: riflette solo il cielo (e i riflessi in ray tracing, se attivati).

## Riflessi sull'acqua in ray tracing <!-- #ray-traced-water-reflections -->

Con Acqua su Basso o superiore; disattivato in modo predefinito. Edifici, alberi e unità si riflettono anche dove sono fuori dallo schermo o nascosti, tracciando raggi. Il territorio continua ad apparire nei riflessi in screen space. Richiede una scheda grafica con ray tracing; vedi [Grafica](index.md#ray-tracing). **Costo:** circa 0,3–0,4 ms, per lo più per preparare a ogni fotogramma la scena per i raggi. Se è attivato anche Ombre in ray tracing, i due insieme costano meno, perché la mappa delle ombre non viene più disegnata.

## Nuvole riflesse nell'acqua <!-- #clouds-in-the-water -->

Con Acqua su Basso o superiore e Nuvole su Volumetriche; attivato in modo predefinito. Laghi, mare e ghiaccio riflettono le forme delle nuvole e le torri di un temporale, che si spostano insieme alle nuvole in cielo; le onde le spezzano. Disattivato: l'acqua riflette solo i colori del cielo, ingrigiti in modo uniforme dalla nuvolosità. **Costo:** circa 0,1 ms.

> wkbai: l'acqua dell'originale è il livello Originale. Tutto ciò che sta sopra, la corrente e le cascate sono aggiunte di wkbai.
