---
title: Priester
order: 10
translation-of: 079456174683
---

# Priester

<!-- gen:icon -->
![Priester](game:interface/icons/characters/celestial_priest.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Priest
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 150 Nahrung, 150 Holz |
| Nahrungsverbrauch | 4 |
| Trefferpunkte | 80 |
| Rüstung | 5 (vorn 5, Seiten 3,75, hinten 0,5) |
| Nahkampfangriff | 15 alle 2 s |
| Tempo | 4 |
| Sichtweite | 5 (25 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Der Priester ist der imperiale Gottesmann aus der [Kirche](../buildings/church-stone.md), für 150 Nahrung und 150 Holz. Er verdoppelt den Schaden deiner Truppen, verbrennt Dämonen, entlarvt Spione und Sukkuben und lässt deine Bauern fleißiger arbeiten. Er hat nur 80 Trefferpunkte und einen Schlag mit 15 Schaden, aber Pfeile können ihm kaum etwas anhaben: Er erleidet nur ein Viertel ihres Schadens.

## Fähigkeiten <!-- #abilities -->

- **Aufladung:** Seine Zauber zehren von einem Aufladebalken mit 60 Punkten, der sich um etwa 1 pro Sekunde füllt.
- **[Segen](../commands/bless.md)** (60 Punkte, Reichweite 50 m): Das Ziel und bis zu 7 seiner nächsten Verbündeten im Umkreis von 20 m richten 30 Sekunden lang **doppelten Schaden** an, im Nahkampf wie mit Geschossen. Ein Segen hebt auch einen Fluch auf. Ein Priester, der eine Einheit [bewacht](../commands/guard.md), segnet sie von selbst, wenn er die Punkte dafür hat.
- **[Dämonen austreiben](../commands/exorcism.md)** (15 Punkte, Reichweite 70 m): 100 Schaden bei einer dämonischen Einheit, verteilt mit den dämonischen Einheiten dieses Spielers im Umkreis von 10 m. Dämonische Einheiten sind [Sukkubus](succubus.md), [Hohepriesterin](high-priestess.md), [Erzdruide](arch-druid.md), die Elementare, [Fomorische Bestie](rock-thrower.md), [Todeswurm](infernal-engine.md), [Spinnendämon](horde-spewer.md), [Schnatternde Horde](gibbering-horde.md), [Behemoth](behemoth.md) und [Abaddon](abaddon.md).
- **[Einen Ketzer verbrennen](../commands/burn-heretic.md):** Verbrennt einen predigenden Ketzer (einen Bauern, von dem ein Sukkubus Besitz ergriffen hat) und befreit die Bauern, die ihm zugehört haben. Kostet keine Punkte.
- **Entlarven:** Feindliche Spione, Sukkuben und besessene Bauern, die in seine Sichtweite (25 m) kommen, verlieren ihre Verkleidung.
- **Heiliger Schutz:** Bei deinen Einheiten im Umkreis von 50 m um ihn schlagen feindliche Zauber (Bezaubern, Besessenheit, Berserkerwut) fehl.
- **[Beten](../commands/pray-at-church.md):** Klicke auf eine Kirche, die gerade niemand sonst nutzt. Solange er dort betet, halten deine Bauern nach jeder siebten Lieferung an dieser Kirche zum Gebet an und können danach 1 Einheit Güter mehr tragen.
- **[Um Rechtschaffenheit beten](../commands/pray-for-righteousness.md):** An deiner Kathedrale oder an einem Gebäude, das gerade das Opfer für den Erzengel bringt, beschleunigt er den Vorgang (0,3 alle 1,1 Sekunden).

## Stark gegen <!-- #strong-against -->

- **Dämonen und heidnische Zauberkundige**: Eine Austreibung kostet einen einzelnen [Sukkubus](succubus.md) 100 Trefferpunkte (und mehr als 100 hat er nicht).
- **Spione und besessene Bauern**, die er entlarvt.
- **Bogenschützen**: Ihre Pfeile kratzen ihn kaum.

## Schwach gegen <!-- #weak-against -->

- **Jeder Soldat, der ihn erreicht**, vor allem Kavallerie und Musketiere (Kugeln richten ihren vollen Schaden abzüglich seiner Rüstung 5 an).
- Ein Dämon in einer Gruppe teilt sich die Austreibung mit den anderen, jeder bekommt also weniger ab.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Kirche](../buildings/church-stone.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nichts außer dem Ausbildungsgebäude und den Kosten.
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- Nichts: schaltet kein Gebäude, keine Einheit und keine Forschung frei.
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Erobern](../commands/capture.md)
- [Halt](../commands/halt.md)
- [Dämonen austreiben](../commands/exorcism.md)
- [Verhören](../commands/interrogate.md)
- [Einen Ketzer verbrennen](../commands/burn-heretic.md)
- [Segen](../commands/bless.md)
- [Angreifen](../commands/attack.md)
- [Beten](../commands/pray-at-church.md)
- [Truppen zu Bauern machen](../commands/military-unit-convert-to-peasant.md)
- [Besetzen](../commands/garrison.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Um Rechtschaffenheit beten](../commands/pray-for-righteousness.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Fliehen](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Tipps <!-- #tips -->

- Gib deiner vordersten Linie den [Segen](../commands/bless.md), kurz bevor sie auf den Feind trifft; 30 Sekunden doppelter Schaden gewinnen die meisten Kämpfe.
- Gib jeder Armee, die gegen Heiden kämpft, einen Priester mit: Er entlarvt Sukkuben und lässt ihre Zauber fehlschlagen.
- Wende die Austreibung bei einzelnen Dämonen an; bei einer Menge verteilt sich der Schaden zu sehr.
- Lass einen untätigen Priester daheim [beten](../commands/pray-at-church.md).
