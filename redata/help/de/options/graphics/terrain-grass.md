---
title: Gelände und Gras
order: 50
translation-of: 55d007fd5509
---

# Gelände und Gras <!-- #terrain-and-grass -->

Der Boden: seine Form und sein Glanz, das Land, das jenseits des Kartenrands gezeichnet wird, das Gras darauf und wie sich Bäume und Gras im Wind bewegen.

![Grafik > Gelände und Gras](shot:options-terrain)

## Boden-Fresnel (Himmelsglanz) <!-- #ground-fresnel-sky-sheen -->

Wie stark der Boden den Himmel spiegelt, wenn du in flachem Winkel darüber schaust, wie es echter Boden tut: 0 (aus) bis 1, Standard 0,35. **Kosten:** etwa 0,1 ms, wenn viel ferner Boden zu sehen ist.

## Gelände-Tessellation <!-- #terrain-tessellation -->

Nahe der Kamera wird der Boden in feinere Stücke geteilt und zwischen den Höhenpunkten der Karte geglättet, sodass Hügel rund sind statt kantig. Gebäude und Einheiten stehen auf dem geglätteten Boden; die Höhen, mit denen das Spiel rechnet, ändern sich nicht. Auf wkbais eigenen Karten bleiben Klippen, die schräg durch das Raster laufen, gerade Wände, statt zu Stufen verrundet zu werden ([schräge Klippen](../../ui/editor/map-format.md#cliffs-across-the-diagonal)).

- **Aus:** der Boden des Originals.
- **Niedrig:** bis zu 4 Stücke pro Feldkante.
- **Mittel** (Standard): bis zu 8.
- **Hoch:** bis zu 16.

Braucht eine Grafikkarte, die Tessellation beherrscht. **Kosten:** gering bei Mittel, mehr bei Hoch, wenn die Kamera tief steht.

## Parallax Occlusion Mapping (Gelände) <!-- #parallax-occlusion-mapping-terrain -->

Gibt den Texturen des Bodens echtes Relief: Steine, Furchen und Erdklumpen stehen hervor, verdecken, was hinter ihnen liegt, und werfen eigene kleine Schatten. Es braucht Bodentexturen mit Höhenkarten aus einer Mod oder einem Texturpaket ([Materialkarten](../../mechanics/mods.md#material-maps-for-the-ground)); die Texturen des Spiels selbst haben keine, ohne ein solches Paket ändert diese Einstellung also nichts.

- **Aus** (Standard).
- **Niedrig**, **Mittel**, **Hoch:** mehr Schritte entlang jedes Blick- und Sonnenstrahls, also ein feineres Relief mit saubereren Kanten.

Boden, der so weit weg ist, dass sein Relief weniger als ein Drittel Pixel tief wäre, wird ohne Relief gezeichnet. **Kosten:** bis zu etwa 0,5 ms bei Hoch, wenn naher Boden den Bildschirm füllt, etwa 0,2 ms bei üblichem Blick (Radeon RX 6900 XT, 1920 x 1080).

## Parallaxentiefe (Gelände) <!-- #parallax-depth-terrain -->

Mit „Parallax Occlusion Mapping (Gelände)“: wie tief das Relief des Bodens ist, das 0- bis 4-Fache seiner echten Tiefe (Standard 1, bis zu 12 cm; mit 4 werden daraus 48 cm). Beim üblichen Zoom des Spiels wirkt die echte Tiefe flach: Erhöhe den Wert, um mehr vom Relief zu sehen. **Kosten:** keine.

## Karte erweitern <!-- #extend-map -->

Das Land geht jenseits des Kartenrands weiter, mit Hügeln, Küsten und Meeren, die zur Karte passen, sodass die Welt nicht an der Grenze endet. Es wird nur gezeichnet: Einheiten können nicht dorthin, und das Spiel selbst bleibt unverändert. Eine Karte, die ihr eigenes fernes Land mitbringt (zum Beispiel die Karte eines echten Ortes), zeigt stattdessen dieses ([gespeichertes fernes Land](../../ui/editor/map-format.md#stored-far-land)); eine Karte kann auch andeuten, was jenseits jeder Seite liegt, etwa ein Meer, Berge oder wohin ihre Flüsse laufen ([Hinweise für das ferne Land](../../ui/editor/map-format.md#hints-for-the-far-land)). Das ferne Land übernimmt das Aussehen der Karte: Boden und Gras setzen sich über den Rand fort, seine Bäume sind von den Arten der Karte, das einer Wüstenkarte (mit über 30 % Sand) geht als Sand mit wenigen Bäumen weiter, seine Berge sind über der Schneegrenze der Karte weiß, und die Sonne glitzert auf seinem Meer wie auf dem Wasser der Karte.

- **Aus** (Standard).
- **Nah:** ein Streifen Land rund um die Karte, 64 Felder breit.
- **Fern:** gröberes Land weiter draußen, bis etwa 3,6 km jenseits der Karte.
- **Horizont:** bis etwa 30 km, so weit das Auge reicht.

Um Fern und Horizont zu sehen, brauchst du eine große [Sichtweite](view-fog.md#view-distance); die Qualitäten Sehr hoch und Ultra stellen eine ein.

Eine Änderung gilt, wenn du auf OK klickst (und wenn eine Karte geladen wird), denn der Aufbau des fernen Landes dauert einige Sekunden. Im Karteneditor wird es nicht gezeigt. **Kosten:** fast nichts pro Bild (0,1 bis 0,2 ms); die Zeit für den Aufbau steht unter „Details der Erweiterung“.

## Details der Erweiterung <!-- #extend-map-detail -->

Mit „Karte erweitern“ auf Fern oder Horizont: wie fein das ferne Land ist: **Niedrig**, **Mittel** (Standard), **Hoch** oder **Ultra**. Jede Stufe ist doppelt so fein wie die davor. **Kosten:** die Zeit für den Aufbau beim Laden einer Karte: einige Sekunden bei Mittel und Hoch, bis zu etwa 12 Sekunden bei Ultra. Liegt es auf der Festplatte (siehe unten), sparst du diese Zeit beim nächsten Mal.

## Texturen im fernen Land <!-- #far-land-textures -->

Mit „Karte erweitern“ auf Fern oder Horizont; an bei den Qualitäten Sehr hoch und Ultra, darunter aus. Das ferne Land zeigt über seinen Farben die Bodenbilder der Karte (Gras, Wald, Sand, Fels und Schnee): nahe der Karte im Maßstab eines Feldes, dann in die Ferne immer gröber, bis nur noch die Farben übrig sind. Aus: Es zeigt nur seine Farben. **Kosten:** einige Texturzugriffe für jeden Pixel fernen Landes.

## Bäume im fernen Land <!-- #far-land-trees -->

Mit „Karte erweitern“ auf Fern oder Horizont; an bei den Qualitäten Sehr hoch und Ultra, darunter aus. Die Wälder und Gehölze des fernen Landes bekommen Bäume, bis etwa 4 km jenseits der Karte: Bilder der Baumarten der Karte, in ihrer Mischung, von der Seite gesehen, von der du schaust, und beleuchtet wie das ferne Land ringsum (Sonne, Schatten der Hügel, Himmel, Schnee und Dunst). Jenseits von etwa 1,2 km werden sie spärlicher und die übrigen etwas größer. Sie werfen selbst keine Schatten; siehe „Baumschatten im fernen Land“. **Kosten:** etwa 0,5 ms pro Bild auf einer großen Karte mit rund 20.000 fernen Bäumen und einmalig unter einer Sekunde beim Aufbau des fernen Landes.

## Baumschatten im fernen Land <!-- #far-land-tree-shadows -->

Mit „Bäume im fernen Land“; an bei Sehr hoch und Ultra, darunter aus. Ein weicher Schatten unter jedem fernen Baum: ein dunkler Fleck am Fuß bei jedem Licht und der Schatten der Krone, von der Sonne weg, länger bei tief stehender Sonne; nachts, unter Wolken und im Dunst verblasst er. **Kosten:** zu gering, um sie zu messen.

## Schatten im fernen Land <!-- #far-land-shadows -->

Mit „Karte erweitern“ auf Fern oder Horizont; standardmäßig an. Bei tief stehender Sonne werfen die Hügel des fernen Landes Schatten aufeinander. Ihr Aufbau dauert etwas länger.

## Fernes Land auf der Festplatte behalten <!-- #keep-the-far-land-on-disk -->

Mit „Karte erweitern“ auf Fern oder Horizont; standardmäßig an. Ist das ferne Land einmal aufgebaut, bleibt es in deinem Benutzerordner und wird nur dann neu aufgebaut, wenn sich die Karte oder eine Einstellung ändert, von der es abhängt. Die nächste Partie auf derselben Karte startet schneller.

## Speicherplatz für fernes Land (MB) <!-- #far-land-cache-size-mb -->

Mit „Fernes Land auf der Festplatte behalten“: wie viel Platz es höchstens belegt, 256 bis 32.768 MB, in Schritten von 256; Standard 4.096. Ist der Platz voll, wird zuerst das ferne Land gelöscht, das am längsten nicht benutzt wurde.

## Bäume im Wind <!-- #trees-in-the-wind -->

Wie sich Bäume und Büsche im [Wind](../../ui/frontend/skirmish/wind.md) des Spiels bewegen. Der Stamm bleibt fest verwurzelt, Krone und Äste biegen sich mit dem Wind, stärker bei mehr Wind und in den Böen. Die Bäume schwanken in einigen Dutzend Gruppen, sodass sich Nachbarn nicht im Gleichtakt bewegen. Ihre Schatten biegen sich mit, auch die [Raytracing-Schatten](shadows-light.md#ray-traced-shadows).

- **Aus:** Die Bäume stehen still.
- **Schwanken:** Die Bäume biegen sich und schwanken.
- **Schwanken und Blätter** (Standard): Auch die Zweige und Blätter flattern.

Ist der Wind in der Lobby aus, bewegen sich Bäume und Gras trotzdem wie in einer gleichmäßigen schwachen Brise. **Kosten:** praktisch keine (höchstens etwa 0,04 ms mit Hunderten von Bäumen im Blick).

Große Wälder zeichnet die Grafikkarte selbst: Bäume, die still stehen, bleiben in ihrem Speicher, und sie sucht die sichtbaren heraus und zeichnet sie samt ihren Schatten. Eine Karte mit 30.000 Bäumen wird so mehrmals schneller gezeichnet als früher. Ein Baum, der gerade gefällt wird, ausgewählt ist oder unter der Maus liegt, wird so lange auf die alte Art gezeichnet. Sehen Wälder auf deiner Grafikkarte falsch aus, schaltet [`forest`](../config-file.md#forest) das ab.

## Licht durch Blätter und Haut <!-- #light-through-leaves-and-skin -->

An (Standard): Sonnenlicht scheint durch Blätter hindurch. Eine Baumkrone im Gegenlicht leuchtet deshalb gelbgrün, am hellsten, wenn du durch sie zur Sonne blickst. Auf Haut legt sich das Licht weich und warm um die Formen. **Kosten:** sehr gering.

## Gras <!-- #grass -->

An (Standard): Nahe der Kamera wachsen auf grünem Boden Grashalme. Sie übernehmen Farbe und Licht des Bodens, auf dem sie wachsen, sodass eine Wiese und der Boden zwischen und hinter ihren Halmen wie eine Fläche wirken. Dicht an der Kamera hat jeder Halm seinen eigenen Ton, etwas heller oder dunkler, gelber oder bläulicher, in Flecken von einigen Metern Breite; zwischen etwa 15 m und 70 m Entfernung geht das in die Farbe des Bodens über. Auf einem Fleck Erde, Fels oder Sand zwischen grasbewachsenen Feldern wachsen keine Halme.

## Gras im Wind <!-- #grass-in-the-wind -->

Mit Gras: wie sich die Halme im [Wind](../../ui/frontend/skirmish/wind.md) des Spiels bewegen.

- **Aus:** Die Halme stehen still.
- **Wellen:** Die Halme neigen sich mit dem Wind, und Böen laufen in Wellen über das Gras.
- **Feld** (Standard): der Wind dicht über dem Boden. Im Windschatten von Hügeln, Wäldern, Gebäuden und Mauern ist er ruhiger, auf Kämmen stärker. Böen ziehen fleckenweise darüber, die Windrichtung wirbelt ein wenig, und die Spitzen flattern.

**Kosten:** Wellen fast nichts; Feld etwa 0,14 ms mehr.

## Grasdichte <!-- #grass-density -->

Mit Gras: wie viele Halme auf jeder Quadrateinheit Boden wachsen, 0 bis 24, Standard 3. **Kosten:** gering; mehr Halme heißt mehr zu zeichnen, wenn die Kamera tief steht.

## Grashöhe <!-- #grass-height -->

Mit Gras: wie hoch die Halme sind, das 0,2- bis 3-Fache ihrer üblichen Höhe, Standard 1.

## Grasentfernung <!-- #grass-distance -->

Mit Gras: bis zu welcher Entfernung von der Kamera Gras gezeichnet wird, 10 bis 250 Einheiten, Standard 80. **Kosten:** Je weiter, desto mehr Halme sind zu zeichnen.

## Bump-Mapping (Gelände) <!-- #terrain-bump-mapping -->

An (Standard): Die Textur des Bodens zeigt im Licht kleine Unebenheiten, wie im Original.

> wkbai: Von dieser Seite hat das Original nur das Bump-Mapping. Wind gibt es im Original nicht.
