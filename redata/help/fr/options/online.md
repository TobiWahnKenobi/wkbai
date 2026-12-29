---
title: En ligne
order: 60
translation-of: f817e56c6665
---

# En ligne <!-- #online -->

La recherche de parties en ligne : un serveur où les parties hébergées sont visibles de tous, pour que des joueurs hors de votre réseau local puissent les trouver et les rejoindre dans [Multijoueur > Chercher des parties](../ui/frontend/multiplayer/index.md#find-games). wkbai se sert d'un serveur Nakama (un logiciel libre de Heroic Labs), que tout le monde peut faire tourner ; aucun serveur officiel n'est prévu d'avance. Les parties de votre réseau local se trouvent sans rien de tout cela.

Pour faire tourner un serveur vous-même, suivez [Héberger un serveur Nakama](../multiplayer/nakama-server.md). Pour utiliser celui de quelqu'un d'autre, demandez-lui son adresse et sa clé et saisissez-les ici.

Les changements prennent effet quand vous cliquez sur OK : wkbai se reconnecte avec les nouveaux paramètres. Si vous hébergez ou rejoignez une partie par le serveur, ils prennent effet une fois cette partie terminée.

![La page En ligne](shot:options-online)

## Serveur Nakama <!-- #nakama-server -->

L'adresse du serveur, avec `https://` ou `http://`, et le port si ce n'est pas le port habituel. Par exemple :

- `https://games.example.org` : un serveur en HTTPS sur le port habituel ;
- `http://203.0.113.5:7350` : un serveur sur le PC de quelqu'un, chez lui (7350 est le port propre à Nakama) ;
- `http://127.0.0.1:7350` : un serveur sur ce PC.

Vide (par défaut) : la recherche de parties en ligne est désactivée, et « Chercher des parties » l'indique. **Clé du serveur Nakama**, **Son nom dans la liste des parties** et **Parties par le serveur Nakama** sont grisés tant qu'il n'y a pas de serveur.

wkbai se connecte au démarrage et quand vous changez ces paramètres. Si la connexion au serveur est perdue, il se reconnecte de lui-même (il essaie toutes les 15 secondes) et y inscrit de nouveau la partie que vous hébergez. Les joueurs qui étaient connectés par le serveur doivent rejoindre à nouveau la partie ; ceux qui sont connectés directement continuent de jouer. Si la connexion échoue, « Chercher des parties » en donne la raison sous le titre du serveur ; [Problèmes](../multiplayer/nakama-server.md#problems) explique les messages.

## Clé du serveur Nakama <!-- #nakama-server-key -->

La clé du serveur (`socket.server_key` chez Nakama), que son propriétaire vous donne. Saisissez-la exactement. Vide : `defaultkey`, la clé avec laquelle démarre un serveur Nakama neuf ; un serveur installé comme le montre le [guide](../multiplayer/nakama-server.md#the-keys) a la sienne. La clé dit seulement de quel serveur il s'agit ; ce n'est pas un mot de passe, et tous les joueurs de ce serveur ont la même.

## Son nom dans la liste des parties <!-- #its-name-in-the-game-list -->

Le titre sous lequel les parties du serveur apparaissent dans « Chercher des parties », et le nom du serveur dans la ligne [Proposer sur](../ui/frontend/multiplayer/host.md#offer-on) de l'hôte, 40 caractères au plus. Vous seul le voyez : choisissez donc le nom que vous voulez, par exemple celui de votre communauté. Vide : « Nakama ».

## Parties par le serveur Nakama <!-- #games-through-the-nakama-server -->

Le chemin que prend le trafic réseau d'une partie une fois que vous l'avez trouvée :

- **Si la connexion directe échoue** (par défaut) : les ordinateurs se connectent directement ; si cela ne marche pas en neuf secondes environ (certains routeurs l'empêchent), le trafic de la partie passe par le serveur Nakama.
- **Toujours :** toujours par le serveur. Plus lent, mais fonctionne derrière n'importe quel routeur.
- **Jamais :** directement seulement. Si aucune connexion directe ne s'établit, vous ne pouvez pas rejoindre la partie.

Le réglage de l'hôte n'y change rien : c'est celui du joueur qui rejoint la partie qui décide. Les parties relayées font passer tout leur trafic par le serveur ; son propriétaire peut donc vous demander de rester sur **Si la connexion directe échoue**.

## Serveur STUN (adresse publique) <!-- #stun-server-public-address -->

Un serveur qui indique à votre ordinateur son adresse internet publique, pour que l'autre joueur puisse le joindre directement : `host:port`. Vide : `stun.l.google.com:19302`. Saisissez `none` pour n'en utiliser aucun. Il n'est interrogé que lorsque vous hébergez ou rejoignez une partie par le serveur Nakama.

Un serveur installé avec le [guide](../multiplayer/nakama-server.md#6-start-it) peut faire tourner son propre serveur STUN : saisissez alors son nom avec le port 3478, par exemple `games.example.org:3478`. Sans adresse publique, les connexions directes entre deux réseaux domestiques aboutissent rarement, et la partie passe par le relais.

## Héberger en lockstep <!-- #host-games-in-lockstep -->

L'intitulé exact est « Héberger en lockstep (chaque ordinateur calcule la partie) ». Activé (par défaut) : dans les parties que vous hébergez, chaque ordinateur calcule la partie à partir des ordres que vous transmettez, et vous comparez les parties au fur et à mesure ([l'hôte](../mechanics/multiplayer.md#the-host)). Cela demande environ sept fois moins de trafic. Désactivé : la partie n'est calculée que sur votre ordinateur, puis envoyée aux invités, comme le faisaient les versions précédentes de wkbai. Ce réglage vaut pour les parties que vous hébergez ; quand vous rejoignez une partie, c'est celui de l'hôte qui décide.

## Enregistrer les parties multijoueurs que je rejoins (lockstep) <!-- #record-the-multiplayer-games-i-join-lockstep -->

Activé : chaque partie en lockstep que vous rejoignez est enregistrée sur votre ordinateur, dans `saved\Recordings`, même si l'hôte n'enregistre pas. Désactivé (par défaut) : vous n'enregistrez que si l'hôte le fait ([enregistrements](../mechanics/saves-and-replays.md#recordings)). Une partie rejointe en cours de route est enregistrée à partir du moment où vous êtes arrivé.

## Relais des spectateurs <!-- #spectator-relay -->

L'adresse du [relais des spectateurs](../multiplayer/spectator-relay.md) vers lequel vos parties hébergées envoient leurs spectateurs, quand le salon indique **Spectateurs : par le relais** : `host` ou `host:port` (le port propre au relais est 1235). Vide (par défaut) : aucun, et les spectateurs ne peuvent regarder que comme vos invités.

## Clé du relais des spectateurs <!-- #spectator-relay-key -->

La clé que vous donne le gérant du relais, affichée sous forme d'étoiles. Vide : aucune, pour un relais qui accepte tous les hôtes. Un relais qui a une clé refuse les hôtes dont la clé est fausse ; votre salon l'indique alors.

## Conseils <!-- #tips -->

- Ces paramètres sont conservés dans le fichier de paramètres sous `matchmaking` (ceux du relais sous `spectatorRelay` et `spectatorRelayKey`).
- Pour faire tourner votre propre serveur Nakama : [Héberger un serveur Nakama](../multiplayer/nakama-server.md), étape par étape.

> wkbai : le jeu en ligne de l'original passait par GameSpy, qui n'existe plus. Celui-ci est propre à wkbai.
