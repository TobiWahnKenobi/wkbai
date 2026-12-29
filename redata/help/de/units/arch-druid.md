---
title: Erzdruide
order: 10
translation-of: 7f581ea970e1
---

# Erzdruide

<!-- gen:icon -->
![Erzdruide](game:interface/icons/characters/Pagan_Arch_Druid.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Arch Druid
```

<!-- facts:static -->
| | |
|---|---|
| Kosten | 250 Nahrung, 150 Gold |
| Nahrungsverbrauch | 3 |
| Trefferpunkte | 60 |
| Rüstung | 5 (vorn 2, Seiten 0, hinten 0) |
| Nahkampfangriff | 10 alle 2 s |
| Tempo | 5 |
| Sichtweite | 7 (35 m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Rolle <!-- #role -->

Der Erzdruide ist der ranghöchste heidnische Zauberkundige aus dem [Mondtempel](../buildings/black-mass.md); jeder Spieler kann nur einen haben. Er erweckt Elementare aus Bäumen, Felsen und Gold, verwandelt Feinde in Bäume, umschlingt und verflucht sie und macht deine Truppen gegen Pfeile fest. Im Kampf taugt er wenig: 60 Trefferpunkte, Rüstung 2 vorn und ein Schlag mit 10 Schaden.

## Ausgebildet in / gebaut von <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Ausgebildet in:** [Mondtempel](../buildings/black-mass.md)
<!-- /gen:trained -->

## Voraussetzungen <!-- #needs -->

<!-- gen:needs -->
- Nur heidnische oder neutrale Seite: Die Schaltfläche verschwindet, sobald du dieses Gebäude baust: [Kirche](../buildings/church-stone.md) (der imperiale Weg).
<!-- /gen:needs -->

## Führt zu <!-- #leads-to -->

<!-- gen:leads -->
- **Kann werden zu oder herbeirufen:** [Holzelementar](wood-elemental.md), [Steinelementar](stone-elemental-large.md), [Goldelementar](gold-elemental-large.md)
<!-- /gen:leads -->

## Befehle <!-- #commands -->

<!-- gen:commands -->
- [Holzelementar erwecken](../commands/awaken-wood-elemental.md)
- [Steinelementar erwecken](../commands/awaken-stone-elemental.md)
- [Goldelementar erwecken](../commands/awaken-gold-elemental.md)
- [Grünwuchs](../commands/greengrow.md)
- [Rindenhaut](../commands/barkskin.md)
- [Umschlingen](../commands/entangle.md)
- [Erobern](../commands/capture.md)
- [Halt](../commands/halt.md)
- [Dunkles Portal erschaffen](../commands/dark-portal.md)
- [Verhören](../commands/interrogate.md)
- [Ungläubigen verbrennen](../commands/burn-unbeliever.md)
- [Reparieren (Hohepriesterin)](../commands/high-priestess-repair.md)
- [Dunkles Portal betreten](../commands/enter-dark-portal.md)
- [Fluch](../commands/curse.md)
- [Angreifen](../commands/attack.md)
- [Truppen zu Bauern machen](../commands/military-unit-convert-to-peasant.md)
- [Besetzen](../commands/garrison.md)
- [An Bord gehen](../commands/board-vessel.md)
- [Munition auffüllen](../commands/resupply.md)
- [Die nächste gewählte Einheit bewachen](../commands/guard.md)
- [Fliehen](../commands/run-away.md)
- [Bewegen](../commands/move.md)
<!-- /gen:commands -->

## Fähigkeiten <!-- #abilities -->

Seine Zauber zehren von einem Aufladebalken mit 200 Punkten, der leer beginnt und sich von selbst um etwa 1 Punkt pro Sekunde füllt; von leer bis voll dauert es also rund 190 s. Vorratswagen füllen ihn nicht. Die Zauber reichen 70 m weit. Jeder seiner lebenden Elementare bremst den Balken: ein Holzelementar um ein Viertel, ein Steinelementar um ein Drittel, ein Goldelementar um die Hälfte. Bei 4 Holz- oder 2 Goldelementaren steht er still.

- **[Holzelementar erwecken](../commands/awaken-wood-elemental.md):** 75 Punkte, an jedem Baum. Der Baum schrumpft 15 s lang und wird zu einem [Holzelementar](wood-elemental.md): 200 Trefferpunkte, Schläge mit 40 Schaden, Rüstung 15 rundum, Tempo 5. Ein Gebäude ist nicht nötig.
- **[Steinelementar erwecken](../commands/awaken-stone-elemental.md) / [Goldelementar erwecken](../commands/awaken-gold-elemental.md):** an einem Fels- oder Goldvorkommen, das dabei verbraucht wird. Es kostet so viele Punkte, wie noch Stein oder Gold darin steckt; ein volles Vorkommen mit 200 braucht also einen vollen Balken. Je größer das Vorkommen, desto größer der Elementar: Ein volles ergibt 500 Trefferpunkte und Schläge mit 100 Schaden. Benötigt ein [Arkanum](../buildings/arcanum.md).
- **[Grünwuchs](../commands/greengrow.md):** 100 Punkte, 35 m. Verwandelt eine feindliche Einheit und bis zu 3 ihrer Kameraden im Umkreis von 7 m in Bäume. Benötigt den [Weidenmann](../buildings/wickerman.md). Der Spinnendämon, der Todeswurm, der Behemoth, Abaddon und der Druide selbst sind immun.
- **[Umschlingen](../commands/entangle.md):** 70 m. Feindliche Einheiten im Umkreis von 20 m um das Ziel bleiben wie angewurzelt stehen und verlieren alle 3 s 4 Trefferpunkte. Auch wer erst später in das Gebiet läuft, wird gefangen. Der Zauber hält 30 s; Einheiten, die herauskommen, können sich wieder bewegen.
- **[Rindenhaut](../commands/barkskin.md):** auf eine eigene Einheit im Umkreis von 70 m und die Einheiten neben ihr im Umkreis von 20 m. 20 s lang richten Pfeile und Wurfspeere bei ihnen nur ein Viertel ihres Schadens an. Sie kostet 5 Punkte pro Einheit, zum Wirken müssen aber 150 im Balken sein. Jede Einheit kann sie nur einmal pro Partie erhalten.
- **[Fluch](../commands/curse.md):** 45 Punkte. Das Ziel und seine 7 nächsten Kameraden im Umkreis von 10 m richten 30 s lang nur halben Schaden an, im Nahkampf wie mit Geschossen. Außerdem hebt er einen Segen auf.
- **[Dunkles Portal erschaffen](../commands/dark-portal.md):** 60 Punkte. Öffnet 10 m vor ihm einen Durchgang zu einem besessenen Bauern von dir (dafür sorgt ein [Sukkubus](succubus.md)), der zum Ausgang wird. Das Portal bleibt etwa 120 s offen oder so lange, bis Einheiten mit zusammen 1200 Trefferpunkten hindurchgegangen sind. Benötigt ein [Arkanum](../buildings/arcanum.md).
- **[Ungläubigen verbrennen](../commands/burn-unbeliever.md):** Er geht zu einem Bauern, der Ketzerei predigt, und verbrennt ihn.
- **Zauber verpuffen:** Feindliche Flüche, Umschlingungen, Besessenheiten und Beschwörungen gegen Einheiten im Umkreis von 50 m um ihn schlagen fehl.

Stirbt der Druide, verwandeln sich seine Elementare zurück: Holzelementare in Bäume, Stein- und Goldelementare in kleine Haufen aus Stein oder Gold.

## Stark gegen <!-- #strong-against -->

- **Große Truppenmassen.** Umschlingen und Grünwuchs wirken auf ganze Gruppen, und der Fluch halbiert den Schaden eines ganzen Blocks.
- **Belagerungsgeräte und langsame Truppen**, die nicht aus der Umschlingung herauskommen; das Spiel stuft ihn als gut gegen Belagerungsgeräte ein.
- **Bogenschützen**, dank der Rindenhaut für deine eigenen Truppen und dank seiner eigenen Rüstung gegen Pfeile: Ein Pfeil richtet bei ihm nur etwa 2 Schaden an.

## Schwach gegen <!-- #weak-against -->

- **Alles, was an ihn herankommt.** 60 Trefferpunkte und Rüstung 2: Ein Ritter richtet 27 pro Schlag an, die Kugel eines Musketiers 18.
- **Musketiere und Kavallerie**: Kugeln durchschlagen seinen Pfeilschutz, und Reiter sind schneller bei ihm als seine Zauber bei ihnen.
- **Feindliche Geistliche.** Ein [Priester](priest.md), ein [Bischof](bishop.md), eine Königsfigur, eine Kirche oder ein Tempel im Umkreis von 50 m um sein Ziel lässt Fluch und Umschlingen fehlschlagen, und die Punkte sind verloren. Ein [Inquisitor](inquisitor.md) fügt ihm mit heiligem Feuer doppelten Schaden zu und kann ihn austreiben.

## Tipps <!-- #tips -->

- Du kannst nur einen haben: Halte ihn hinter deiner Linie und außer Reichweite von Musketieren.
- Erwecke früh einen Holzelementar; er ist der billigste und braucht keine Forschung.
- Umschlinge den Feind und decke ihn dann mit Geschossen ein oder stürme los, solange er stillsteht.
- Grünwuchs und die Zauber für Stein, Gold und Portal brauchen gegensätzliche Gebäude (der [Weidenmann](../buildings/wickerman.md) schließt das [Arkanum](../buildings/arcanum.md) aus und umgekehrt): Entscheide dich für einen Weg.
