---
title: wkbais Kartenformat
order: 95
translation-of: 86a650713c5f
---

# wkbais Kartenformat <!-- #wkbais-map-format -->

wkbai speichert die Karten, die es erstellt, in einem eigenen Format: einem **Kartenordner**, `<name>.wkbai`, der die Karte, ihr Level und ihr Wasser zusammenhält. Der [Karteneditor](index.md) speichert in einen solchen Ordner, und wkbai spielt die Karten des Originalspiels ebenso wie Kartenordner. Diese Seite ist für Kartenbauer; um eine Karte zu spielen, musst du sie nur unter [Gefecht](../frontend/skirmish/settings.md#the-map-list) finden.

## Warum ein Ordner <!-- #why-a-folder -->

- **Alles in einem zum Teilen.** Die Karte, ihr Level und ihr Wasserentwurf reisen zusammen.
- **Deine Änderungen von Hand bleiben getrennt.** Der Ordner hält in eigenen Schichten fest, was ein Kartenbauer von Hand geändert hat, über dem, woraus die Karte entstanden ist. Wird die Karte aus ihrer Quelle neu gebaut (von einem Werkzeug oder nach einem Import), bleiben deine Höhenstriche, gemalten Felder und bewegten Objekte erhalten.
- **Keine alten Grenzen.** Beliebig viele Seen, feinere Höhen, eine Geschwindigkeit für jeden Fluss und Klippen, die gerade schräg durch das Raster laufen ([unten](#cliffs-across-the-diagonal)).

Das Originalspiel kann Kartenordner nicht lesen. Um eine Karte im Original zu spielen, nimm [Für das Original exportieren](saving.md#export-for-the-original).

## Was in einem Kartenordner ist <!-- #whats-in-a-map-folder -->

| Datei | Was |
|---|---|
| `map.json` | Die Einstellungen der Karte: Größe, Rand, Höhenmaßstab, Himmel, Sonne und Nebel, ihre Texturen, das Material ihres Bodens, ihre Spieler, auf Wunsch ihr eigener Tag, ihre Jahreszeiten und ihr Wetter (unten) und auf Wunsch der Plan, aus dem ihr Land entsteht ([das Land aus einem Plan](#the-land-from-a-plan)) |
| `heights.png` | Die Höhen, als 16-Bit-Graubild mit einem Punkt für jede Ecke eines 5-m-Felds; Norden oben |
| `heights.hand.png` | Was die Pinsel des Editors zu den Höhen hinzugefügt haben |
| `layers\source.png` | Eine Höhenkarte oder echtes Land, aus dem die Höhen entstanden sind (nicht immer vorhanden, siehe [Höhenkarten und echtes Land](#heightmaps-and-real-land)) |
| `tiles.hand.json` | Die von Hand gemalten Felder |
| `water.json` | Die Seen (beliebig viele) und der [Wasserentwurf](water.md): Oberfläche, Meeresregionen, Wasserläufe und ihre Geschwindigkeiten, Wasserfälle |
| `level.txt` | Das Level: Spieler, Objekte, Zonen, Aliase, und welche Objekte aus den Regeln der Karte stammen und welche von Hand |
| `minimap.png` | Das Bild der Minikarte (nicht immer vorhanden) |
| `build\` | Von wkbai erstellt, nie bearbeitet (siehe [der Ordner „build“](#the-build-folder)) |

Die Dateien sind einfaches JSON, Text und PNG-Bilder, ein Kartenbauer kann sie also auch mit anderen Werkzeugen ändern.

## Wo wkbai sie findet <!-- #where-wkbai-finds-them -->

- `saved\Maps` in deinem [eigenen Ordner](../../files.md#your-own-folder), wohin der Editor speichert;
- der Ordner `Maps` einer eingeschalteten [Mod](../../mechanics/mods.md);
- `saved\Maps` im Spielordner.

Die Gefechtslobby und der Karteneditor führen jeden Ordner einmal auf. Ein Ordner mit dem Namen „2 Player Green Vale“ steht bei den Gefechtskarten als „Green Vale (2)“, und der Spielerfilter findet ihn; unter jedem anderen Namen steht er am Ende der Liste, mit dem Filter auf „Alle“ und mit einer Spielerposition für jeden seiner Starts. Ein Level mit demselben Namen wie ein Ordner wird nicht noch einmal aufgeführt.

## Eigener Tag und eigenes Wetter der Karte <!-- #the-maps-own-day-and-weather -->

Die Datei `map.json` einer Karte kann einen Block `environment` enthalten: ob die Karte Tag und Nacht hat und wie lang ein Tag ist, mit welcher Stunde und welchem Mond sie beginnt, ob sie Jahreszeiten hat, wie lang diese sind, welche zuerst kommt und wie streng sie sind, wie oft das Wetter wechselt und welches Wetter kommen darf; außerdem den Breitengrad der Karte, `latitude` (in Grad, -75 bis 75, negativ ist Süden; 47, wenn er fehlt), der die Bahn der Sonne und die Länge des Tages bestimmt ([Sonne und Breitengrad](latitude.md)); den Nebel, `fog` (in einem Spiel, in dem in der Lobby [Nebelarten](../frontend/skirmish/weather.md#kinds-of-fog) an ist: `strength` für das Nebelwetter, `morning`, `sea` und `hills`, jeweils das ganze Spiel über auf dieser Stärke von 0 bis 1 gehalten; ohne Angabe entscheidet das Wetter; einschalten kann die Karte die Nebelarten nicht); das Klima, `climate` (der Schlüssel eines Klimas: `oceanic`, `continental`, `mediterranean`, `steppe`, `desert`, `river oasis`, `monsoon`, `rainforest`, `subarctic`, `maritime subarctic` (auch `maritime` oder `subpolar oceanic`) oder `classic`; `auto` berechnet es aus dem Breitengrad und den Feldern, ebenso ein Kartenordner ohne `climate`; [Klima](climate.md)); `warmCurrent` (`true` für eine warme Meeresströmung vor der Küste der Karte, wie den Golfstrom: mildere Jahreszeiten, vor allem mildere Winter jenseits von 40° Nord oder Süd, und ein Seeklima weiter im Norden; [das Klima der Karte](../../mechanics/climate.md#how-the-map-sets-its-climate)); und die Gezeiten, `tides`: den Springtidenhub einer offenen Küste in Metern, die Zeit des Hochwassers und einen Tidenhub je Meeresregion ([Gezeiten](tides.md)). Ein neues Spiel auf der Karte beginnt aus der Lobby heraus mit diesen Werten anstelle der Einstellungen im [Reiter „Jahreszeiten & Wetter“](../frontend/skirmish/weather.md), die auf der Voreinstellung geblieben sind. Eine in der Lobby geänderte Einstellung bleibt so, wie sie dort gewählt wurde.

## Das Land aus einem Plan <!-- #the-land-from-a-plan -->

Statt jeden Hügel von Hand zu malen, kann ein Kartenbauer (oder ein KI-Assistent) das Land in `map.json` beschreiben und wkbai die Höhen daraus machen lassen:

- **`terrain`:** das Land im Allgemeinen: seine Grundhöhe, die Höhe des Meeres und die Breite der Strände, wie rau das Land ist (Rauschen) und wie stark Wasser und Wetter es abgetragen haben (Erosion).
- **`features`:** eine Liste von Formen, jede an einer Position in Metern, wie bei platzierten Objekten: **hill** (Hügel), **range** (ein Bergrücken entlang einer Linie, mit Pässen hindurch), **plateau** (mit Rampen hinauf), **valley** (Tal), **basin** (Becken), **coast** (Küste), **island** (Insel), **river** (Fluss, mit Furten), **pass** (Pass), **terraces** (Terrassen) und **flat** (ein ebener Platz, etwa für eine Basis). Jede kann einen Namen haben und eine Notiz, wofür sie da ist („Basis von Spieler 1“, „die Furt“).

`wkbai --author terrain "<folder>"` macht aus dem Plan `heights.png`: zuerst die Formen, dann die Rauheit und die Abtragung, zuletzt die eingeschnittenen Pässe, Rampen und Flussbetten, damit sie passierbar bleiben. Derselbe Plan mit derselben Startzahl ergibt immer dasselbe Land. Wo das Meer ist, bekommt das Wasser des Ordners einen See. Der Befehl antwortet mit Zahlen über das Land: seine Höhen, wie steil es ist, auf wie viel davon Einheiten gehen können (die meisten können auf Hängen bis 45 Grad stehen), und für jede Form, ob sie so geworden ist wie gewünscht: ein Plateau, das flach genug zum Bauen ist, ein Pass oder eine Rampe, die nicht zu steil ist, ein Fluss, der nie bergauf fließt. `wkbai --author terrain-stats "<folder>"` nennt dieselben Zahlen für das Land, wie es jetzt ist.

**Flüsse mit Wasser:** Ein Fluss im Plan mit `"water": true` (und, wenn du magst, einer `"speed"` in Metern pro Sekunde) bekommt auch sein Wasser: eine einzige schräge Oberfläche, die seinem Verlauf hinab folgt, mit Stromschnellen, Kaskaden und Fällen, wo das Land abfällt ([Wasserfälle](../../options/graphics/water.md#waterfalls)). `grade` glättet sein Bett über so viele Meter zu einem gleichmäßigen Gefälle; `"trough": false` lässt das breite Tal weg, das er sonst zuerst gräbt, für Flüsse in echtem Land, das seine eigenen Täler hat. Das Wasser steht nie über seinen Ufern, und Seen auf dem Land behalten ihren Rand. Wo das Land daneben flach ist und tiefer liegt als das Wasser, bekommt es ein niedriges, natürliches Ufer (höchstens einen halben Meter über dem Wasser), sodass das Wasser an der eigenen Kurve des Flusses endet statt in Stufen des Rasters. Wo das Ufer um mehr als 0,75 m ansteigen müsste, bleibt das Land, wie es ist; der Baubericht (`terrain.generated.riverBanks`) zählt diese Stellen und nennt jede 50. (`leftLowAt`).

**Deine Änderungen von Hand bleiben.** Der Plan schreibt immer nur `heights.png`. Was du mit den [Höhenpinseln](terrain.md) geändert hast, steht in `heights.hand.png`, wird nie angetastet und kommt wie zuvor obendrauf.

## Der Boden aus Regeln <!-- #the-ground-from-rules -->

Auch die Texturen des Bodens können aus Regeln kommen, im Eintrag `ground` von `map.json`: eine Vorlage (gemäßigt, nordisch oder trocken), das Material, wo keine Regel gilt, und eine Liste von Regeln, von denen die erste zutreffende gewinnt. Eine Regel nennt ein Material (etwa Gras, Fels, Sand oder Schnee) und wann sie gilt: nach Höhe, Höhe über dem Meer, Neigung, Wölbung des Landes, Feuchte, Nähe zu einem Fluss oder zum Meer, einer gemalten Maske und so weiter. `wkbai --author materials "<folder>"` malt daraus die Felder: Es wählt für jeden Punkt ein Material, dann für jedes Feld ein Bild, dessen Seiten nach den eigenen Randregeln der Texturdatenbank zu denen der Nachbarn passen, sodass ein Boden ohne Nähte in den nächsten übergeht. Von Hand gemalte Felder bleiben. Der Befehl antwortet, wie viel es von jedem Material gibt und wo Felder nicht gepasst haben, mit `--png` auch als Karte von oben. `wkbai --author material-presets` führt die Materialien und die Vorlagen auf.

Ein Material ist eine Mischung von Böden, wie auf den Originalkarten: große Flecken mit ausgefransten Rändern und kleinere, die darin verstreut sind. `patchScale` bestimmt die Größe der größten Flecken, und das Gewicht jedes Bodens bestimmt seinen Anteil. Gras zum Beispiel ist meist GRASS1, mit GRASS3 und etwas GRASS4. Die meisten anderen eingebauten Materialien haben einen zweiten Boden in kleinen Flecken: Strand (SAND2, SAND3), Ackerland (GRASS2, GRASS1), Wiese (GRASS3, GRASS2), trockenes und karges Gras (GRASS3), Berghang (ROCK1), felsiges Gras (GRASS1), Geröll (GRASS5) und Schlamm (GRASS1). Wo drei dieser Böden zusammentreffen, verbinden [erzeugte Übergänge](#generated-transitions) sie.

## Erzeugte Übergänge <!-- #generated-transitions -->

Die Texturen des Spiels haben für viele Paare von Böden keinen Übergang, etwa von Gras zu Fels oder von Sand zu Berghang, und keinen für drei Böden, die in einem Feld zusammentreffen. Wo die Bodenregeln einen brauchen, macht wkbai ihn:

- **Auf deinem Computer erstellt:** aus den eigenen Bildern des Spiels überblendet (denen des HD-Pakets, wenn es an ist), wenn ein Spiel zum ersten Mal seine Bodentexturen lädt; das dauert einmalig eine Weile (mehrere gleichzeitig, auf allen Prozessorkernen bis auf einen). Währenddessen zeigt der Ladebildschirm „Bodenübergänge werden erstellt (einmalig)“ mit einer Zählung und einem eigenen Balken, und das Fenster reagiert weiter; die Gefechtslobby erstellt sie beim Öffnen nicht mehr (sie wartet auf den Ladebildschirm des Spiels). Wird ein Kartenordner [gebaut](#the-build-folder), erstellt auch sein Fenster „Karte wird vorbereitet“ (in der Gefechtslobby und im Karteneditor) sie und gibt ihnen den größten Teil seines Balkens. Sie liegen in `saved\Maps\Map_Textures\Generated` in deinem Benutzerordner. Beim nächsten Laden werden sie neu erstellt, wenn sich ein Bild ändert, aus dem sie entstanden sind, zum Beispiel wenn du das HD-Paket oder die Bodenbilder einer Mod ein- oder ausschaltest. Löschst du diesen Ordner, entstehen alle neu. Sie werden nie mitgeliefert, und die eigenen Übergänge des Spiels haben immer Vorrang; ein erzeugter füllt nur ein Muster, das dem Spiel fehlt.
- **Ränder, die die Regeln auslassen:** Zwei Bilder, die die Randregeln der Texturdatenbank nicht nebeneinander erlauben, werden trotzdem genommen, wenn ihre Pixel gut genug zusammenpassen, dass keine Naht zu sehen ist.

Mit beidem sind Felder, zu denen kein Bild passt, selten: auf großen Karten mit echtem, hügeligem Land ein paar Dutzend, wo es vorher Tausende waren. Der Baubericht nennt sie weiterhin.

## Basen aus Regeln <!-- #bases-from-rules -->

`players` und `bases` in `map.json` legen die Basen der Spieler an, wenn die Karte gebaut wird:

- **Starts:** Der `start` jedes Spielers ist ein Ort in Metern oder `"auto"`, dann wählt der Bau einen (`bases.auto` für jeden Spieler ohne eigenen). Gewählte Starts liegen so weit wie möglich voneinander entfernt, weg vom Kartenrand und vom Wasser, auf ebenem Boden mit genug Platz zum Bauen.
- **Das Zentrum der Stadt** (ein Gutshof, wenn `base` kein anderes Gebäude nennt) kommt an die nächste Stelle beim Start, an der die Regeln des Spiels es einem Bauern erlauben würden, mit Blick zur Kartenmitte und mit einer eigenen Stadt, sodass der Spieler von der ersten Minute an Häuser darum bauen kann.
- **Gebäude:** `buildings` (für einen Spieler, oder `bases.buildings` für alle) führt auf, womit jede Basis sonst noch beginnt: wie viele, in welchem Abstand vom Zentrum der Stadt und auf welcher Seite (zur Mitte hin, von ihr weg oder in einer Himmelsrichtung). Jedes kommt an die nächste Stelle, die die Regeln des Spiels erlauben, und vor der Tür des Zentrums bleibt ein Weg frei.
- **Bauern** stehen in Reihen vor der Tür.

Der Baubericht (`bases`) sagt, wohin jeder Start, jedes Zentrum und jedes Gebäude kam, und nennt alle, die keinen Platz fanden.

## Wälder und Rohstoffe aus Regeln <!-- #woods-and-resources-from-rules -->

`scatter` in `map.json` setzt bei jedem Bau nach Regeln Bäume und Rohstoffe auf die Karte, die dem neutralen Spieler gehören: Wälder auf gewählten Materialien, mit Dichte, Abstand, Klumpung, Neigung und Entfernung von den Basen, bis zu einer Höchstzahl; Gold und Stein in Gruppen bei den Basen oder über die Karte verteilt.

- **Wälder nach Lebensraum:** Eine Regel mit `habitat` lässt ihren Wald dort wachsen, wo Bäume wachsen würden: in Flecken auf gutem Boden, mehr an schattigen als an sonnigen Hängen, eher in Wassernähe, aber nicht in Linien am Wasser entlang, zur Höhe hin lichter, mit Lichtungen und nie auf durchnässten Ufern. `cover` bestimmt den bewaldeten Anteil des Landes; die Regel hält sich an eine Höchstzahl von Bäumen pro Quadratkilometer (`maxPerKm2`, Voreinstellung 700, etwa so viele wie auf den Originalkarten), sodass die Wälder dort dicht bleiben, wo sie sind, statt überall dünn zu sein.
- **Gerechte Rohstoffe:** Gruppen bei den Basen (`fair`, in der Voreinstellung an) werden für jede Basis gleich angelegt: gleich viele, gleich groß, in denselben Entfernungen; nur die Seite ist verschieden.
- **Andere Regeln** können der Feuchte des Bodens folgen (`moisture`) oder einer gemalten Schicht (`densityMask`). Die Baummischung eines Waldes kann sich mit der Höhe ändern (`objectsHigh`) oder mit `"highMask"` einer gemalten Schicht folgen (zum Beispiel einem Bild davon, wo die Kiefern stehen). Nichts kommt ins Wasser, auf steilen Boden, auf ein anderes Objekt, neben ein Gebäude oder in eine Stadt. Zuerst werden die Rohstoffe bei den Basen gesetzt, dann der Rest. Der Baubericht zählt, was gesetzt wurde, für jede Regel und jede Basis.

## Gespeichertes fernes Land <!-- #stored-far-land -->

Ein Kartenordner kann das Land ringsum mitbringen: `farland.png` (16-Bit-Höhen, Norden oben) und `farland.json` (wo seine Südwestecke liegt, seine Zellengröße, seine tiefste und höchste Höhe und seine Meereshöhe). Ist [Karte erweitern](../../options/graphics/terrain-grass.md#extend-map) an, wird dieses Land statt erfundener Hügel und Küsten um die Karte gezeichnet und geht vom Kartenrand aus nahtlos über.

## Hinweise für das ferne Land <!-- #hints-for-the-far-land -->

Auch ohne gespeichertes fernes Land kann eine Karte sagen, was jenseits ihrer Ränder liegt: `farland` in `water.json` ist eine Liste von Hinweisen, denen „Karte erweitern“ folgt. Jeder hat eine Art, `kind`, eine Richtung (`toward`: eine Himmelsrichtung auf Englisch wie `"east"` oder Grad; Norden ist oben auf der Karte) und einen Winkel, den er von der Kartenmitte aus gesehen abdeckt (`spread`, Voreinstellung 90 Grad):

- **`sea`:** Meer jenseits dieser Seite, mit eigener Küste; `level` bestimmt seine Höhe, wenn die Karte kein eigenes Meer hat.
- **`land`:** trockenes Land, kein Meer.
- **`mountains`:** hohe Bergketten.
- **`lowland`:** sanftes Land ohne die wilden Hügel.
- **`river`:** Der Fluss, der die Karte am nächsten bei `at` verlässt (oder jeder auf dieser Seite), biegt in seinem weiteren Lauf in diese Richtung ab.

`from` bestimmt, wie weit jenseits des Rands (in Feldern, mindestens 8) der Hinweis seine volle Stärke hat, und `weight`, wie stark er ist. Eine Karte ohne Hinweise zeigt das ferne Land wie bisher.

## Die Wasserprüfungen <!-- #the-water-checks -->

Beim Bau eines Kartenordners wird sein Wasser geprüft. Der Baubericht (`water`) und `wkbai --author describe` führen auf, was gefunden wurde, mit Orten in Metern:

- **Seen:** wie groß und tief jeder ist und ob es das Meer oder ein See ist. Ein See, der über den Kartenrand ausläuft, weit außerhalb seiner gemalten Fläche ins nächste Tal läuft, mehr als die halbe Karte überflutet oder einen tieferen See ertränkt, ist eine Warnung, ebenso eine Pfütze: ein großer See, der überall weniger als einen Meter tief ist.
- **Flüsse:** wie viel vom Lauf jedes Flusses Wasser hat, seine längste trockene Strecke, jede Stelle, an der sein Wasser flussabwärts ansteigt (ein Damm quert ihn), und seine Geschwindigkeit. Gemalte Flussfelder, die trocken bleiben, werden genannt.
- **Wasserfälle und Stromschnellen:** jeder Wasserfall, der gezeichnet wird, mit Breite und Fallhöhe, jeder gesetzte, der nichts zeichnet, und die steilen Strecken, die als Wildwasser erscheinen.
- **Flüsse, die die Karte verlassen,** und jeder Hinweis für das ferne Land; ein Flusshinweis, bei dem dort kein Fluss die Karte verlässt, ist eine Warnung.

## Prüfung von Platzierung und Ausgewogenheit <!-- #placement-and-fairness-checks -->

Der Baubericht (`placement`, `fairness`) und `wkbai --author describe`, auch für Originalkarten, prüfen die Objekte:

- **Platzierung:** jedes Gebäude nach den Bauregeln des Spiels, als würde ein Bauer es dort errichten: Boden, Neigung, Platz und seine Stadt. Jedes, das durchfällt, wird mit seinem Ort genannt. Auch Einheiten, die in einem Gebäude oder in tiefem Wasser stehen, und Rohstoffe auf der Fläche eines Gebäudes werden genannt.
- **Ausgewogenheit:** für jede Basis Holz, Gold, Stein und Nahrung im Umkreis von 200 m (`bases.fairnessRadiusM`), der Boden, den sie bewirtschaften könnte, und ihr nächster Gegner. Hat die ärmste Basis weniger als drei Viertel von Holz, Gold oder Stein der reichsten, ist das eine Warnung.

Die Materialien sind Daten: `Maps\Materials\All_Textures.json` für die Texturen des Spiels; eine Mod oder ein Texturpaket bringt für seine Texturdatenbank eine eigene Datei derselben Art mit.

## Höhenkarten und echtes Land <!-- #heightmaps-and-real-land -->

- **Ein Höhenkartenbild** (`wkbai --author heightmap`): Ein Graubild (PNG mit 8 oder 16 Bit, eine Rohdatei, eine SRTM-Datei `.hgt` oder ein GeoTIFF), zugeschnitten und an einen Höhenbereich angepasst, wird zur Grundlage des Plans (`layers\source.png`). Die Formen des Plans werden damit verschmolzen, sodass sich Flüsse und Pässe hineinschneiden lassen.
- **Echtes Land** (`wkbai --author elevation`): Höhendaten eines echten Ortes, aus GeoTIFF-Dateien von Copernicus GLO-30 oder SRTM-Dateien `.hgt`, für Großbritannien auch OS Terrain 50 des Ordnance Survey (`.asc`-Kacheln im britischen Gitternetz British National Grid, `"source": "os-terrain-50"`), an die Karte angepasst: auf die Kartengröße gestaucht, die Hänge beibehalten oder steiler gemacht, abgeflacht, wo es zum Spielen zu steil ist, und das Meer erkannt. wkbai lädt nie etwas herunter: Fehlen die Dateien, nennt `wkbai --author elevation-tiles` die Kacheln, die der Ort braucht, und wo es sie gibt, wie groß sie sind und welche Lizenz sie haben. Die Lizenz der Daten und die Quellenangabe, die sie verlangt, kommen in die Quellenliste von `map.json`; lass sie stehen, wenn du die Karte teilst. Karten echter Orte können weitere Quellenangaben enthalten, etwa für ihre Wälder und Flüsse, unter `region.data`.

## Der Ordner „build“ <!-- #the-build-folder -->

Bevor ein Kartenordner spielbar ist, baut wkbai ihn nach `build\` im selben Ordner: eine Karte, ein Level und das Wasser in der Form, die das Spiel lädt, mit einem Bericht darüber, was es gefunden hat. Das geschieht von selbst, wenn der Ordner neu ist, wenn sich etwas darin geändert hat oder wenn eine neue Version von wkbai Karten anders baut (so wie die, die [den Boden aus Regeln](#the-ground-from-rules) gebracht hat); das erste Laden nach einer Änderung dauert deshalb etwas länger. In der Gefechtslobby geschieht es im Hintergrund, unter einem Fenster „Karte wird vorbereitet“ mit einem Fortschrittsbalken ([die Kartenliste](../frontend/skirmish/settings.md#the-map-list)). Du kannst `build\` jederzeit löschen oder beim Teilen der Karte weglassen; teilst du ihn mit, lädt die Karte auf dem anderen Computer ohne neuen Bau, wenn sie ihren Namen und ihren Platz unter den Karten behält, sich nichts darin geändert hat und beide Computer dieselbe Version von wkbai haben.

Der Bau nummeriert die Spieler wie die Originalkarten (der neutrale Spieler 1026, die Spieler ab 1027), sodass die Regeln des Spiels, die einen Spieler nennen, auch auf Karten aus wkbai gelten: zum Beispiel für einen Karren, der seinen Fahrer verloren hat, die Diplomatie der KI und die Gebäude an Wegen. Kartenordner, die ein älteres wkbai gebaut hat, werden beim ersten Laden einmal neu gebaut.

## Klippen quer zur Diagonale <!-- #cliffs-across-the-diagonal -->

Das Spiel zeichnet jedes 5-m-Feld als zwei Dreiecke. Das Originalspiel teilt jedes Feld entlang derselben Diagonale, deshalb wird eine Klippe oder steile Küste, die andersherum durch das Raster läuft, gezackt, eine Stufe je Feld. Auf wkbais eigenen Karten wird jedes Feld entlang der Diagonale geteilt, deren Ecken sich in der Höhe am nächsten sind, sodass eine solche Klippe eine gerade Wand ist; ist [Gelände-Tessellation](../../options/graphics/terrain-grass.md#terrain-tessellation) an, hält sich der geglättete Boden an diese Wände. Eine Klippe in einem anderen Winkel (nicht entlang einer Reihe, einer Spalte oder einer Diagonale) hat weiterhin kleine Stufen; lässt du ihre Höhen über ein paar Meter ansteigen, gleicht sich das aus.

`heights.split` in `map.json` bestimmt die Teilung: `"auto"` die neue, `"fixed"` die des Originals. Ohne Angabe gilt für Karten aus wkbai (und Originalkarten, die im Editor gespeichert wurden) `"auto"`; importierte Karten (unten) behalten `"fixed"`, und die Originalkarten selbst werden gezeichnet wie immer. Die Höhenpinsel des Editors passen die Teilung beim Malen an.

Auch das Spiel folgt der Teilung:

- **Einheiten stehen auf dem Boden, wie er gezeichnet ist**, sodass nichts über der abgeschnittenen Ecke einer Klippe schwebt oder darin versinkt.
- **Die abgeschnittenen Ecken oben auf einer Klippe sind begehbar:** Ein Feld oben, dessen flache Hälfte eben liegt, zählt nach dieser Hälfte. Die Klippe selbst versperrt weiterhin den Weg, ebenso die flache Hälfte an ihrem Fuß.
- **Raytracing-Schatten** fallen von den Klippen, wie sie gezeichnet sind.
- **Die flache Hälfte eines Klippenfelds** zeigt den Boden des Plateaus oder des Talgrunds daneben statt des Klippenbilds, sodass auch der Rand der Klippe entlang der Diagonale läuft.

## Eine Originalkarte importieren <!-- #importing-an-original-map -->

`wkbai --author import "<level>"` macht aus einer Originalkarte (zum Beispiel `2 Player 4 Peaks.lvl`) einen Kartenordner in `saved\Maps`, in dem jedes Feld bleibt, wie es war. Eine importierte Karte spielt sich genau wie das Original. Auch wenn du eine Originalkarte im Editor speicherst, entsteht ein Kartenordner daraus, mit deinen Änderungen darin.

## Katalog und Beschreibung <!-- #the-catalog-and-describe -->

Zwei Befehle helfen einem Kartenbauer zu sehen, was auf eine Karte kann und was auf einer ist. Sie laufen, ohne das Fenster des Spiels zu öffnen, und schreiben ihre Antwort als JSON:

- `wkbai --author catalog`: alles, was auf eine Karte kann, gelesen aus den geladenen Spieldaten und Texturdatenbanken (auch die Einheiten und Texturen einer Mod sind also dabei): jede Einheit, jedes Gebäude und Objekt nach Art, mit Grundfläche und Inhalt; jede Gruppe von Bodentexturen mit ihrer Geländeart, wie Einheiten darüber kommen und welche Texturen daran grenzen dürfen; die Himmel, die Bäume und die Grenzen der Kartengröße. Die [erzeugten Übergänge](#generated-transitions) werden gezählt (`generatedGroups`), aber nicht bei den Gruppen des Spiels aufgeführt. `--mod <name>` liest eine einzelne Mod, `--mod none` nur das Spiel.
- `wkbai --author describe "<map>"`: eine Karte, ein Ordner oder ein Originallevel, in Zahlen: ihre Größe, ihre Höhen und Hänge, ihr Wasser, wie viel sie von jedem Boden hat und ihre Objekte nach Art und Spieler. `--png <file>` zeichnet sie außerdem von oben.
- `wkbai --author <folder>` baut einen Kartenordner; sein Bericht mit allen Warnungen und den betroffenen Feldern ist `report.json` in seinem Ordner `build`.

## Kartenprüfung und Vorschauen <!-- #the-map-check-and-previews -->

`wkbai --author check "<map>"` prüft eine Karte, einen Ordner oder ein Originallevel, in einem Durchgang und nennt jedes Problem mit seinem Ort in Metern, wie schwer es wiegt (ein Fehler: Die Karte ist nicht wie gedacht spielbar; eine Warnung: Es sollte behoben werden; oder nur gut zu wissen) und einen Vorschlag zur Lösung:

- **Spieler:** ein Spieler ohne Einheiten oder Gebäude oder ohne Startkamera.
- **Das Land:** auf wie viel davon ein Bauer gehen kann, was den Rest versperrt (Hänge, Geländeart, Wasser) und Land, das vom Hauptland abgeschnitten ist. Abgeschnittenes Land mit Gebäuden, Einheiten, Gold oder Stein darauf ist eine Warnung, mit einer Rampe dorthin als Lösung.
- **Wege zwischen den Starts:** für je zwei Starts ihre Entfernung, der Landweg und wie viel länger er ist, und seine engste Stelle. Starts ohne Landweg zueinander sind ein Fehler.
- **Platzierung, Wasser und Ausgewogenheit:** wie bei den [Wasserprüfungen](#the-water-checks) und der [Prüfung von Platzierung und Ausgewogenheit](#placement-and-fairness-checks), dazu für jeden Start der nächste Gegner auf dem Landweg, die Anhöhen in seiner Nähe, enge Pässe und wie symmetrisch die Karte ist.
- **Nähte:** Felder, deren Bodenbilder nicht zusammenpassen, mit dem Boden, der sie verbinden würde.

`--out <file>` schreibt den Bericht als JSON; `--png <file>` zeichnet die Probleme auf die Karte.

`wkbai --author preview "<map>" --dir <folder>` zeichnet die Karte in etwa einer Sekunde von oben: ihr Relief, wo Einheiten gehen können (mit den Wegen zwischen den Starts und deren engsten Stellen), ihr Wasser, die Kreise der Ausgewogenheit um die Basen, die Probleme und die Minikarte. Der Befehl schreibt auch Kameras über dem Boden für jeden Start, die ersten Probleme, jede Seite und das Wasser (Wasserfälle, Seen und den Fluss nahe der Mitte), für Bilder aus dem Spiel. Diese Bilder nimmt das Spiel ohne seine Oberfläche auf, bei klarem Wetter, mit den Einstellungen von „Ultra“, mit fernem Land und der ganzen Karte im Blick. Mit [`hiddenWindow`](../../options/config-file.md#hiddenwindow) nimmt das Spiel solche Bilder auf, ohne sein Fenster zu zeigen.

## Karten mit einem KI-Assistenten entwerfen <!-- #designing-maps-with-an-ai-assistant -->

Der Ordner `tools\agent` im Quellcode enthält neben dem Server für die [Agentensteuerung](../../options/agent-control.md) einen zweiten für KI-Assistenten wie Claude Code, `wkbai_author_mcp.py`. Mit ihm kann ein Assistent Karten entwerfen: im Katalog nachschlagen, vorhandene Karten beschreiben, einen neuen Kartenordner anlegen, eine Originalkarte importieren, `map.json` eines Ordners lesen und ändern, das Land planen und machen ([das Land aus einem Plan](#the-land-from-a-plan)), das Wasser festlegen (Seen, Wasserläufe und ihre Geschwindigkeiten, Meere, Wasserfälle und [Hinweise für das ferne Land](#hints-for-the-far-land)) und [die Wasserprüfungen](#the-water-checks) lesen, die [Gezeiten](tides.md) einstellen und lesen, was das Springniedrigwasser bewirkt, das [Klima](climate.md) einstellen und lesen, was Breitengrad und Felder der Karte ergeben, die [Basen](#bases-from-rules) und die [Wälder und Rohstoffe](#woods-and-resources-from-rules) anlegen und die [Prüfung von Platzierung und Ausgewogenheit](#placement-and-fairness-checks) lesen, den Boden nach Regeln malen ([der Boden aus Regeln](#the-ground-from-rules)), eine Höhenkarte oder echtes Land einbringen ([Höhenkarten und echtes Land](#heightmaps-and-real-land)), die Karte bauen und [sie prüfen und Vorschauen zeichnen](#the-map-check-and-previews), mit Bildern aus dem Spiel selbst. Er kann eine Karte auch im Spiel öffnen und dort ändern: Höhen (mit Rampen auf Klippen), Boden, Seen und Objekte, sie prüfen, Bilder aufnehmen, Schritte zurücknehmen und speichern. Jede Änderung ist ein Schritt beim Rückgängigmachen im Karteneditor. Das läuft über die [Agentensteuerung](../../options/agent-control.md#changing-a-map). Bevor er echte Höhendaten verwendet, sagt er dir, welche Dateien er braucht und woher sie kommen, damit du entscheidest, ob sie geholt werden. Das Spiel, das er öffnet, läuft mit verborgenem Fenster, außer du möchtest es sehen. Seine Karten kommen in einen eigenen Arbeitsordner oder nach `saved\Maps` in deinem eigenen Ordner, sodass sie unter „Gefecht“ stehen. Wie du ihn einrichtest, steht in den Notizen der Datei selbst.

`tools\agent\MAP_AUTHORING.md` ist die Anleitung für den Assistenten: was er zu Klima und Wasser fragen soll, die Reihenfolge der Schritte und die Regel, dass jeder Wasserlauf an einer Quelle beginnt und zu einem See oder zum Meer fließt. Die eine Ausnahme ist ein großer Fluss, der von jenseits der Karte kommt und jedes Jahr über die Ufer tritt, wie der Nil, wo Klima und Breitengrad zu einer Flussoase passen. `tools\agent\examples` enthält zwei ausgearbeitete Karten, 3 Player Fallen City und ein Niltal, als Rezepte: die Schritte des Assistenten der Reihe nach, mit Notizen zu jeder Entscheidung. `run_recipe.py` spielt ein solches Rezept von Anfang bis Ende ab.

## Im Mehrspieler <!-- #in-multiplayer -->

Ein Kartenordner zählt wie ein Level zur Spiellogik: Jeder Spieler braucht dieselbe Kopie, sonst meldet die Lobby, dass die Logik nicht übereinstimmt ([Mods im Mehrspieler](../../mechanics/mods.md#mods-in-multiplayer)).

> wkbai: Das Originalspiel kennt keine Kartenordner; seine Karten bestehen aus einer Karte `.bcm` und einem Level `.lvl` in seinen Archiven. wkbai liest diese weiterhin, und der Editor kann sie weiterhin speichern ([im Originalformat speichern](saving.md#saving-in-the-original-format)).
