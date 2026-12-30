---
title: Ein Spiel hosten
order: 10
translation-of: 20be6c3ceda5
---

# Ein Spiel hosten <!-- #hosting-a-game -->

Die Lobby des Hosts ist die [Gefechtslobby](../skirmish/index.md), dazu kommen die beigetretenen Gäste, ein Chat und ein paar weitere Einstellungen. Das Spiel läuft auf dem Computer des Hosts; die Computer der Gäste zeigen es und schicken ihre Befehle.

![Die Lobby des Hosts mit zwei Gästen](shot:frontend-mphost)

## Die Gäste <!-- #the-guests -->

Die Liste neben der Geschichte des Generals, unter „Spieler (dein Name, Host)“: alle Gäste, die beigetreten sind. Bei einem Gast mit Position stehen deren Nummer und ob er **bereit** oder **nicht bereit** ist, bei einem ohne Position nur sein Name. „Warte auf Mitspieler ...“ heißt, dass noch niemand da ist.

- **Einem Gast einen Platz geben:** Wähle in der Liste der Startpositionen eine Position und klicke dann auf den Gast. Ein Gast kann sich auch auf seinem eigenen Bildschirm eine freie Position nehmen (die eines KI-Generals oder eine leere).
- **Entfernen:** erscheint am Ende der Zeile unter der Maus; ein Klick trennt die Verbindung zu diesem Gast.

## Chat <!-- #chat -->

Unter den Gästen: die Nachrichten der Lobby. Schreib in die Zeile ganz unten und drücke die Eingabetaste, um sie zu senden.

## Anbieten über <!-- #offer-on -->

Die Zeile unten links: wo das Spiel angeboten wird. Das lokale Netzwerk ist immer angehakt. Jeden Online-Dienst zur Spielersuche, den du eingerichtet hast, kannst du anhaken, damit das Spiel auch dort in der Liste steht; ist einer nicht bereit, siehst du seinen Zustand, und wenn du mit der Maus darauf zeigst, mehr dazu. Verliert ein Dienst die Verbindung, meldet sich wkbai von selbst wieder an und trägt dein Spiel wieder ein. So richtest du einen Dienst ein: die Optionen unter [Online](../../../options/online.md) und [Einen Nakama-Server betreiben](../../../multiplayer/nakama-server.md).

## Agenten als Spieler in diesem Spiel <!-- #agent-players-in-the-game -->

Lässt ein Gast (oder du) über die Agentensteuerung ein Programm spielen, nennt eine gelbe Zeile ganz unten ihre Namen, in jedem Reiter. Alle in der Lobby sehen sie.

## Die Einstellungen des Hosts <!-- #the-hosts-settings -->

Im [Reiter „Einstellungen“](../skirmish/settings.md) hat der Host zusätzlich diese:

## Server sperren <!-- #lock-server -->

An: Es können keine weiteren Gäste beitreten. Wer schon drin ist, bleibt. Hostest du neu, ist die Sperre wieder aufgehoben.

## KI übernimmt Spieler, die gehen <!-- #ai-takes-over-players-who-leave -->

Am Anfang an: Verlässt ein Gast ein laufendes Spiel, übernimmt ein KI-General seine Seite, und hinter dem Namen steht „ (AI)“. Ein anderer Gast kann den Platz später übernehmen. Aus: Niemand spielt diese Seite mehr.

## Zuschauer erlauben <!-- #allow-spectators -->

Am Anfang aus. An: Gäste ohne Position dürfen dem Spiel zuschauen, und Gäste dürfen einem laufenden Spiel zum Zuschauen beitreten. **höchstens** legt fest, wie viele: 1 bis 12, am Anfang 4 (bis zu 200 über ein Relay). Zuschauer sehen die ganze Karte und lesen den Chat an alle Spieler; was sie schreiben, geht nur an die anderen Zuschauer.

**Zuschauer: als Gäste** oder **über das Relay** bestimmt, wo sie zusehen: als deine Gäste, live, oder auf einem [Zuschauer-Relay](../../../multiplayer/spectator-relay.md), das ihnen das Spiel verzögert zeigt (**Verzögerung**) und sie anstelle deines Computers versorgt. Mit dem Passwort **Zuschauer** auf der Seite „Mehrspieler“ dürfen Leute zusehen, ohne mitspielen zu dürfen ([Passwörter](../../../multiplayer/spectator-relay.md#passwords)).

## Pausenzeit <!-- #pause-time -->

**Pause: je 5 Min.** und **je 30 Min.** (am Anfang): Jeder Spieler, auch der Host, darf das Spiel in jedem Abschnitt von so vielen Minuten Spielzeit so viele Minuten lang anhalten. Ein Klick auf eine der beiden Schaltflächen geht die Möglichkeiten durch; **Pause: aus** heißt, dass niemand pausieren kann.

- Die Zeit zählt für den Spieler, der angehalten hat. Mit P kann jeder das Spiel weiterlaufen lassen, und das kostet nichts.
- Ist die Pausenzeit eines Spielers aufgebraucht, geht das Spiel von selbst weiter, und er kann erst wieder pausieren, wenn der nächste Abschnitt beginnt. Während einer Pause steht die Spielzeit still, eine lange Pause lässt einen Abschnitt also nie schneller vergehen.
- Geht ein Spieler, während das Spiel seinetwegen angehalten ist, muss niemand auf ihn warten: Das Spiel geht sofort weiter.
- Geht das Spiel von selbst weiter, steht bei allen im Chat, warum („Pausenzeit aufgebraucht: Anna (5 Min. je 30). Das Spiel geht weiter“ oder dass Anna während der Pause gegangen ist).
- Während der Pause steht in der Zeile unter der oberen Leiste, wer angehalten hat und wie viel Pausenzeit er noch hat.
- Das Tempo lässt sich in einem Mehrspielerspiel nicht ändern: Es bleibt normal, und + und − auf dem Ziffernblock bewirken nichts.

## Mods <!-- #mods -->

Welche Mods die Gäste haben müssen (ein Klick nimmt die nächste Möglichkeit):

- **Mods: gleiche Spiellogik wie der Host** (am Anfang): Mods, die die Regeln ändern, müssen dieselben sein wie deine; Mods, die nur Aussehen oder Klänge ändern, sind frei.
- **Mods: Der Host schickt seine:** Ein Gast, dem deine regeländernden Mods fehlen, bekommt ihre Dateien für dieses Spiel von dir und hat danach wieder seine eigenen Mods.
- **Mods: keine erlaubt:** Gäste dürfen gar keine Mods haben.
- **Mods: nur die des Hosts:** Gäste dürfen nur Mods haben, die bei dir eingeschaltet sind (oder die in der Einstellung [`modAllowList`](../../../options/config-file.md#modallowlist) stehen).

Ein Gast, bei dem es nicht passt, wird abgewiesen und erfährt den Grund.

## Versionen <!-- #builds -->

Welches wkbai die Gäste brauchen (ein Klick nimmt die nächste Möglichkeit):

- **Versionen: alle mit diesem Netzwerkstand:** jedes wkbai mit derselben Netzwerkversion. Das ist das Mindeste: Ein Gast mit einer anderen Netzwerkversion wird immer abgewiesen, mit Angabe des Grundes.
- **Versionen: die Version des Hosts** (am Anfang): dieselbe Version wie deine, unverändert.
- **Versionen: genau die des Hosts:** ein Programm, das mit deinem identisch ist; ob das stimmt, zeigt eine Prüfaufgabe, wenn sich der Gast verbindet.

## Agenten als Spieler <!-- #agent-players -->

**Agenten als Spieler: erlaubt** (am Anfang) oder **verboten**: ob Gäste beitreten dürfen, für die über die [Agentensteuerung](../../../options/agent-control.md) ein Programm spielt.

## Starten <!-- #start -->

Startet das Spiel, sobald jeder Gast eine Position hat (oder zuschauen darf) und bereit ist; siehe [Warum „Starten“ grau ist](../skirmish/index.md#why-start-is-grey).

## Zurück <!-- #back -->

Schließt die Lobby und beendet das Hosten: Alle Gäste werden getrennt. Esc tut dasselbe.

## Tipps <!-- #tips -->

- Den Cheat-Modus gibt es im Mehrspielermodus nie.
- Ein gespeichertes Mehrspielerspiel hostest du auf der Seite „Mehrspieler“ im Reiter „Spiel laden“, siehe [die Lobby des gespeicherten Spiels](mpload.md).

> wkbai: „Server sperren“ stammt vom Original. Zuschauer, die Übernahme durch die KI, der Beitritt zu laufenden Spielen und die Prüfung von Mods und Versionen sind wkbais eigene.
