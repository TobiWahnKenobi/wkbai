---
title: Schatten und Licht
order: 30
translation-of: ae94f15125e2
---

# Schatten und Licht <!-- #shadows-and-light -->

Die Schatten der Sonne und das übrige Licht, das auf das Land fällt: von Feuern, vom Himmel und zurückgeworfen von Boden und Mauern.

![Grafik > Schatten und Licht](shot:options-lighting)

## Gebäudeschatten <!-- #building-shadows -->

An (Standard): Gebäude und Bäume werfen Schatten in der Sonne. Aus: keine, und die Schatteneinstellungen, die davon abhängen, sind ausgegraut.

wkbai gibt auch den feststehenden Dingen Sonnenschatten, die im Original keine haben: Ruinen und zerstörten Gebäuden (auch denen des Steinkreises), Felsvorkommen, Goldvorkommen, Schiffswracks, umgestürzten Bäumen, Steinen, Baumstümpfen, Portalen, dem Observatorium, dem Steinladen, der unabhängigen örtlichen Taverne, dem Statuensockel, der Übungspuppe, dem kaputten Vorratswagen und den Riesen.

## Licht in Gebäudeschatten <!-- #light-in-building-shadows -->

Mit Gebäudeschatten: wie viel Licht in den Schatten bleibt, 0 (schwarz) bis 1 (gar kein Schatten). Standard 0,71, wie im Original.

## Mauerschatten <!-- #wall-shadows -->

Mit Gebäudeschatten; standardmäßig an. Auch Mauern und Palisaden werfen Schatten. Im Original haben sie keine.

## Details der Gebäudeschatten <!-- #building-shadow-detail -->

Mit Gebäudeschatten: wie scharf die Schatten sind.

- **Original** (Standard): wie im Original.
- **Hoch:** doppelt so fein.
- **Sehr hoch:** viermal so fein.

Die feinere Schattenkarte gilt ab der nächsten Karte. **Kosten:** mehr Grafikspeicher und etwas mehr Zeit, um die Schatten zu zeichnen.

## Figurenschatten <!-- #character-shadows -->

An (Standard): Einheiten werfen Schatten. In wkbai werfen auch die Hühner, Schafe, Karren, Bauern bei der Feldarbeit und die Knappen welche; im Original haben sie keine.

## Echte Figurenschatten <!-- #real-character-shadows -->

Mit Figurenschatten und Gebäudeschatten; standardmäßig an. Einheiten werfen Schatten in ihrer echten Form, die sich mit ihnen bewegen, statt des runden dunklen Flecks, den das Original unter jede setzt.

## Raytracing-Schatten <!-- #ray-traced-shadows -->

Mit Gebäudeschatten; standardmäßig aus. Die Sonnenschatten von Gebäuden, Bäumen und Einheiten werden Strahl für Strahl verfolgt statt aus einer Schattenkarte gezeichnet; sie sind also in jeder Entfernung genau und nie klotzig. Braucht eine Grafikkarte mit Raytracing; siehe [Grafik](index.md#ray-tracing). **Kosten:** weniger Arbeit für den Prozessor als vorher, aber mehr für die Grafikkarte: im Leistungstest von wkbai etwa 5 bis 6 ms mehr Grafikkartenzeit pro Bild als die Schattenkarte, die sie ersetzen (insgesamt 10 ms statt 4,4, Radeon RX 6900 XT). Wo der Prozessor das Spiel bremst, wie auf diesem Testcomputer, läuft das Spiel trotzdem schneller; auf einer schwächeren Grafikkarte läuft es vielleicht langsamer.

## Kontaktschatten <!-- #contact-shadows -->

An (Standard): die kleinen Schatten, wo die Füße von Einheiten, Zäune und Mauern den Boden berühren; die gewöhnlichen Schatten sind zu grob, um sie zu zeigen. **Kosten:** gering.

## Baumschatten am Boden <!-- #tree-ground-shadows -->

Ab Niedrig an (bei Original aus). Die Schattenkarte der Sonne reicht nur ein Stück weit vor die Kamera, sodass weiter entfernte Bäume ohne Schatten dastanden. Damit bekommt jeder von ihnen einen weichen Schatten am Boden, am Fuß und von der Krone, von der Sonne weg, so dunkel wie die gewöhnlichen Schatten, der dort eingeblendet wird, wo diese enden. Mit [Raytracing-Schatten](#ray-traced-shadows) nicht im Einsatz, denn die geben schon jedem Baum einen Schatten. **Kosten:** gering.

## Licht von Feuern <!-- #light-from-fires -->

An (Standard): Feuer beleuchten den Boden und die Modelle ringsum: brennende Gebäude, Brandpfeile, Feuerzauber, bis zu 16 gleichzeitig. Mit [Feuer](#fire) auf Niedrig oder Hoch ist das Licht orangefarbener und flackert und schwankt mit den Flammen; auf Hoch ist es außerdem stärker und reicht weiter, je schwerer ein Gebäude beschädigt ist. Dicht beieinander liegende Feuer teilen sich ein größeres Licht, ein brennender Baum beleuchtet einen weiteren Umkreis, und erleuchtete Fenster behalten ihr Licht auch neben einem großen Feuer. Tagsüber überstrahlt die Sonne das Licht der Feuer; nachts ist es stärker. Viele Feuer dicht beieinander beleuchten den Boden nicht heller als einige wenige.

## Feuer <!-- #fire -->

Wie Feuer aussehen.

- **Original:** die Flammenbilder des Originalspiels.
- **Niedrig:** gezeichnete Flammen, die aufsteigen und flackern und in einem brennenden Gebäude stecken, statt davor zu stehen, mit Ruß, der beim Aufsteigen dünner wird und verblasst, und einer Rauchsäule über einem brennenden Gebäude.
- **Hoch** (Standard): die Flammen von Niedrig, nur feiner, mit einem Schein um jedes Feuer, einer dichteren Rauchsäule und heißer Luft, die darüber flimmert.

Bei Niedrig und Hoch neigen sich die Flammen und treiben mit dem [Wind](../../mechanics/seasons-weather.md#wind), und von einem brennenden Baum steigt eine einzige Rauchsäule auf. Das [Licht von Feuern](#light-from-fires) ist orangefarbener und flackert und schwankt mit den Flammen. Niedrig und Hoch brauchen die erweiterten Renderer; ohne sie sehen Feuer aus wie bei Original. Feuer ist reine Optik: Es ändert nichts am Spiel, und Aufzeichnungen bleiben gleich.

## Licht vom Himmel <!-- #light-from-the-sky -->

An (Standard): Das Land und die Modelle werden von den Farben des Himmels so stark beleuchtet, wie sie vom Himmel sehen können. Täler, die Räume zwischen Häusern und die Schattenseiten sind dadurch dunkler und vom Himmel gefärbt; wo der Himmel verdeckt ist, füllt das vom Boden zurückgeworfene Sonnenlicht auf. Aus: die einfache Regel des Originals, die jeden Hang immer ein wenig beleuchtet. **Kosten:** etwa 0,3 ms.

## Indirektes Licht (dynamische GI) <!-- #bounced-light-dynamic-gi -->

Mit „Licht vom Himmel“. Das Licht der Sonne, des Mondes, des Himmels und der Feuer wird vom Boden und von den Gebäuden auf die Umgebung zurückgeworfen, in der Farbe dessen, was es zurückwirft.

- **Aus** (Standard): nur das einfache zurückgeworfene Licht von „Licht vom Himmel“.
- **Niedrig:** vom Boden und von den Gebäuden, einmal.
- **Hoch:** auch von den Einheiten, zweimal, aus größerer Entfernung gesammelt.
- **Ultra:** wie Hoch, und die erleuchteten Fenster, Feuer und Lampen der Gebäude geben nachts echtes Licht von dort, wo sie sind, in ihrer Farbe.

**Kosten:** Niedrig etwa 0,1 ms, Hoch etwa 0,2 bis 0,3 ms; das Fensterlicht von Ultra kommt mit einigen Hundertsteln dazu.

## Stärke des indirekten Lichts <!-- #bounced-light-strength -->

Mit „Indirektes Licht“: wie stark das zurückgeworfene Licht ist, 0 bis 3, Standard 1.

## Stärke des Fensterlichts (Ultra) <!-- #window-light-strength-ultra -->

Mit „Indirektes Licht“ auf Ultra: wie stark das Licht von Fenstern, Feuern und Lampen ist, 0 bis 3, Standard 1, zusätzlich zum zurückgeworfenen Licht.

## Reichweite der Nachtlichter <!-- #night-light-distance -->

Wie weit das Licht von Fenstern, Lampen, Fackeln und Feuern reicht, gerechnet von dem Punkt, auf den du schaust, 100 bis 600, Standard 240. Bis 70 % davon leuchten die Lichter mit voller Stärke, danach verblassen sie bis zum Ende; so kommen und gehen sie sanft, wenn du dich bewegst. Eine größere Reichweite kostet mit „Indirektes Licht“ auf Ultra etwas mehr.

## Wetterdunst (Luftnebel) <!-- #weather-haze-air-fog -->

An (Standard): Der Dunst in der Ferne folgt dem Wetter. Trockene, klare Luft nach dem Regen lässt dich weit sehen; ein schwüler oder heißer Sommertag ist dunstiger; Regen, Schnee und Nieselregen verkürzen die Sicht, Starkregen und Schneesturm am meisten; der Staub einer Dürre macht die Luft warm und dunstig; und an einem nebligen Morgen liegt der Nebel tief in den Tälern. Die fernen Wolken und das ferne Land verschwinden im selben Dunst, der in jeder Richtung die Farbe des Himmels annimmt und zur Sonne hin heller ist. Der Himmel selbst wird in dunstiger Luft milchiger. Aus: der Nebel wie früher, bei jedem Wetter gleich weit weg. Bewirkt nichts, wenn „Ohne Nebel“ oder „Eigene Nebelentfernungen“ an ist, oder in einer Partie, in der in der Lobby [Tag und Nacht und Jahreszeiten](../../ui/frontend/skirmish/weather.md) beide aus sind.

- **Kosten:** sehr gering.

## Nebelbänke (Nebelarten) <!-- #fog-banks-kinds-of-fog -->

An (ab Hoch): In einer Partie mit [Nebelarten](../../ui/frontend/skirmish/weather.md#kinds-of-fog) aus der Lobby werden Morgennebel, Seenebel und die Wolke auf den Hügelkuppen dort gezeichnet, wo sie liegen, als Bänke mit einer Obergrenze. Aus: Ein dünner, niedriger Nebel über der ganzen Karte steht für Morgen- und Seenebel, und die Wolke auf den Hügeln wird nicht gezeichnet. Die Regeln sind in beiden Fällen gleich: Wo der Nebel liegt, ist die Sichtweite kurz, ob gezeichnet oder nicht. Braucht „Wetterdunst“; ist [Ohne Nebel](view-fog.md#fog-off) oder [Eigene Nebelentfernungen](view-fog.md#own-fog-distances) an, wird keiner dieser Nebel gezeichnet.

- **Kosten:** gering und keine, solange es keinen solchen Nebel gibt.

## Umgebungsverdeckung <!-- #ambient-occlusion -->

An (Standard): Ecken, der Boden unter Gebäuden und die Räume zwischen den Dingen sind etwas dunkler, wie in echtem Licht. **Kosten:** gering.

## Stärke der Umgebungsverdeckung <!-- #ambient-occlusion-strength -->

Mit Umgebungsverdeckung: wie viel dunkler diese Stellen werden, 0 (gar nicht) bis 1, Standard 0,7. Wie weit sie reicht, wird in der [Einstellungsdatei](../config-file.md#ssaoradius) festgelegt.

> wkbai: Das Original hat die Gebäudeschatten (mit den Details von Original, ohne Mauern), die runden Schatten der Einheiten und seine eigene einfache Beleuchtung. Alles andere auf dieser Seite gibt es nur in wkbai.
