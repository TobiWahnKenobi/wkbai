---
title: Diplomatie
order: 150
translation-of: 7bd4f3d975d9
---

# Diplomatie <!-- #diplomacy -->

## Die drei Beziehungen <!-- #the-three-relations -->

Zwischen je zwei Spielern besteht eine Beziehung, in beide Richtungen dieselbe:

| Beziehung | Was sie bedeutet |
|---|---|
| **Verbündet** | Eure Einheiten greifen einander nie an und können einander bewachen. Die Einheiten der Verbündeten siehst du auch im Nebel. Kirchen, Windmühlen und Ähnliches von Verbündeten dienen auch deinen Bauern. |
| **Neutral** (im Frieden) | Die Einheiten lassen einander in Ruhe, aber nichts wird geteilt. |
| **Feind** | Die Einheiten kämpfen, sobald sie einander sehen. Jeder Spieler beginnt als Feind aller anderen, wenn die Teams nichts anderes sagen. |

## Beziehungen ändern <!-- #changing-relations -->

Was in der Lobby gewählt wurde, entscheidet, ob sich Beziehungen im Spiel ändern können ([die Einstellungen der Lobby](../ui/frontend/skirmish/settings.md)):

- **„Diplomatie erlauben“ an, keine Teams:** Jeder Spieler darf seine Beziehungen ändern.
- **Teams gewählt:** Mitglieder eines Teams sind Verbündete und alle anderen Feinde, das ganze Spiel lang.
- **Keines von beiden:** Jeder ist jedermanns Feind, das ganze Spiel lang.

Sind Änderungen erlaubt:

- **Eine schlechtere Beziehung setzt du sofort:** Erkläre einem Verbündeten oder Neutralen den Krieg oder beende ein Bündnis.
- **Eine bessere ist ein Angebot.** Der andere Spieler sieht es und kann annehmen; damit gilt die Beziehung für beide. Angebote verfallen nicht. Ein Angebot wird zurückgezogen, wenn du es abbrichst oder stattdessen eine schlechtere Beziehung setzt.
- **Kapitulieren** kann man nicht.

## Die Fenster <!-- #the-windows -->

Die obere Leiste hat drei Schaltflächen ([die Diplomatiefenster](../ui/hud/diplomacy-window.md)):

- **Diplomatie:** deine Beziehung zu jedem Spieler und Angebote, die du machen, annehmen oder zurückziehen kannst. Sie leuchtet nur, wenn Änderungen erlaubt sind.
- **Weltdiplomatie:** die Beziehungen aller zu allen. Sie braucht eine [Taverne](../buildings/tavern-wood.md).
- **Tribute:** Gib einem anderen Spieler Nahrung, Material oder Gold. Sie brauchen einen [Handelsposten](../buildings/trading-post.md) und erlaubte Diplomatie oder gewählte Teams.

## Tribute <!-- #tributes -->

- Wähle Mengen je Spieler und Ware: Ein Klick gibt 10 dazu, Umschalttaste+Klick 50, ein Rechtsklick nimmt 10 weg. Mehr, als du hast, kannst du nicht geben.
- **Senden** liefert alles auf einmal, direkt in den Vorrat des anderen. Er bekommt eine Nachricht.
- Computergeneräle können dich um Tribut bitten, manchmal mit einer Drohung.

## Computergeneräle und Diplomatie <!-- #ai-generals-and-diplomacy -->

- Computergeneräle machen und beantworten Angebote untereinander und mit dir, wie es ihrem Charakter entspricht: manche kriecherisch, manche schlicht, manche arrogant. Ihre Nachrichten erscheinen in einem Fenster mit ihrem Porträt.
- Ihre Werte im Editor (Gier, Verrat, Stolz, Freundlichkeit, Redseligkeit) bestimmen, wie sie sich verhalten ([Computergegner](ai-opponents.md)).

![Das Fenster „Diplomatie“ mit einem Bündnisangebot eines Computergenerals](shot:mech-diplomacy-offer)

> **wkbai.** Alle drei Fenster, Angebote, Tribute und die Nachrichten der KI funktionieren wie im Original. wkbai benachrichtigt die andere Seite, sobald ein Skript eine Beziehung ändert; das Original aktualisierte nur sein Fenster.
