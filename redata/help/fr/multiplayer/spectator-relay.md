---
title: Le relais des spectateurs
order: 62
parent: options
translation-of: 19e05ce0d9c1
---

# Le relais des spectateurs <!-- #the-spectator-relay -->

Un relais des spectateurs est un petit programme, `wkbai-relay`, qui transmet une partie à ses spectateurs. L'hôte envoie la partie une seule fois au relais ; celui-ci l'envoie à chaque spectateur, jusqu'à 200. La connexion et l'ordinateur de l'hôte n'ont pas plus de travail pour 200 spectateurs que pour un seul.

Le relais montre la partie **en retard** : de deux minutes au départ. Ainsi, un joueur ne peut pas ouvrir un second wkbai comme spectateur, ni demander à un ami qui regarde, pour savoir où se trouve l'ennemi en ce moment.

## Regarder par un relais <!-- #watching-through-a-relay -->

Dans le salon de l'hôte, quand **Autoriser les spectateurs** est activé, le bouton à côté de **au plus** choisit où les spectateurs regardent :

- **Spectateurs : comme invités** (au départ) : ils se connectent à l'hôte comme les invités, jusqu'à 12. Ils voient la partie en direct.
- **Spectateurs : par le relais** : ils regardent sur le relais indiqué dans [Options > En ligne](../options/online.md#spectator-relay) chez l'hôte, jusqu'à 200, et avec le retard fixé par **le délai**. Les invités de l'hôte ne peuvent alors pas regarder ; l'écran des places de l'hôte les envoie au relais.

Au début de la partie, l'ordinateur de l'hôte se connecte au relais et y met la partie. Si le relais est injoignable, la partie continue sans lui, et l'hôte réessaie toutes les 10 secondes. Si le relais est complet, l'hôte réessaie une minute plus tard ; si l'identifiant de partie demandé y est encore pris (une revanche sous le même identifiant pendant que la partie précédente finit d'écouler son délai), l'hôte réessaie quand celle-ci est terminée ; si le relais refuse la partie pour de bon (une clé du relais erronée), la discussion de l'hôte dit pourquoi et la partie continue sans spectateurs. Un relais absent ou qui refuse n'est signalé qu'une fois dans la discussion de l'hôte, et non à chaque essai (le journal les contient tous). La partie des joueurs n'attend jamais le relais, ni pour le trouver, ni pour prendre congé ; à la fin de la partie, l'hôte attend au plus 4 secondes un relais qui ne répond pas.

## Le délai <!-- #the-delay -->

**Délai : 120 s** (au départ) : le retard avec lequel les spectateurs voient la partie. Cliquez dessus pour passer par 0, 30, 60, 120, 180, 300 et 600 secondes. Avec 0, un spectateur voit la partie en direct, et le salon vous en avertit.

L'ordinateur de l'hôte retient la partie pendant tout ce temps avant d'envoyer quoi que ce soit au relais. Même celui qui fait tourner le relais ne voit donc jamais la partie en direct. Quand la partie se termine, ou que l'hôte la quitte pour le menu, il envoie les dernières minutes d'un coup, et le relais les retient pour le reste du délai : les spectateurs voient aussi la fin.

## Regarder <!-- #watching -->

Un spectateur peut regarder une partie sur un relais de trois façons :

- Dans **Multijoueur > Chercher des parties**, sélectionnez une partie en cours qui indique « (relais) » dans la colonne des joueurs, et cliquez sur **Regarder la partie**.
- Rejoignez l'hôte : l'écran des places montre **Regarder par le relais** au lieu de **Regarder la partie**.
- Saisissez `relay address/game id/host key`, c'est-à-dire l'adresse du relais, l'identifiant de la partie et la clé de l'hôte, dans **Adresse de l'hôte** (par exemple `relay.example.org/k7mq2xpa/3f9c0a5e71b2d4c86e10`) et cliquez sur **Regarder (relais)**, ou appuyez sur Entrée. La discussion de l'hôte montre la ligne complète dès que la partie est sur le relais (« pour la regarder, ... ») : transmettez-la telle quelle.

Si la partie a un mot de passe pour les spectateurs, saisissez-le d'abord dans **Mot de passe**. Si l'hôte envoie ses mods à ses invités (**Mods : l'hôte envoie les siens**), le relais les envoie aussi aux spectateurs, pour cette partie seulement, comme le fait l'hôte pour un invité. Un fichier dont le nom est celui que Windows donne à un périphérique (`CON`, `NUL`, `COM1.lua` et autres), ou que Windows ne peut pas créer, est laissé de côté, et une partie ne peut pas en apporter plus de 100000. Votre ordinateur charge la partie telle qu'elle était quelques minutes plus tôt et rattrape. Ensuite, elle se déroule au rythme du jeu, toujours avec le même retard. Les spectateurs voient toute la carte et les statistiques de tous les joueurs, comme les autres spectateurs. Ils n'écrivent qu'aux autres spectateurs du relais. Ils ne peuvent pas donner d'ordres : le relais ne transmet rien d'un spectateur à l'hôte.

Si le relais refuse un spectateur, l'ordinateur de celui-ci dit toujours pourquoi avant de s'arrêter : un mot de passe erroné, aucune partie de ce genre sur le relais (elle n'a peut-être pas encore commencé), l'hôte absent un instant, une autre version du jeu, plus de place pour les spectateurs, trop d'essais ou de connexions depuis une même adresse, ou une carte propre à l'hôte plus grande que ce que garde le relais (installez la carte, puis regardez de nouveau).

La partie d'un spectateur est sans cesse comparée à celle de l'hôte. Si elle vient à différer (« désynchronisé de l'hôte »), cliquez sur **Rejoindre à nouveau**.

Si la connexion de l'hôte au relais est coupée, le relais garde la partie pendant une minute et le jeu de l'hôte l'y remet de lui-même. Les spectateurs sont alors invités à se reconnecter (« the spectator relay lost the host for a moment », c'est-à-dire que le relais a perdu l'hôte un instant) : regardez de nouveau la partie de la même façon.

Un spectateur dont la connexion est trop lente pour suivre la partie est déconnecté, et on le lui dit (« your connection to the spectator relay was too slow for this game »).

Ce qu'un relais envoie est limité, pour qu'un relais défectueux ou malveillant ne puisse pas submerger un hôte ou un spectateur : son message d'accueil, le nom, l'hôte et la carte de la partie ainsi que les noms des joueurs sont coupés à 100 caractères (le nom d'un mod à 200), 1000 mods au plus sont acceptés, et ses lignes s'affichent d'abord par 300 d'un coup, puis à raison de 100 par seconde au plus. Une carte proposée avec un chemin démesurément long est laissée de côté.

## La clé de l'hôte <!-- #the-hosts-key -->

L'ordinateur de l'hôte crée une clé propre à chaque partie et s'en sert pour signer ses contrôles de la partie. Seul l'hôte possède cette clé : un relais ne peut donc pas montrer une autre partie à ses spectateurs, ni modifier celle-ci, sans que leurs ordinateurs le remarquent. Le relais ne décide jamais quelle clé est celle de l'hôte : l'ordinateur d'un spectateur l'apprend en dehors du relais, par « Chercher des parties », par l'écran des places de l'hôte ou par la dernière partie de l'adresse saisie (`/host key`).

Si l'ordinateur d'un spectateur constate que la partie n'est pas celle de l'hôte, il cesse de la montrer et le dit (« ce n'est pas la partie de l'hôte »). Si le relais cesse de transmettre les contrôles signés de l'hôte, il s'arrête aussi, au bout de 20 secondes environ. Saisie sans la partie `/host key`, l'adresse fonctionne quand même, mais la partie ne vaut alors que la confiance que l'on accorde au relais : la discussion le signale.

## Mots de passe <!-- #passwords -->

L'hôte a deux mots de passe dans l'écran Multijoueur :

- **Mot de passe** : ce que les joueurs doivent donner. Vide : tout le monde peut jouer.
- **Spectateurs** : ce que les spectateurs doivent donner (vide : le même que Mot de passe). Un invité qui donne celui-ci, et non celui des joueurs, ne peut que regarder : il n'obtient ni position dans le salon ni place dans une partie en cours. Cela vaut dans les deux modes.

Le relais ne reçoit jamais le mot de passe, seulement une valeur de contrôle qui en est tirée, et l'ordinateur d'un spectateur prouve qu'il connaît le mot de passe sans l'envoyer.

## Les paramètres de l'hôte <!-- #the-hosts-settings -->

Dans [Options > En ligne](../options/online.md#spectator-relay) :

- **Relais des spectateurs** : l'adresse du relais, avec `:port` si ce n'est pas 1235. Les spectateurs la reçoivent telle que vous l'écrivez : avec `localhost` ou une adresse de votre propre réseau (comme `192.168.1.5`), seuls des ordinateurs qui s'y trouvent peuvent regarder, et votre discussion vous le dit.
- **Clé du relais des spectateurs** : la clé que vous donne son gérant. Un relais sans clé accepte tous les hôtes.

## Faire tourner un relais <!-- #running-a-relay -->

`wkbai-relay` fonctionne sous Windows, Linux et macOS et n'a besoin d'aucun fichier du jeu. Sous Windows, il est livré avec wkbai ; pour Windows (x64, ARM), Linux (x86_64, arm64 ; Ubuntu 22.04, Debian 12 ou plus récent) et macOS (un seul programme pour les puces Apple et Intel, macOS 11 ou ultérieur), le GitHub de wkbai le compile à part, sous forme de téléchargement qui ne demande aucune autre installation (un .zip pour Windows, un .tar.gz pour Linux et macOS, chacun avec le relais et ses licences). Lancez-le ainsi :

```
wkbai-relay --port 1235 --key <a long random text>
```

ou mettez les paramètres dans `relay.json`, dans le dossier depuis lequel vous le lancez ou à côté du relais lui-même (il les trouve ainsi aussi quand il tourne comme service) :

```
{ "port": 1235, "key": "<a long random text>", "maxGames": 50,
  "maxSpectators": 1000, "maxSpectatorsPerGame": 200, "connectionsPerAddress": 4,
  "maxMapMB": 256, "maxModMB": 256, "maxGameMB": 256, "maxTotalMB": 4096,
  "snapshotAgeSeconds": 300, "hostReturnSeconds": 60, "logLinesPerMinute": 30 }
```

`maxMapMB` : la plus grande carte propre à l'hôte que le relais garde pour les spectateurs qui ne l'ont pas ; à un spectateur à qui il manque une carte plus grande, on demande de l'installer. `maxModMB` : la même chose pour les mods de l'hôte. `maxGameMB` : le maximum que le relais garde du déroulement d'une partie (une vraie partie demande quelques Mo par heure) ; une partie qui en envoie davantage prend fin sur le relais, et ses spectateurs apprennent pourquoi. `maxTotalMB` : le maximum que le relais garde pour toutes ses parties réunies, afin de tenir dans la mémoire de l'ordinateur : quand 7/8 sont utilisés, les nouvelles parties sont refusées (« Le relais est complet ») jusqu'à ce que certaines se terminent ; au-delà du maximum, une nouvelle carte ou de nouveaux mods ne sont pas gardés (on demande à leurs spectateurs de les installer), et la partie dont le déroulement occupe le plus de place prend fin.

`snapshotAgeSeconds` (`--snapshot-age`) : quand un spectateur arrive et que l'état de la partie gardé par le relais est plus vieux que cela, le relais en demande un tout frais à l'hôte, pour que le spectateur rattrape plus vite. `hostReturnSeconds` (`--host-return`) : combien de temps le relais garde une partie dont l'hôte a perdu la connexion, en attendant son retour ; ensuite, la partie prend fin.

`wkbai-relay --help` énumère ses options et tous les paramètres de `relay.json`, avec leurs limites et leurs valeurs par défaut ; il refuse une option qu'il ne connaît pas, un paramètre du mauvais type ou hors limites (4095 au plus pour les limites, 86400 au plus pour les secondes), et un fichier `--config`, ou un `relay.json` à côté de lui, qu'il ne peut pas lire, et il dit pourquoi. Ses premières lignes montrent de quel relais il s'agit (le commit dont il est issu) et tous les paramètres avec lesquels il tourne, pour que vous puissiez voir que `relay.json` a été lu ; `wkbai-relay --version` ne montre que la première. Un nom qu'il ne connaît pas dans `relay.json` est signalé et laissé de côté. Sous macOS, un relais téléchargé avec un navigateur peut être bloqué comme venant d'un développeur non identifié : `xattr -d com.apple.quarantine wkbai-relay` l'autorise à tourner.

Il lui faut le port UDP 1235 (ou le vôtre) ouvert. Ne donnez la clé qu'aux hôtes qui peuvent utiliser votre relais ; sans clé, n'importe qui peut y mettre des parties. Il écrit ce qui se passe dans sa console : les parties inscrites et terminées, les spectateurs qui arrivent et partent, les refus, les spectateurs dont la connexion est trop lente pour la partie (on le leur dit) et, une fois par minute, chaque partie avec la part de la mémoire du relais qu'elle occupe (à côté de `maxGameMB`). Ce que font les connexions d'une même adresse IP (refusées, en train de regarder, qui partent) est écrit à raison de `logLinesPerMinute` lignes par minute au plus, et autant encore pour ce que font les parties qu'il héberge pour cette adresse, afin que personne ne puisse remplir votre disque en se connectant sans arrêt ; le reste est compté dans une ligne par minute. Ctrl+C ou Ctrl+Pause l'arrête et, sous Windows, la fermeture de sa fenêtre aussi : il prévient d'abord les spectateurs que le relais s'arrête.

`wkbai-relay --new-key` affiche une bonne clé (32 lettres et chiffres au hasard) à copier dans `relay.json` ; une clé de moins de 16 caractères fonctionne, mais le relais avertit qu'elle peut être devinée. Mettez la clé dans `relay.json` plutôt que sur la ligne de commande : les autres utilisateurs de la machine peuvent voir la ligne de commande d'un programme, mais pas un fichier que vous seul pouvez lire.

### Comme service sous Linux <!-- #as-a-service-on-linux -->

Pour qu'il démarre avec le serveur et reparte s'il s'arrête, donnez-lui son propre utilisateur et une unité systemd, `/etc/systemd/system/wkbai-relay.service` (ici, le relais et son `relay.json` se trouvent dans `/opt/wkbai-relay`) :

```
[Unit]
Description=wkbai spectator relay
After=network-online.target
Wants=network-online.target

[Service]
ExecStart=/opt/wkbai-relay/wkbai-relay
User=wkbai-relay
Restart=on-failure

[Install]
WantedBy=multi-user.target
```

```
sudo useradd --system --no-create-home wkbai-relay
sudo chown wkbai-relay /opt/wkbai-relay/relay.json
sudo chmod 600 /opt/wkbai-relay/relay.json
sudo systemctl enable --now wkbai-relay
journalctl -u wkbai-relay -f
```

Il trouve `relay.json` à côté de lui. `systemctl stop` prévient les spectateurs que le relais s'arrête, puis l'arrête en quelques secondes ; `journalctl -u wkbai-relay -f` suit ce qu'il écrit. Avec son propre utilisateur, il ne peut pas ouvrir un port inférieur à 1024 ; pour cela, ajoutez `AmbientCapabilities=CAP_NET_BIND_SERVICE` sous `[Service]`.

Le relais demande des tampons réseau de 4 Mo, pour que les envois groupés à de nombreux spectateurs ne se perdent pas ; Linux accorde au plus `net.core.rmem_max` et `net.core.wmem_max` (souvent 208 ko), et le relais le signale à son démarrage. Pour l'autoriser, mettez `net.core.rmem_max = 4194304` et `net.core.wmem_max = 4194304` dans `/etc/sysctl.d/90-wkbai-relay.conf` et lancez `sudo sysctl --system`.

> wkbai : le relais des spectateurs est propre à wkbai.
