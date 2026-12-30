---
title: Sieg und Niederlage
order: 190
translation-of: a5177036a651
---

# Sieg und Niederlage <!-- #victory-and-defeat -->

## Standardmodus <!-- #standard-mode -->

- **Du verlierst**, wenn dein letzter Gutshof, Bergfried, deine letzte Burg oder dein letzter Palast zerstört wird. Dann fällt auch alles andere, was dir gehört: Deine Einheiten sind fort, und deine Gebäude stürzen ein. Du verlierst auch, wenn dir gar nichts mehr bleibt.
- **Du gewinnst**, wenn du als letzter Spieler übrig bist oder alle Übrigen deine Verbündeten sind: Verbündete gewinnen gemeinsam.
- Wer verliert, erfährt es durch eine Nachricht; du kannst bleiben und den Rest des Spiels ohne Nebel verfolgen ([Kriegsnebel](fog-of-war.md#settings)) oder gehen.

### Königsfigur <!-- #king-piece -->

Ist **Königsfigur** in der Lobby an, bekommt jeder Spieler zusätzlich einen **König**, der zu Beginn vor dem Gutshof steht. Er sieht aus wie der Fürst seiner Seite und verändert sich mit deiner [Gesinnung](alignment.md).

- **Du verlierst**, wenn dein König getötet wird oder wenn der Hauptsitz zerstört wird, in dem er residiert. Er wechselt seinen Sitz, indem er in einen anderen deiner Hauptsitze geht.
- Pass auf ihn auf: Bring ihn in einem Gebäude unter, bewache ihn, schick ihn nicht in den Krieg.

## Walhalla-Modus <!-- #valhalla-mode -->

Eine Schlacht ohne Wirtschaft: Armeen, die vor dem Spiel gekauft werden, kämpfen um Flaggen.

- **Die Armee:** Im Reiter *Armee ausheben* der Lobby gibt jeder Spieler **Rohstoffpunkte** (standardmäßig 2500) für Kompanien seiner Gesinnung aus ([Armee ausheben](help:ui/frontend/skirmish/army)). Zu Beginn verschwindet alles außer deinem Gutshof, und deine Kompanien sammeln sich darum herum und formieren sich zur Kolonne.
- **Nahrung:** Du beginnst mit der *Nahrung in Walhalla* (standardmäßig 20.000) für den Unterhalt deiner Armee; Bauernhöfe für mehr gibt es nicht.
- **Leben:** Ist *Leben je Einheit* eingestellt, kommt ein gefallener Soldat als Verstärkung an den Sammelpunkten deines Gutshofs zurück, solange er noch Leben hat. *Unendlich* (Standard) bringt alle zurück.
- **Flaggen:** Auf der Karte stehen eroberbare Flaggen (standardmäßig 4). Mit [Erobern](../commands/capture.md) nimmst du eine ein, indem du eine Einheit neben sie bringst. Jede Flagge, die du hältst, bringt jede Sekunde ihre Siegpunkte auf dein Konto.
- **Du gewinnst**, wenn du die Grenze der **Siegpunkte** erreichst (standardmäßig 10.000) oder als letzte Armee übrig bist (mit deinen Verbündeten).

Die Flaggenregeln sind die Skripte „King of the Hill“ der Spieldaten.

> **wkbai.** Das ausgelieferte Skript sagte dem Spieler, der die Grenze der Siegpunkte erreichte, er habe verloren, und dem Verlierer, er habe gewonnen. Der Patch von wkbai gibt dem richtigen Spieler den Sieg.

## Die Kampagne <!-- #the-campaign -->

Jede Provinz der [Kingmaker-Kampagne](campaign.md) hat eigene Ziele, die du zu Beginn und in den Missionszielen (O) erfährst. Ein Sieg erobert die Provinz; eine Niederlage bringt dich ohne Gewinn zurück ins Hauptmenü.

![Die Siegmeldung nach dem Fall des letzten feindlichen Gutshofs](shot:mech-victory-message)
