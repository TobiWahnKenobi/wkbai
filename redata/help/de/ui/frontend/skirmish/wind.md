---
title: Reiter „Wind & Gezeiten“
order: 35
translation-of: b91387bd8501
---

# Wind & Gezeiten <!-- #wind--tides -->

Nur in wkbai: ein Wind, der über die ganze Karte weht, und Ebbe und Flut des Meeres, für alle Spieler gleich. Links stellst du Wind und Gezeiten ein; rechts steht, was der Wind im Spiel bewirkt.

![Der Reiter „Wind & Gezeiten“ mit eingeschaltetem Wind](shot:frontend-skirmish-wind)

## Wind <!-- #wind -->

Am Anfang an. Der Wind hat eine Richtung und eine Stärke, und beides ändert sich im Lauf des Spiels. Wolken, Regen und Schnee, Rauch und Flammen, die Wellen des Meeres, das Gras, die Banner und die Bäume bewegen sich mit ihm. Aus: Alles sieht aus wie bisher, mit einer leichten, gleichmäßigen Brise, und der Wind ändert nichts am Spiel.

Die folgenden Einstellungen erscheinen, wenn er an ist.

## Richtung <!-- #from -->

Woher der Wind kommt. Ein Klick nimmt die nächste Möglichkeit, einmal rund um den Kompass.

- **Zufällig (meist Westen)** (am Anfang): für jedes Spiel neu gewählt, irgendwo auf der Westseite des Kompasses (von Südsüdosten über Westen bis Nordnordwesten), wie die Westwinde über Europa. Mit Jahreszeiten und einem [Klima](../../../mechanics/climate.md) bringt stattdessen jede Wetterlage ihren eigenen Wind mit, meist den, der auf dem Breitengrad der Karte vorherrscht (die Passatwinde, die Westwinde oder die polaren Ostwinde), ab und zu auch aus irgendeiner Richtung ([Wind](../../../mechanics/seasons-weather.md#wind)).
- **Norden**, **Nordnordosten**, **Nordosten**, **Ostnordosten**, **Osten** und so weiter rund um den Kompass, die 16 Richtungen bis **Nordnordwesten**: das ganze Spiel über von dort. Norden ist auf der Minikarte oben.

## Stärke <!-- #strength -->

Wie stark der Wind weht. Ein Klick nimmt die nächste Möglichkeit.

- **Nach dem Wetter** (am Anfang): Das Wetter bestimmt die Stärke. Still bei Nebel, leicht bei einer Hitzewelle, eine Brise bei klarem oder bewölktem Himmel, frisch bei Regen, Schneeregen, Schauern und Dürre, stark bei Starkregen, stürmisch bei Gewitter, Schneesturm und Sturm. Ein Klima macht ihn stärker oder schwächer, und Fronten bringen Böen. Wechselt das Wetter, frischt der Wind innerhalb von etwa 40 Sekunden passend dazu auf oder flaut ab, schneller, wenn ein Sturm aufzieht. Ohne Jahreszeiten bestimmt ihn der Himmel, der unter [Jahreszeiten & Wetter](weather.md#clouds) gewählt ist.
- **Windstill**, **Leicht**, **Brise**, **Stark**, **Sturm**: das ganze Spiel über etwa diese Stärke.

In beiden Fällen schwillt er immer wieder ein wenig an und ab und hat Böen.

## Wechselt die Richtung <!-- #changes-direction -->

Am Anfang an. Der Wind dreht langsam, bis zu 35 Grad nach beiden Seiten seiner Richtung, bei Stürmen schneller. Aus: Er behält seine Richtung das ganze Spiel über; nur eine durchziehende Front dreht ihn mit einem Klima trotzdem für ein paar Minuten.

## Wirkung auf das Spiel <!-- #effects-on-the-game -->

Am Anfang an. Aus: Der Wind ist nur zu sehen. An: Er bewirkt Folgendes:

- **Waldbrände:** Mit [Jahreszeiten](weather.md#seasons-and-weather) brechen bei einer Hitzewelle oder Dürre im Wind öfter Brände im Gelände aus. Sie breiten sich schneller und weiter aus, meist mit dem Wind, brennen heißer und kürzer und setzen öfter Gebäude in Brand. Bei starkem Wind werfen sie Funken weit vor die Flammen.
- **Windkälte:** Mit Jahreszeiten macht Wind die Kälte schärfer: etwa 1,5 Grad kälter bei schwacher Brise, 5 bei Sturm. Einheiten im Freien frieren früher, am meisten im Schneesturm. Bei Hitze kühlt er sie ein wenig.
- **Boote:** Mit dem Wind im Rücken fahren sie schneller, gegen ihn langsamer ([Schiffe](../../../mechanics/naval.md#sailing-and-the-wind)).

Der Wind treibt auch die Wellen des Meeres hoch: höher und länger, je stärker er weht und je mehr offenes Wasser auf der Windseite liegt, niedrig auf einem See, gar keine bei Windstille, und sie laufen in seine Richtung. Die Brandung bricht an den Küsten, auf die die Wellen zulaufen; an einer windgeschützten Küste plätschert es nur. Ohne Wind sind die Wellen wie im Original.

## Ebbe und Flut <!-- #ebb-and-tide -->

Am Anfang an. Das offene Meer fällt und steigt zweimal am Spieltag: am stärksten bei Neu- und Vollmond (Springtide), am schwächsten bei Halbmond (Nipptide). Bei Ebbe waten Einheiten über das Watt; das steigende Wasser schneidet denen, die noch draußen sind, den Weg ab; Boote laufen auf Grund. Seen und Flüsse haben keine Gezeiten, und höher als bis zur Wasserlinie der Karte steigt die Flut nie. Das geht mit und ohne Wind. Siehe [Ebbe und Flut](../../../mechanics/tides.md). Aus: Das Meer bleibt an der Wasserlinie der Karte.

Wie sich Bäume und Gras im Wind bewegen, stellst du für dich selbst in der Grafik ein: Optionen, „Gelände und Gras“, [Bäume im Wind](help:option/windTrees) und [Gras im Wind](help:option/grassWind). Der [Windmesser](../../hud/top-bar.md#wind-gauge) zeigt den Wind während des Spiels.

> wkbai: Das Originalspiel kennt weder Wind noch Gezeiten. Ist beides aus, spielt es sich wie früher. In der Kampagne gibt es beides nicht.
