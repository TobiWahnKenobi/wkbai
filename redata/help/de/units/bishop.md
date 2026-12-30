---
title: Bischof
order: 10
translation-of: 6d7cf7e31c67
---

# Bischof

<!-- gen:icon -->
![Bischof](game:interface/icons/characters/celestial_bishop.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bishop
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 200 Nahrung, 50 Gold |
| Nahrungsverbrauch | 5 |
| Trefferpunkte | 100 |
| Rüstung | 5 (vorn 5, Seiten 3,75, hinten 0,5) |
| Nahkampfangriff | 20 alle 2 s |
| Tempo | 4 |
| Sichtweite | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Der Bischof ist der ranghöchste imperiale Geistliche aus der [Kathedrale](../buildings/cathedral-stone.md). Er ruft Taten Gottes herab: Visionen, Blindheit, Pest, Winter, Blitze, den Zorn des Himmels, Erdbeben und den fallenden Stern Wermut. Er hat 100 Trefferpunkte, Rüstung 5 vorn, einen Schlag mit 20 Schaden und Pfeilschutz.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Kathedrale](../buildings/cathedral-stone.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Bau: [Kathedrale](../buildings/cathedral-stone.md)
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts: schaltet kein Gebäude, keine Einheit und keine Forschung frei.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [Visionen](../commands/inflict-vision.md)
- [Mit Blindheit schlagen](../commands/inflict-blindness.md)
- [Pest verbreiten](../commands/inflict-plague.md)
- [Fimbulwinter bringen](../commands/inflict-fimblewinter.md)
- [Blitzschlag herabrufen](../commands/inflict-lightning.md)
- [Zorn des Himmels herabrufen](../commands/inflict-firestorm.md)
- [Erdbeben auslösen](../commands/inflict-earthquake.md)
- [Wermut herabrufen](../commands/inflict-wormwood.md)
- [Halt](../commands/halt.md)
- [Verhören](../commands/interrogate.md)
- [Angreifen](../commands/attack.md)
- [Beten](../commands/pray-at-church.md)
- [Um Rechtschaffenheit beten](../commands/pray-for-righteousness.md)
- [Besetzen](../commands/garrison.md)
- [Munition auffüllen](../commands/resupply.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Fliehen](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Fähigkeiten <!-- #abilities -->

**Woher die Kraft kommt.** Die Taten Gottes verbrauchen nicht die Aufladung des Bischofs, sondern die deiner Kathedralen (die deiner Verbündeten zählen mit); jede Tat leert sie alle. Jede Kathedrale fasst anfangs 100, nach dem [Kreuzzug](../upgrades/crusade.md) 400, nach der [Hexenjagd](../upgrades/malleus-maleficarum.md) 1000 und 1200, sobald du eine [Statue des Erzengels](../buildings/michael-statue.md) fertigstellst. Nach dem Kreuzzug füllt sich jede Kathedrale von selbst um etwa 0,7 pro Sekunde. Lässt du Bischöfe an einer Kathedrale **[um Rechtschaffenheit beten](../commands/pray-for-righteousness.md)**, kommen pro Bischof etwa 0,5 pro Sekunde dazu, auch schon vor dem Kreuzzug. Taten Gottes reichen 100 m weit (Blindheit 200 m).

- **[Visionen](../commands/inflict-vision.md):** 100. Zeigt dir alle Militäreinheiten des Spielers, dem das Ziel gehört.
- **[Mit Blindheit schlagen](../commands/inflict-blindness.md):** 400, nach dem Kreuzzug. Einheiten und Gebäude im Umkreis von 5 m um das Ziel sehen 45 s lang nichts.
- **[Pest verbreiten](../commands/inflict-plague.md):** 300, nach dem Kreuzzug. Das Ziel und bis zu 13 Einheiten im Umkreis von 20 m verlieren 30 s lang alle 3 s 5–15 Trefferpunkte. Sie kann auch deine eigenen Einheiten treffen.
- **[Fimbulwinter bringen](../commands/inflict-fimblewinter.md):** 300, nach der Hexenjagd. Jede Einheit im Umkreis von 30 m, gleich welcher Seite, friert für 60 s fest.
- **[Blitzschlag herabrufen](../commands/inflict-lightning.md):** 700, benötigt die Statue. Die getroffene Einheit verliert 400 Trefferpunkte; Einheiten im Umkreis von 12 m verlieren bis zu 480, je näher, desto mehr. Ein getroffenes Gebäude fängt Feuer.
- **[Zorn des Himmels herabrufen](../commands/inflict-firestorm.md):** 1000, nach der Hexenjagd. 16 s lang verliert jede Einheit im Umkreis von 30 m alle 2 s 8 Trefferpunkte (insgesamt 64), und Gebäude im Umkreis von 20 m können Feuer fangen.
- **[Erdbeben auslösen](../commands/inflict-earthquake.md):** 900, nach der Hexenjagd. Jede Einheit im Umkreis von 50 m verliert 30–120 Trefferpunkte, jedes Gebäude 200–420 Festigkeit.
- **[Wermut herabrufen](../commands/inflict-wormwood.md):** 1000, benötigt die Statue. Nahe dem Ziel schlägt ein fallender Stern ein: Gebäude im Umkreis von 20 m werden zertrümmert, Einheiten im Umkreis von 10 m verlieren etwa 250 Trefferpunkte, und jede Einheit im Umkreis von 30 m verliert einen zufälligen Teil ihrer Trefferpunkte, womöglich alle.
- **[Beten](../commands/pray-at-church.md):** in einer Kirche; Bauern, die dort zum Gottesdienst gehen, bringen mehr mit zurück (Frömmigkeit 3).
- **Zauber verpuffen:** Feindliche Flüche, Umschlingungen und Besessenheiten gegen Einheiten im Umkreis von 50 m um ihn schlagen fehl.

> **wkbai.** Ein Blitz kratzt ein Gebäude nur an (6 % seiner Festigkeit), setzt es aber weiterhin in Brand; im Originalspiel kostete er es pauschal 350.

## Stark gegen <!-- #strong-against -->

- **Große Armeen und Städte.** Erdbeben, Wermut, Pest und der Zorn des Himmels treffen alles in weitem Umkreis, durch jede Rüstung hindurch.
- **Bogenschützen**: Dank Pfeilschutz und vorderer Rüstung 5 richtet ein Pfeil von vorn nichts bei ihm aus. Das Spiel stuft ihn als gut gegen Bogenschützen und Belagerungsgeräte ein.

## Schwach gegen <!-- #weak-against -->

Die Schadenszahlen unten gelten pro Schlag oder pro Schuss, ohne Boni durch Forschung, Erfahrung, Höhe und Formation: Angriff minus Rüstung auf der getroffenen Seite (siehe [Kampf](../mechanics/combat.md)).

- **Kavallerie und Musketiere.** Ein Ritter richtet 24 pro Schlag an, eine Kugel 15; er hat 100 Trefferpunkte.
- **Zeit.** Die großen Taten brauchen Forschung, eine Statue und viel Gebet.
- **Gedränge**: Pest, Fimbulwinter, Blitzschlag, Erdbeben und Wermut treffen auch deine eigenen Einheiten im Gebiet.

## Tipps <!-- #tips -->

- Lass die ganze Partie über ein oder zwei Bischöfe an einer Kathedrale beten; das füllt den Vorrat.
- Schlag zu, bevor die Armeen aufeinandertreffen, solange nur der Feind im Gebiet steht.
- Halte Bischöfe weit hinter der Linie: 100 Trefferpunkte halten nicht lange.
