---
title: Online
order: 60
translation-of: f817e56c6665
---

# Online <!-- #online -->

Spielersuche im Internet: ein Server, auf dem angebotene Partien für alle aufgelistet werden, damit Spieler außerhalb deines lokalen Netzwerks sie unter [Mehrspieler > Spiele suchen](../ui/frontend/multiplayer/index.md#find-games) finden und ihnen beitreten können. wkbai nutzt einen Nakama-Server (freie Software von Heroic Labs), den jeder betreiben kann; ein offizieller ist nicht eingebaut. Partien in deinem lokalen Netzwerk werden ohne all das gefunden.

Willst du selbst einen Server betreiben, folge der Anleitung [Einen Nakama-Server betreiben](../multiplayer/nakama-server.md). Willst du den eines anderen nutzen, frag den Betreiber nach Adresse und Schlüssel und trage sie hier ein.

Änderungen gelten, sobald du auf OK klickst: wkbai meldet sich mit den neuen Einstellungen neu an. Solange du über den Server eine Partie anbietest oder in einer mitspielst, gelten sie erst, wenn diese Partie vorbei ist.

![Die Seite „Online“](shot:options-online)

## Nakama-Server <!-- #nakama-server -->

Die Adresse des Servers, mit `https://` oder `http://` und dem Port, falls es nicht der übliche ist. Zum Beispiel:

- `https://games.example.org`: ein Server mit HTTPS am üblichen Port;
- `http://203.0.113.5:7350`: ein Server auf dem PC bei jemandem zu Hause (7350 ist der Port von Nakama);
- `http://127.0.0.1:7350`: ein Server auf diesem PC.

Leer (Standard): Die Spielersuche im Internet ist aus, und „Spiele suchen“ weist darauf hin. **Schlüssel des Nakama-Servers**, **Sein Name in der Spieleliste** und **Spiele über den Nakama-Server** sind ausgegraut, bis ein Server eingetragen ist.

wkbai meldet sich beim Start an und immer dann, wenn du diese Einstellungen änderst. Geht die Verbindung zum Server verloren, meldet es sich von selbst wieder an (es versucht es alle 15 Sekunden) und trägt die Partie, die du anbietest, dort wieder ein. Spieler, die über den Server verbunden waren, müssen erneut beitreten; direkt verbundene spielen weiter. Schlägt die Anmeldung fehl, zeigt „Spiele suchen“ unter der Überschrift des Servers den Grund; unter [Probleme](../multiplayer/nakama-server.md#problems) sind die Meldungen erklärt.

## Schlüssel des Nakama-Servers <!-- #nakama-server-key -->

Der Schlüssel des Servers (Nakamas `socket.server_key`), den du vom Betreiber bekommst. Gib ihn genau so ein. Leer: `defaultkey`, der Schlüssel, mit dem ein neuer Nakama-Server startet; ein nach der [Anleitung](../multiplayer/nakama-server.md#the-keys) eingerichteter Server hat seinen eigenen. Der Schlüssel sagt nur, welcher Server das ist; er ist kein Passwort, und alle Spieler dieses Servers haben denselben.

## Sein Name in der Spieleliste <!-- #its-name-in-the-game-list -->

Die Überschrift, unter der die Partien des Servers in „Spiele suchen“ stehen, und der Name des Servers in der Zeile [Anbieten über](../ui/frontend/multiplayer/host.md#offer-on) beim Host, bis zu 40 Zeichen. Nur du siehst ihn; wähle also einen beliebigen Namen, zum Beispiel den deiner Community. Leer: „Nakama“.

## Spiele über den Nakama-Server <!-- #games-through-the-nakama-server -->

Welchen Weg die Netzwerkdaten einer Partie nehmen, sobald du sie gefunden hast:

- **Wenn direkt nicht geht** (Standard): Die Computer verbinden sich direkt; klappt das nicht innerhalb von etwa neun Sekunden (manche Router sperren es), laufen die Daten der Partie stattdessen über den Nakama-Server.
- **Immer:** immer über den Server. Langsamer, funktioniert aber hinter jedem Router.
- **Nie:** nur direkt. Kommt keine direkte Verbindung zustande, scheitert der Beitritt.

Die Einstellung des Hosts spielt dafür keine Rolle: Es gilt die des Spielers, der beitritt. Vermittelte Partien laden ihren ganzen Datenverkehr auf den Server; der Betreiber bittet dich deshalb vielleicht, bei **Wenn direkt nicht geht** zu bleiben.

## STUN-Server (öffentliche Adresse) <!-- #stun-server-public-address -->

Ein Server, der deinem Computer seine öffentliche Internetadresse nennt, damit der andere Spieler ihn direkt erreichen kann: `host:port`. Leer: `stun.l.google.com:19302`. Gib `none` ein, um keinen zu nutzen. Er wird nur gefragt, wenn du eine Partie über den Nakama-Server anbietest oder ihr beitrittst.

Ein nach der [Anleitung](../multiplayer/nakama-server.md#6-start-it) eingerichteter Server kann einen eigenen STUN-Server betreiben: Trage dann seinen Namen mit Port 3478 ein, zum Beispiel `games.example.org:3478`. Ohne öffentliche Adresse klappen direkte Verbindungen zwischen zwei Heimnetzwerken selten, und die Partie läuft über den vermittelnden Server.

## Spiele im Lockstep anbieten <!-- #host-games-in-lockstep -->

Die Beschriftung lautet „Spiele im Lockstep anbieten (jeder Computer berechnet das Spiel)“. An (Standard): In den Partien, die du anbietest, berechnet jeder Computer das Spiel selbst aus den Befehlen, die du weitergibst, und du vergleichst dabei laufend die Spiele ([der Host](../mechanics/multiplayer.md#the-host)). Das braucht etwa ein Siebtel des Datenverkehrs. Aus: Das Spiel läuft nur auf deinem Computer und wird an die Gäste geschickt, wie in früheren Versionen von wkbai. Die Einstellung gilt für die Partien, die du anbietest; trittst du einer bei, entscheidet die Einstellung des Hosts.

## Mehrspielerspiele aufzeichnen, denen ich beitrete (Lockstep) <!-- #record-the-multiplayer-games-i-join-lockstep -->

An: Jede Lockstep-Partie, der du beitrittst, wird auf deinem Computer in `saved\Recordings` aufgezeichnet, auch wenn der Host nicht aufzeichnet. Aus (Standard): Du zeichnest nur auf, wenn der Host es tut ([Aufzeichnungen](../mechanics/saves-and-replays.md#recordings)). Eine Partie, der du später beitrittst, wird ab deinem Beitritt aufgezeichnet.

## Zuschauer-Relay <!-- #spectator-relay -->

Die Adresse des [Zuschauer-Relays](../multiplayer/spectator-relay.md), an das deine angebotenen Partien ihre Zuschauer schicken, wenn in der Lobby **Zuschauer: über das Relay** steht: `host` oder `host:port` (der Port des Relays ist 1235). Leer (Standard): keines, und Zuschauer können nur als deine Gäste zusehen.

## Schlüssel des Zuschauer-Relays <!-- #spectator-relay-key -->

Der Schlüssel, den du vom Betreiber des Relays bekommst, angezeigt als Sternchen. Leer: keiner, für ein Relay, das jeden Host annimmt. Ein Relay mit Schlüssel lehnt Hosts mit einem falschen ab; deine Lobby sagt es dir dann.

## Tipps <!-- #tips -->

- Die Einstellungen stehen in der Einstellungsdatei unter `matchmaking` (die des Relays unter `spectatorRelay` und `spectatorRelayKey`).
- Einen eigenen Nakama-Server betreiben: [Einen Nakama-Server betreiben](../multiplayer/nakama-server.md), Schritt für Schritt.

> wkbai: Das Online-Spiel des Originals lief über GameSpy, das es nicht mehr gibt. Dieses hier ist wkbais eigenes.
