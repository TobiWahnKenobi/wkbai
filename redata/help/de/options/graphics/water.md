---
title: Wasser
order: 40
translation-of: 52b1f4ee4c04
---

# Wasser <!-- #water -->

Meere, Seen und Flüsse und die Wasserfälle und Kaskaden, wo Flüsse abfallen.

![Grafik > Wasser](shot:options-water)

## Wasser <!-- #water -->

Wie das Wasser gezeichnet wird. Ein Klick wählt die nächste Stufe.

- **Original:** das Wasser des Originals: zwei Schichten der Wassertextur der Karte, die übereinander hinwegziehen.
- **Aus:** eine einfache Farbe.
- **Sehr niedrig:** die Wassertextur mit gekräuselten Wellen und dem Glitzern der Sonne.
- **Niedrig:** auch der Himmel spiegelt sich darin (mit [volumetrischen Wolken](sky-weather.md#clouds) auch die Formen der Wolken selbst und Gewitterzellen, auf Seen, dem Meer und dem Eis; abschaltbar mit [Wolken im Wasser](#clouds-in-the-water)), tieferes Wasser ist dunkler, dazu Wolkenschatten, Schaum an den Ufern, ein unterschiedliches Aussehen für Flüsse und Meer und kurze Spiegelungen des Landes.
- **Mittel:** das offene Meer sieht aus wie bei Hoch, aber auf einer flachen Oberfläche, mit längeren Spiegelungen.
- **Hoch** (Standard): Die Oberfläche selbst bewegt sich in Wellen, mit Schaum auf den Kämmen und in der Brandung. Braucht eine Grafikkarte, die Tessellation beherrscht; ohne sieht es aus wie Mittel.

  Die Schaumkronen richten sich nach dem Wind: keine bis zu einer schwachen Brise, mehr, je stärker er weht, mehr auf den letzten 150 m vor einem Ufer, auf das die Wellen zulaufen, und weniger draußen auf dem Meer. Ein brechender Kamm ist in der Mitte weiß, dahinter liegt ein Netz zerrissener Schaumfäden. Seine Helligkeit folgt dem Licht, er leuchtet also nachts nicht.
- **Sehr hoch:** zwischen Hoch und Ultra.
- **Ultra:** feinere Wellen weiter draußen und die längsten Spiegelungen. Zwölf Wellen, deren Längen nichts miteinander zu tun haben, laufen um die Windrichtung herum, sodass sich kein Muster wiederholt.

**Kosten:** Bei Blick auf einen großen Fluss und einen Wasserfall brauchte Original 4,8 ms pro Bild, Hoch 5,4 und Ultra 5,7 (Wasser und Wasserfälle zusammen, Radeon RX 6900 XT); die Wellen von Ultra sind seitdem etwa um ein Drittel schneller geworden. Beim ersten Start einer neuen Version von wkbai kann es mit Wasser auf Ultra mehrere Minuten dauern, bis sein Shader für deine Grafikkarte vorbereitet ist; spätere Starts nutzen den gespeicherten.

**Das ferne Meer:** Mit [Karte erweitern](terrain-grass.md#extend-map) hat das Meer jenseits des Kartenrands bis zum Horizont Wellen und eine Rauheit nach Stärke und Richtung des Windes: Bei Windstille spiegelt es das Land, bei starkem Wind zerfällt das Spiegelbild. Das nahe Wasser geht mit der Entfernung darin über; so gibt es keine Kante und kein Rechteck, wo die Karte endet, und weit entferntes Wasser wird nicht zum Spiegel.

## Fließende Flüsse <!-- #flowing-rivers -->

Mit Wasser ab Niedrig; standardmäßig an. Flüsse fließen stromabwärts, statt sich auf der Stelle zu kräuseln, und folgen dabei den Flüssen der Karte. **Kosten:** keine messbaren. Beim Laden einer Karte mit vielen Flüssen dauert das Berechnen der Strömung einen Moment.

## Wasserfälle <!-- #waterfalls -->

Die Wasserfälle und Kaskaden, wo gemalte Flüsse abfallen, und die Stromschnellen, Kaskaden und Wasserfälle an den Flüssen mit Gefälle aus einem Kartenordner ([Flüsse mit Wasser](../../ui/editor/map-format.md#the-land-from-a-plan)):

Stromschnellen werden als fließendes Wasser gezeichnet: weiße Köpfe, Schaumfäden entlang der Strömung und klare Zungen dazwischen.

- **Aus:** keine (auch das Original hat keine).
- **Niedrig:** der fallende Wasserschleier und die Kaskaden.
- **Mittel:** auch Schaum auf dem Wasser darunter und etwas Sprühnebel.
- **Hoch** (Standard): auch der Blick durch den Schleier, der in Strähnen zerreißt, die im Fallen schneller werden, mehr Sprühnebel und Gischt. Der durchsichtige Schleier braucht Wasser ab Niedrig.
- **Ultra:** die feinsten Details, ein schwankender Schleier, Ringe, die sich von seinem Fuß ausbreiten, aller Sprühnebel und alle Gischt.

**Kosten:** Teil der Kosten des Wassers oben; nur wo ein Wasserfall zu sehen ist.

## Wasserspiegelungen (Screen-Space) <!-- #screen-space-water-reflections -->

Mit Wasser ab Niedrig; standardmäßig an. Das Wasser spiegelt das Land, die Gebäude und die Einheiten darüber, soweit sie auf dem Bildschirm zu sehen sind. Aus: Es spiegelt nur den Himmel (und die Spiegelungen mit Raytracing, wenn sie an sind).

## Wasserspiegelungen (Raytracing) <!-- #ray-traced-water-reflections -->

Mit Wasser ab Niedrig; standardmäßig aus. Durch Strahlenverfolgung spiegeln sich Gebäude, Bäume und Einheiten auch dann, wenn sie außerhalb des Bildschirms oder verdeckt sind. Das Land zeigen weiterhin die Screen-Space-Spiegelungen. Braucht eine Grafikkarte mit Raytracing; siehe [Grafik](index.md#ray-tracing). **Kosten:** etwa 0,3 bis 0,4 ms, das meiste davon, um in jedem Bild die Szene für die Strahlen aufzubauen. Sind auch die Raytracing-Schatten an, kosten beide zusammen weniger, weil die Schattenkarte nicht mehr gezeichnet wird.

## Wolken im Wasser <!-- #clouds-in-the-water -->

Mit Wasser ab Niedrig und volumetrischen Wolken; standardmäßig an. Seen, das Meer und das Eis spiegeln die Formen der Wolken selbst und die Türme eines Gewitters, die mit den Wolken am Himmel ziehen; die Wellen zerreißen sie. Aus: Das Wasser spiegelt nur die Farben des Himmels, gleichmäßig vergraut durch die Bewölkung. **Kosten:** etwa 0,1 ms.

> wkbai: Das Wasser des Originals ist die Stufe Original. Alles darüber, die Strömung und die Wasserfälle gibt es nur in wkbai.
