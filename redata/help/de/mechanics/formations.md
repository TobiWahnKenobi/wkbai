---
title: Formationen
order: 90
translation-of: 9abf0f4bde53
---

# Formationen <!-- #formations -->

Acht oder mehr Soldaten eines Typs können sich zu einem Block formieren. Eine Formation bewegt sich gemeinsam, kämpft gemeinsam und teilt die Schläge, die sie einsteckt. Wie du den Befehl gibst, steht unter [der Befehl Formieren](../commands/formation.md); auf dieser Seite geht es um die Regeln.

## Formieren <!-- #forming-up -->

- **Mindestens 8** Einheiten. Fußvolk und Reiter, Bogenschützen und Piken dürfen in einer Formation gemischt sein ([gemischte Formationen](#mixed-formations)).
- **Vier Formen:** Linie, Kolonne, Kreis und Keil. Der Keil ist nur für schwere Einheiten.
- **Beitreten:** Weitere Einheiten des Typs können einer Formation [beitreten](../commands/join-formation.md); sie formiert sich dann mit ihnen neu.
- **Auflösen:** Eine Formation, die unter **8** Mitglieder fällt, zerfällt in einzelne Einheiten.

| Form | Wie sie steht |
|---|---|
| **Linie** | mindestens zwei Reihen, bis zu 12 je Reihe |
| **Kolonne** | etwa zehn Reihen tief, schmal |
| **Keil** | einer an der Spitze, dann 2, 3, 4 ... |
| **Kreis** | Ringe mit Blick nach außen; der äußere Ring hat einen Radius von 12 m oder mehr |

## Boni <!-- #bonuses -->

Eine Formation vervielfacht Angriff und Rüstung ihrer Mitglieder und ändert ihr Marschtempo:

| Form | Angriff | Rüstung | Tempo (zu Fuß / zu Pferd) | Teilt einen Treffer mit | Erlittener Schaden insgesamt |
|---|---|---|---|---|---|
| Linie | ×1,2 | ×1,2 | −10 % / −10 % | den 5 nächsten | 60 % |
| Kolonne | ×0,7 | ×0,5 | +40 % / ±0 | den 2 nächsten | 20 % |
| Keil | ×1,5 | ×0,5 | ±0 / +10 % | den 4 nächsten | 40 % |
| Kreis | ×1,0 | ×1,5 | ±0 / ±0 | den 8 nächsten | 80 % |

- **Rüstung über 1 schützt mehr:** Rüstung wird vom Angriff abgezogen, ×1,5 zieht also von jedem Schlag anderthalbmal so viel ab.
- **Geteilter Schaden.** Ein Treffer von mehr als 4 Trefferpunkten auf ein formiertes Mitglied trifft nicht dieses allein: Der angegebene Anteil verteilt sich gleichmäßig auf die nächsten Mitglieder, das getroffene mitgezählt. Eine Linie, die für 10 getroffen wird, verliert insgesamt 6 Trefferpunkte, je 1,2 bei 5 Mann. Eine Formation, die noch nicht steht (noch in ihre Form marschiert), teilt nicht.
- **Der erste Schlag des Keils** richtet dreifachen Schaden an, einmal je Keilbefehl.
- **Schwere Infanterie im Kreis** erleidet durch Geschosse 30 % weniger Schaden, und ein Kreis wehrt Angriffe von allen Seiten ab.
- **Erfahrung** gilt für alle, die darunter liegen, mit dem Durchschnitt der Formation ([Erfahrung](experience.md)).

## Kämpfen <!-- #fighting -->

- **Auf Angriffsbefehl** marschiert eine Formation als Block zu ihrem Ziel und greift an, sobald sie da ist: Jedes Mitglied sucht sich ein Opfer im Umkreis von 40 m (8 m beim Kreis) und geht darauf los; ist es noch nicht in Reichweite, reitet oder marschiert es hin. Jedes Mitglied ohne eigenes Opfer wird auf eines geschickt, sodass die ganze Formation kämpft, in Linie, Kolonne oder Kreis wie im Keil, nicht nur die ersten, die Feindberührung haben. Alle 2,5 Sekunden werden Nachzügler, die mehr als 30 m entfernt sind, zurückgerufen, und wenn der Kampf vorbei ist, formiert sich der Block dort neu, wo er steht.
- **Ohne Befehl** stürmt eine Nahkampfformation nicht auf das los, was sich nähert. Sie reagiert auf Schläge:
  - Ein Schlag gegen die **Vorderseite** eines Mitglieds (beim Kreis: egal wohin) bringt die ganze Formation dazu, sich zu wehren.
  - Bei einem Schlag in **Flanke oder Rücken** verlässt das Mitglied die Formation und kämpft allein; nach 5 Sekunden greift auch der Rest der Formation ein. Das Mitglied kehrt zurück, wenn es nichts mehr zu tun hat.
- **Schützenformationen** schießen von ihren Plätzen und treten nie aus dem Block, um zu schießen. Im Stehen feuern sie auf alles in Reichweite und beachten „Nicht schießen“ nicht. Im Nahkampf angegriffen, wehren sie sich.
- **Der Ansturm eines Keils** läuft genauso ab: Die Reiter an der Spitze schlagen zuerst zu, die übrigen steigen binnen Sekunden ein, auch wenn der Keil durch den Feind hindurchziehen soll.
- **In den Feind hineinreiten:** Ein Reiter, der mitten unter feindliche Soldaten gerät, etwa nachdem ein Keil durch eine Linie von Speerwerfern oder anderen Plänklern geritten ist, kämpft gegen sie, statt bei ihnen herumzustehen.
- **Nach einem Formationswechsel** gilt die Formation als untätig, sobald sie steht, sodass Bogenschützen und andere Schützen darin auf Feinde schießen, die sie wieder sehen.
- **Leichte Truppen in Formation plänkeln nicht.**
- **Schwer verletzte Mitglieder** (15 % ihrer Trefferpunkte oder weniger) verlassen sie und laufen nach Hause.
- Es gibt keine Moral: Eine Formation flieht nicht.

## Bewegung <!-- #moving -->

- Eine Formation hält etwa das Tempo ihres langsamsten Mitglieds, verändert durch die Form (Tabelle oben).
- Auf unebenem Gelände können Mitglieder eine Weile aus ihren Plätzen fallen und dann aufschließen.

## Gemischte Formationen <!-- #mixed-formations -->

Im Original richteten sich die Abstände einer gemischten Formation nach der Einheit, die zufällig zuerst kam, und jedes Mitglied blieb dort, wo es gerade stand. So landeten Bogenschützen in der ersten Reihe, und Ritter bedrängten Speerkämpfer.

Mit der Option **Verbesserte gemischte Formationen** von wkbai (standardmäßig an, [die Option](../options/controls/mouse.md#improved-mixed-formations)):

- Die Plätze richten sich nach dem breitesten Mitglied, aber nie mehr als 25 m von der Mitte entfernt, sodass die Enden im Kampf bleiben.
- In Linie, Kolonne oder Keil nehmen Reiter die äußeren Reihen, Nahkämpfer die vorderen und Bogenschützen und Musketiere die hinteren.
- Ob die Formation ein Ziel erreichen kann, wird für jede Art von Mitglied geprüft, und wenn sie in den Kampf geschickt wird, schießen ihre Bogenschützen und Musketiere, statt zum Schwert zu greifen.

Die Formation marschiert in beiden Fällen im Tempo ihres langsamsten Mitglieds.

![Eine Linie aus Waffenknechten hält gegen Kavallerie, dahinter ein Kreis](shot:mech-formations-line-orb)

> **wkbai.** In dieser Version von wkbai dreht sich eine stehende Formation ohne Befehl zu einem Angriff aus Flanke oder Rücken, wenn die Angreifer mehr als 50° neben ihrer Front stehen: eine eigene Regel von wkbai. Das Original dreht eine Formation nie; nur ihre Mitglieder verlassen sie. Diese Version teilt den Schaden auch noch nicht zwischen den Mitgliedern auf: Jedes steckt seine Treffer voll ein. Beides wird dem Original angeglichen. Frühere Versionen von wkbai ließen nur die ersten drei Mitglieder einer Formation kämpfen, während die übrigen zusahen; jetzt kämpfen alle, wie im Original.
