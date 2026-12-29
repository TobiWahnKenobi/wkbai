---
title: Ebbe und Flut
order: 106
translation-of: 3d4056041a30
---

# Ebbe und Flut <!-- #ebb-and-tide -->

Ist [Ebbe und Flut](../ui/frontend/skirmish/wind.md#ebb-and-tide) in der Lobby an (anfangs ist es so), fällt und steigt das offene Meer zweimal am Spieltag, für alle Spieler gleich. Das Wasser auf der Karte, wie ihr Erbauer es gezeichnet hat, ist der höchste Stand der Flut: Es sinkt nur darunter, das Land, die Gebäude und die Häfen am Ufer werden also nie überflutet.

## Der Tag und der Monat der Gezeiten <!-- #the-tides-day-and-month -->

- **Zweimal Hochwasser und zweimal Niedrigwasser je Spieltag.** Beim 20-Minuten-Tag kommt etwa alle 10 Minuten ein Hochwasser. Der Mond geht jeden Tag etwas später auf, und die Hochwasser kommen mit ihm etwas später.
- **Springtide und Nipptide:** Bei Neu- und Vollmond sind die Gezeiten am stärksten (Springtide): von der Wasserlinie der Karte bis zum vollen Tidenhub hinunter. Bei Halbmond sind sie am schwächsten (Nipptide): etwa ein Drittel des Hubs (37 %), sodass selbst das Hochwasser etwas unter der Linie bleibt.
- Die [Wetterzeile](../ui/hud/top-bar.md#weather-line) zeigt die Gezeiten, zum Beispiel „Flut, Hochwasser in 1,5 Std. (Springtide)“ (Spielstunden).

## Wo die Gezeiten wirken <!-- #where-the-tide-runs -->

- **Nur das offene Meer** hat Gezeiten: das Meer, das bis an den Kartenrand reicht. Seen, Flüsse und eingeschlossenes Wasser haben keine. In einer Flussmündung laufen die Gezeiten über ein paar Felder aus, sodass das Wasser keine Stufe hat.
- **Der Tidenhub** (vom Hochwasser zum Niedrigwasser bei Springtide) beträgt an einer offenen Küste etwa 1,5 m. Flache Küstengewässer und Buchten bekommen mehr, bis 3 m; ein größtenteils von Land umschlossenes Meer weniger, bis hinunter auf einen Viertelmeter.
- Eine Karte kann je Meeresregion einen eigenen Hub und die Stunde ihres Hochwassers festlegen ([der Bereich „Gezeiten“ im Editor](../ui/editor/tides.md)).
- Die Gezeiten enden am Kartenrand: Das dahinter gezeichnete Meer bleibt auf der Linie der Karte.

## Watt und Übergänge <!-- #flats-and-crossings -->

- Einheiten waten durch Meerwasser bis 1,5 m Tiefe, wie sie durch Furten waten. Bei Niedrigwasser fallen Watt und Sandbänke vor der Küste trocken: Einheiten gehen darüber, und ihre Wege führen darüber, wenn das kürzer ist.
- Bei Hochwasser ist das Watt wieder Meer. Solange das Wasser steigt, meiden Wege das Watt; solange es fällt, nutzen sie es.

## Von der Flut abgeschnitten <!-- #cut-off-by-the-flood -->

Eine Einheit, die noch draußen auf dem Watt ist, wenn das Wasser über 1 m zurückkommt (Untote 0,5 m), steht im tiefen Wasser. Sie verliert 5 % ihrer Trefferpunkte pro Sekunde (Untote 10 %; Belagerungsgeräte versinken) und schwimmt zum nächsten Land, auf dem sie stehen kann, wie bei einer [Überschwemmung](seasons-weather.md). Hol deine Einheiten zurück, bevor das Wasser steigt.

## Schiffe auf Grund <!-- #boats-aground -->

Ein Schiff braucht 0,8 m Wasser. Lässt das fallende Wasser weniger übrig, läuft es auf Grund: Es kann sich nicht bewegen, bis das Wasser wiederkommt (auf 0,9 m), und ist so lange leichte Beute. Die Wege der Schiffe meiden zu flaches Wasser. Ein Hafen in flachem Wasser kann bei Niedrigwasser für ein Schiff eine Zeit lang unerreichbar sein ([Schiffe](naval.md)).

## Die Computergeneräle <!-- #the-ai-generals -->

Die KI kennt die Gezeiten: Sie holt ihre Einheiten vom Watt, bevor das Wasser zurückkommt, hält einen Angriff über das Watt bis zur Ebbe zurück (höchstens 4 Minuten) und landet Truppen nur dort, wo das Wasser tief genug bleibt.

## Wie es aussieht <!-- #how-it-looks -->

- Der Meeresspiegel sinkt mit der Ebbe, und Meeresgrund und Watt werden sichtbar.
- Der Boden, den das Wasser verlassen hat, ist dunkel und nass, mit Pfützen in den Mulden und einem Glanz von Himmel und Sonne; der Streifen knapp über dem fallenden Wasser ist am nassesten.
- Liegt Schnee, so liegt er bis hinunter ans Wasser, wie es gerade steht: Das Watt, das die Ebbe freigibt, ist weiß wie das Land, nicht dunkel.

> wkbai: Im Originalspiel gibt es keine Gezeiten. Ist „Ebbe und Flut“ aus oder hat eine Karte kein offenes Meer, bleibt das Meer auf der Linie der Karte. Spielstände und Aufzeichnungen bewahren die Einstellungen der Gezeiten; der Wasserstand selbst ergibt sich aus der Uhr des Spiels, sodass jeder Computer dieselben Gezeiten sieht.
