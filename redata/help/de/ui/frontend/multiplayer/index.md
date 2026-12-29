---
title: Mehrspieler
order: 55
translation-of: 306fee31b5f6
---

# Mehrspieler <!-- #multiplayer -->

Spiel mit anderen über ein lokales Netzwerk oder das Internet. Von hier aus hostest du ein neues Spiel auf einer Karte, hostest ein gespeichertes Spiel, um es fortzusetzen, trittst einem Spiel über seine Adresse bei oder suchst dir eines aus der Liste der angebotenen Spiele aus.

![Die Seite „Mehrspieler“, Reiter „Spiele suchen“](shot:frontend-multiplayer-games)

## Die Reiter <!-- #the-tabs -->

- **Neues Spiel:** ein neues Spiel auf einer Karte hosten.
- **Spiel laden:** ein gespeichertes Spiel hosten und weiterspielen.
- **Spiele suchen:** die Spiele, die andere hosten, um einem beizutreten.

## Neues Spiel <!-- #new-game -->

Die Kartenliste wie in der [Gefechtslobby](../skirmish/settings.md#the-map-list). Wähle eine Karte, gib deinen Namen ein und klicke auf **Erstellen**.

![Die Seite „Mehrspieler“, Reiter „Neues Spiel“](shot:frontend-multiplayer)

## Spiel laden <!-- #load-game -->

Die gespeicherten Spiele. Wähle eines und klicke auf **Erstellen**: Die [Lobby des gespeicherten Spiels](mpload.md) öffnet sich, und du legst fest, wer welchen der gespeicherten Spieler übernimmt.

## Spiele suchen <!-- #find-games -->

Die angebotenen Spiele, geordnet danach, wo sie gefunden wurden: zuerst das lokale Netzwerk, dann jeder Online-Dienst zur Spielersuche unter seinem Namen. Eine Überschrift sagt, wenn ein Dienst aus ist, sich noch anmeldet oder nicht funktioniert, und warum. Alle fünf Sekunden wird neu gesucht. Ein Online-Dienst braucht einen Nakama-Server: siehe [Einen Nakama-Server betreiben](../../../multiplayer/nakama-server.md).

Zu jedem Spiel siehst du:

- **Spiel:** seinen Namen.
- **Karte:** die Karte, auf der gespielt wird.
- **Spieler:** wie viele Spieler da sind und wie viele Plätze es gibt; „+n Zuschauer“, wenn Zuschauer beitreten dürfen.
- **Schloss:** „gesperrt“, wenn es ein Passwort braucht.
- **Mods:** die Mods des Hosts, in Grün, wenn deine dazu passen, in Rot, wenn nicht. „andere Version“, wenn der Host eine andere Version von wkbai hat.
- **Ping:** wie lange eine Nachricht zum Host und zurück braucht.
- Die letzte Spalte: **Lobby** (noch nicht begonnen) oder **läuft** (auch einem laufenden Spiel kannst du beitreten, wenn ein Platz frei ist, oder zuschauen).

Einem grauen Spiel kannst du nicht beitreten; wählst du es aus, steht der Grund unten auf der Seite. Ein Doppelklick auf ein Spiel tritt ihm bei.

## Volle ausblenden und Gesperrte ausblenden <!-- #hide-full-and-hide-locked -->

Die beiden runden Schalter über der Liste lassen die Spiele weg, in denen kein Platz frei ist, und die, die ein Passwort brauchen.

## Aktualisieren <!-- #refresh -->

Sucht sofort nach Spielen, statt auf die nächste Suche nach fünf Sekunden zu warten.

## Name <!-- #name -->

Dein Name für andere Spieler, höchstens 24 Zeichen. Er bleibt für das nächste Mal gespeichert. Zum Hosten und zum Beitreten brauchst du einen. Der Host speichert die Namen aller Gäste ohne Zeilenumbrüche und andere Steuerzeichen und ohne Leerzeichen am Anfang und am Ende; ein Zeichen, das kein gültiger Text ist (von einem defekten oder fremden Programm), erscheint als „?“, in Namen wie im Chat.

## Host-Adresse <!-- #host-address -->

Die Adresse des Computers, dem du beitreten willst: ein Name oder eine IP-Adresse, dahinter `:port`, wenn der Host nicht den üblichen Port 1234 benutzt (zum Beispiel `192.168.1.20` oder `example.org:1240`). Leerzeichen werden ignoriert. Die Adresse bleibt für das nächste Mal gespeichert; die Eingabetaste in diesem Feld tritt bei.

## Passwort <!-- #password -->

**Beim Hosten:** das Passwort, das Gäste zum Beitreten brauchen (leer: Jeder darf beitreten). **Beim Beitreten:** das Passwort des Hosts. Angezeigt werden nur Sternchen.

## Erstellen <!-- #create -->

Hostet ein Spiel: Im Reiter „Neues Spiel“ öffnet sich die [Lobby des Hosts](host.md) mit der gewählten Karte, im Reiter „Spiel laden“ die [Lobby des gespeicherten Spiels](mpload.md). Dafür brauchst du einen Namen und eine gewählte Karte oder einen Spielstand. Im Reiter „Spiele suchen“ ist die Schaltfläche nicht zu sehen.

## IP-Adresse beitreten <!-- #join-ip-address -->

Tritt dem Spiel an der Host-Adresse bei; die [Lobby des Gastes](guest.md) öffnet sich und stellt die Verbindung her.

## Beitreten <!-- #join-game -->

Im Reiter „Spiele suchen“: tritt dem gewählten Spiel bei (mit dem Passwort, falls es eines hat). Grau, wenn du dem Spiel nicht beitreten kannst.

## Zurück <!-- #back -->

Führt zurück ins [Hauptmenü](../main.md).

## Tipps <!-- #tips -->

- In einem lokalen Netzwerk erscheinen Spiele von selbst unter „Spiele suchen“; du musst keine Adresse eingeben.
- Willst du ohne Online-Dienst über das Internet hosten, muss der Port 1234 (UDP) deinen Computer erreichen; dafür musst du ihn vielleicht in deinem Router weiterleiten.
- Den Online-Dienst zur Spielersuche richtest du auf der Seite [Online](../../../options/online.md) der Optionen ein.

> wkbai: Der Mehrspielermodus des Originals lief über GameSpy, das es längst nicht mehr gibt. wkbai hat ein eigenes Netzwerkspiel mit einer Liste der Spiele im lokalen Netzwerk, Online-Spielersuche auf Wunsch, Passwörtern, Zuschauern und dem Beitritt zu laufenden Spielen.
