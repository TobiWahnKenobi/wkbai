---
title: Himmel und Wetter
order: 20
translation-of: 033994b517e1
---

# Himmel und Wetter <!-- #sky-and-weather -->

Der Himmel und seine Wolken und wie viel vom Wetter gezeichnet wird. Welches Wetter eine Partie hat und ob ihre Wolken freundlich oder stürmisch sind, wählst du in der Lobby auf dem [Reiter „Jahreszeiten & Wetter“](../../ui/frontend/skirmish/weather.md); diese Seite bestimmt nur, wie es aussieht.

![Grafik > Himmel und Wetter](shot:options-sky)

## Himmel <!-- #sky -->

An (Standard): Der Himmel wird gezeichnet. Aus: Hinter der Landschaft wird kein Himmel gezeichnet, und „Himmelsmodell“ ist ausgegraut.

## Himmelsmodell <!-- #sky-model -->

Wie der Himmel hinter den volumetrischen Wolken gezeichnet wird:

- **Normal:** der gemalte Himmel des Originals.
- **Physikalisch** (Standard): ein Himmel, der aus dem Stand der Sonne berechnet wird: das Blau über dir (mittags ein helles Blau), der Dunst am Horizont in den Farben des Himmels, wärmer zu einer tief stehenden Sonne hin, und der Erdschatten, der nach Sonnenuntergang aufsteigt. In der Morgen- und Abenddämmerung geht der Himmel vom Gelb der Sonne über Türkis in Blau über, und der Sonne gegenüber steigt das dunkle Band des Erdschattens auf, mit einem rosa Band darüber. Nahe am Horizont wirken Sonne und Mond bis zur Hälfte breiter.

Braucht „Himmel“ und „Wolken“ auf Volumetrisch. **Kosten:** praktisch keine.

## Wolkenschatten <!-- #cloud-shadows -->

An (Standard): Die Schatten der Wolken ziehen über das Land. Aus: keine Wolkenschatten, und die Wolkeneinstellungen darunter sind ausgegraut.

## Wolken <!-- #clouds -->

Wie die Wolken gemacht sind. Braucht „Wolkenschatten“.

- **Original:** die Wolkenschatten des Originals, ein Muster, das über den Boden zieht.
- **Ziehende Schatten:** ein Wolkenfeld, das mit dem Wind treibt; seine Schatten fallen dorthin, wo die Sonne sie hinwirft.
- **Lichtstrahlen:** dasselbe, dazu Sonnenstrahlen in der Luft zwischen den Schatten.
- **Volumetrisch** (Standard): dazu echte Wolken am Himmel, bis in die Tiefe beleuchtet, mit hellen Rändern zur Sonne hin. Aus der Nähe wirken ihre Ränder weich, in der Ferne fester. Der Himmel zeigt je nach Gegend mehrere Arten von Wolken: lange Wolkenstraßen entlang des Windes (wie er zu Beginn der Partie wehte), Schwärme kleiner Bäusche, runde Haufenwolken und riesige Türme von über einem Kilometer Breite. Sie entstehen, treiben und verändern sich mit dem Wetter. Ihre Unterseiten sind umso grauer, je mehr Wolke darüber steht: Eine dünne Schicht bleibt bis unten weiß, eine hohe Haufenwolke wird unten grau und eine mächtige Regenwolke dunkel. In feuchter Luft wachsen die Wolken höher, in trockener bleiben sie flacher.

**Bänke und Lücken:** Die letzten drei Arten verteilen die Wolken nicht gleichmäßig bis zum Horizont. Vollere Bänke und offenere Lücken, ein paar Kilometer breit, treiben mit den Wolken, und die Schatten auf dem Land folgen ihnen. Wie stark das ist, wechselt von einer Wetterphase zur nächsten: Ein wolkiger Tag ist fast gleichmäßig, der nächste in Bänke zerrissen. Schauer und Stürme sind immer zerrissen. Regen, Schnee und Schneeregen behalten einen geschlossenen Himmel mit höchstens schwachen Lücken, wenn die Bewölkung am dünnsten ist, Nebel behält seine gleichmäßige Decke und ein Gewitter seine eigenen Türme. Das betrifft nur das Aussehen: Am Wetter selbst ändert es nichts.

**Nach Wetter, Tageszeit und Wind:** Sind Jahreszeiten und Wetter der Partie eingeschaltet, hängen Haufenwolken an einem feuchten Morgen tief und steigen, wenn der Tag wärmer wird. Am flachsten sind sie vor der Morgendämmerung, am höchsten mitten am Nachmittag, vor allem im Sommer. Die geschlossenen Decken von Regen und Schnee machen das kaum mit, die Wolken eines Gewitters gar nicht. Schauer bringen hohe Haufenwolken mit dunkler Unterseite und blauem Himmel dazwischen, Schneeregen eine tiefe, nasse Decke, dunkler als die bei Schnee, und ein Sturm tiefe, zerrissene Wolken unter hohen Streifen. Die tiefen Wolken neigen sich mit dem Wind, umso mehr, je stärker er weht; die hohen Schleier treiben schneller und etwas nach rechts gegenüber dem Wind darunter. Auch das betrifft nur das Aussehen.

**Vor dem Regen und danach:** In einer Partie mit einem [Klima](../../mechanics/climate.md) zeigt der Himmel, was kommt. In den letzten zweieinhalb Minuten vor Regen, Schneeregen oder Schnee verdichten sich hohe Schleier am Himmel; dann schließt sich darunter eine graue Decke und sinkt tiefer, und die Sonne ist nur noch als blasse Scheibe zu sehen. Vor einem Sturm oder einem Gewitter kommen nur die Schleier. Dieses Zeichen fehlt, solange es schon regnet, schneit, gewittert oder neblig ist, und auch beim klassischen Wetter. Etwa drei Minuten lang, nachdem Regen, Schnee oder ein Gewitter trockenerem Wetter gewichen ist, stehen die Haufenwolken höher. Auch das betrifft nur das Aussehen.

**Sonnenuntergang und Morgendämmerung:** Mit dem [Himmelsmodell „Physikalisch“](#sky-model) glühen die Kämme der Wolken und ihre der Sonne zugewandten Flanken, solange die Sonne ein paar Grad über oder knapp unter dem Horizont steht: golden, orange und dann rot, je tiefer sie sinkt, vor violettgrauen Wolkenkörpern. Die Wolken abseits der Sonne bekommen einen rosa Hauch, die hohen Schleier glühen als letzte, und der tiefe Himmel wird ringsum orange. Bei Gewitter, Regen oder Schnee oder unter geschlossener Wolkendecke gibt es davon wenig oder nichts: Die Dämmerung bleibt schiefrig blaugrau.

**Kosten:** Die ersten drei kosten fast nichts (etwa 0,1 ms). Was Volumetrisch kostet, hängt von der [Wolkenqualität](#cloud-quality) ab.

## Wolkenqualität <!-- #cloud-quality -->

Mit volumetrischen Wolken: wie fein die Wolken berechnet werden.

- **Niedrig:** in einem Viertel der Bildschirmgröße, mit den wenigsten Schritten.
- **Mittel** (Standard): in halber Größe.
- **Hoch:** in voller Größe, mehr Schritte.
- **Ultra:** in voller Größe, die meisten Schritte und feineres Licht.

Niedrig und Mittel werden weich auf Bildschirmgröße vergrößert, ohne klotzige Ränder.

Auf Hoch und Ultra hat der Schatten einer Wolke auf dem Land die Form der Wolke selbst. Auf Niedrig und Mittel richtet er sich nur danach, wie viel Bewölkung darüber steht.

Mit [Wolken schneller zeichnen](#faster-cloud-drawing) berechnen Hoch und Ultra in jedem Bild ein Viertel der Wolkenpixel neu und übernehmen die übrigen aus den Bildern davor, mit der Kamera und dem Wind verschoben. Das braucht etwa ein Drittel der Zeit, die alle Pixel zusammen kosten würden. Bei einer sehr schnellen Drehung kann an den weichen Rändern kleiner Wolken kurz ein schwaches Muster zu sehen sein.

**Kosten:** eine der aufwendigsten Grafikeinstellungen. Mit vielen Wolken im Blick brauchen der Himmel und seine Wolken etwa 1 ms pro Bild auf Niedrig, 3 ms auf Hoch und 4 ms auf Ultra (bis zu 6,5 ms, wenn der Himmel das Bild füllt), gemessen bei 1280 x 720 auf einer Radeon RX 6900 XT; Mittel liegt zwischen Niedrig und Hoch. Ein größeres Bild kostet mehr. Himmel hinter dem Land oder unter dem Horizont kostet keine Zeit.

## Wolkendetails <!-- #cloud-detail -->

Mit volumetrischen Wolken: wie detailliert die Formen der Wolken sind.

Auf jeder Stufe wölben Ballen die Oberfläche der Wolken nach außen und innen, mit dunkleren Falten dazwischen.

- **Niedrig:** eine gleichmäßige Dichte in der ganzen Wolkenschicht.
- **Mittel** (Standard): dicke und dünne Wolken; eine Wolkendecke mit dichteren und dünneren Stellen.
- **Hoch:** auch Gewitterwolken als Türme unter breiten Ambossen.
- **Sehr hoch:** auch Ballen, die einander beschatten, mehr Schritte durch die Wolke und Licht, das der Boden von unten zurückwirft.
- **Ultra:** auch das Licht, das in der Wolke vielfach gestreut wird, je nachdem, wie dicht sie dort ist: Die dicken Mitten der Wolken sind etwas heller und weicher.

**Kosten:** Die höheren Stufen brauchen mehr Texturzugriffe für jedes Pixel Himmel, und Sehr hoch und Ultra gehen in einem Viertel mehr Schritten durch die Wolken. Ultra kostet kaum mehr als Sehr hoch.

Ab Hoch besteht eine Gewitterwolke aus einer hohen Mitte, die zu niedrigeren Schultern abfällt, mit Kuppen und Überhängen an den Seiten und einem Amboss aus Fasern, die der Wind auskämmt, mit Beuteln an der Unterseite. Ihre Wolkentürme haben ein eigenes Leben: Kommt das Gewitter, schießt eine niedrige Haufenwolke in etwa 12 Sekunden empor, ihr Kopf schwillt breiter an als ihr Stamm, und oben breitet sich ein Amboss aus. Ist es vorüber, lösen sich die Türme in etwa 15 Sekunden auf: Der Amboss wird dünner, der Turm sinkt ein und geht in die Breite, Löcher tun sich auf, und seine Ränder fransen zu Schleiern aus. Ihre Schatten am Boden machen das mit. All das läuft nach der Zeit im Spiel und steht deshalb still, solange das Spiel pausiert.

> wkbai: Vor dieser Version war Ultra das, was jetzt Sehr hoch ist.

## Wolken in zwei Höhen <!-- #two-levels-of-cloud -->

Mit volumetrischen Wolken. Ein: Scharen kleiner Wolken schweben höher als die flachen Unterseiten der großen Haufenwolken, sodass die tiefen Wolken in zwei Höhen stehen. Eine geschlossene Wolkendecke und ein Gewitter bleiben aus einem Stück. Aus: Alle tiefen Wolken haben ihre Unterseite auf einer Höhe. Die [Qualitätsstufen](quality.md) schalten es ab Sehr hoch ein; du kannst es ändern, ohne deine Stufe zu verlieren. **Kosten:** etwa 0,1 bis 0,3 ms.

## Wolken schneller zeichnen <!-- #faster-cloud-drawing -->

Mit volumetrischen Wolken, der [Wolkenqualität](#cloud-quality) Hoch oder Ultra und eingeschalteten [Wolkenschatten](#cloud-shadows); sonst ausgegraut. Ein (Standard): Jedes Bild zeichnet ein Viertel der Wolkenpixel neu und übernimmt die übrigen aus den Bildern davor. Aus: Jedes Bild zeichnet alle neu. Schalte es aus, wenn Wolken verwischen oder flimmern, etwa bei sehr schnellen Drehungen. Keine Qualitätsstufe ändert es, und du kannst es ändern, ohne deine Stufe zu verlieren. **Kosten:** Mit vielen Wolken im Blick brauchen der Himmel und seine Wolken eingeschaltet etwa 3 ms pro Bild auf Hoch und 4 ms auf Ultra, ausgeschaltet etwa 7,6 und 11,2 ms (1280 x 720, Radeon RX 6900 XT).

## Wolken von oben <!-- #clouds-from-above -->

Mit volumetrischen Wolken; standardmäßig aus, und keine Qualitätsstufe ändert es. Aus: Die Wolken verblassen, wenn die Kamera durch sie aufsteigt, und das Land darunter bleibt zum Spielen frei. Ein: Steht die Kamera über den Wolken, siehst du sie von oben über dem Land liegen, und Hügel stehen vor ihnen. Das ist für Screenshots und Filme gedacht, denn die Wolken verdecken das Land und alles darauf. **Kosten:** etwa 5 bis 8,5 ms pro Bild, solange die Kamera über den Wolken ist, nichts, solange sie darunter ist.

## Wetter- und Jahreszeiteneffekte <!-- #weather-and-season-effects -->

Wie viel vom Wetter gezeichnet wird, wenn die Partie [Jahreszeiten und Wetter](../../ui/frontend/skirmish/weather.md#seasons-and-weather) hat:

- **Niedrig:** ein Drittel des Regens und Schnees.
- **Mittel:** zwei Drittel; Schnee auf Dächern und Modellen, nasse Modelle dunkler.
- **Hoch** (Standard): alles; Fußspuren in Schnee und Schlamm.
- **Ultra:** noch einmal halb so viel Regen und Schnee dazu und mehr Fußspuren, die länger bleiben.

Überschwemmungen, der Schnee und das Eis am Boden und das Licht von Tag und Nacht werden auf jeder Stufe gezeichnet: Sie gehören zum Spiel und sind keine Zierde. **Kosten:** vor allem für den Prozessor, bei starkem Regen oder Schnee.

## Schneequalität <!-- #snow-quality -->

Wie liegender Schnee aussieht:

- **Niedrig:** einfache weiße Flecken.
- **Mittel** (Standard): weichere Flecken, die bis weit in die Ferne geschlossen bleiben, bläulicher, wo der Schnee dünn ist.
- **Hoch:** auch das Glitzern der Sonne im Schnee.
- **Ultra:** Auf Gebäuden, Bäumen und Einheiten folgt der Schnee außerdem dem Relief ihrer Oberflächen: Er liegt oben auf den Ziegeln und Steinen, auf den Graten der Rinde und auf den nach oben gedrehten Blättern, und wird er tiefer, füllt er die Vertiefungen aller nach oben gerichteten Flächen.

**Kosten:** bis Hoch sehr gering; Ultra kostet etwas mehr auf den Modellen im Schnee (einige Texturzugriffe mehr pro Pixel).

## Eisqualität <!-- #ice-quality -->

Wie gefrorenes Wasser aussieht:

- **Niedrig:** ein einfaches Graublau.
- **Mittel** (Standard): beleuchtet, spiegelt den Himmel, mit Rissen.
- **Hoch:** auch ein glänzendes Licht, glitzernder Reif und eingefrorene Blasen.

Bei Mittel und Hoch ist das Eis blass grauweiß und beleuchtet wie das offene Land ringsum. Liegt Schnee, bedeckt ein Hauch davon das Eis, mit breiteren Verwehungen, und das flache Eis an den Ufern liegt unter dem Schnee.

Löcher, die Artillerie ins Eis schlägt ([das Eis brechen](../../mechanics/seasons-weather.md#breaking-the-ice)), sind auf jeder Stufe als zerbrochene Platten und Schollen zu sehen, bei Niedrig flach beleuchtet.

**Kosten:** sehr gering.

## Nasse Flächen bei Regen <!-- #wet-surfaces-in-rain -->

Wie nass das Land und alles darauf aussieht, bei Regen und bis es wieder getrocknet ist:

- **Aus:** Nasser Boden und nasse Modelle sind nur dunkler.
- **Niedrig:** Sie glänzen auch: Im Boden, in Gebäuden und Einheiten und in den Grashalmen spiegeln sich Himmel und Sonne.
- **Hoch** (Standard): auch Pfützen auf flacherem Boden, in denen die Regentropfen Ringe ziehen.

## Regenbögen <!-- #rainbows -->

An (Standard): Gegenüber der Sonne kann ein Regenbogen erscheinen, wenn sie tief steht und scheint, während es regnet oder gerade geregnet hat.

## Flimmern bei Hitzewellen <!-- #heat-shimmer-in-a-heatwave -->

An (Standard): Bei einer Hitzewelle flimmert tagsüber die Luft in der Ferne ganz leicht.

> wkbai: Das Original hat einen gemalten Himmel und einen ziehenden Wolkenschatten; beides bleibt mit Original erhalten. Alles andere auf dieser Seite gibt es nur in wkbai.
