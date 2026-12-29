---
title: Héberger un serveur Nakama
order: 61
parent: options
translation-of: f07ced25494c
---

# Héberger un serveur Nakama <!-- #hosting-a-nakama-server -->

Ce guide vous montre, étape par étape, comment faire tourner votre propre serveur de liste de parties pour le jeu en ligne de wkbai. Vous n'en avez besoin que si des joueurs extérieurs à votre réseau local doivent trouver les parties des uns et des autres dans [Chercher des parties](../ui/frontend/multiplayer/index.md#find-games). Les parties de votre réseau local se trouvent sans aucun serveur.

wkbai n'a pas de serveur officiel intégré. N'importe qui peut en faire tourner un, pour soi, pour ses amis ou pour toute une communauté. Chaque joueur en indique ensuite l'adresse dans la page [Options en ligne](../options/online.md).

## Ce que fait le serveur <!-- #what-the-server-does -->

wkbai utilise Nakama, un serveur de jeu de Heroic Labs. Nakama est un logiciel libre sous licence Apache-2.0. Il n'est pas livré avec wkbai : vous le téléchargez auprès de Heroic Labs en suivant ce guide.

Le serveur a trois tâches :

- **L'identification :** chaque wkbai s'identifie avec un identifiant aléatoire qu'il crée la première fois (conservé dans `matchmaking.json`, dans votre dossier personnel, `%APPDATA%\wkbai`). Nakama lui ouvre un compte. Il n'y a ni inscription ni mot de passe.
- **La liste des parties :** le joueur qui héberge une partie écrit son annonce sur le serveur (nom, carte, joueurs, verrou, mods, version et adresses réseau) et la récrit toutes les 20 secondes. « Chercher des parties » laisse de côté une annonce qui n'a pas été récrite depuis 60 secondes, car son hôte n'est plus là.
- **La rencontre et le relais :** quand vous rejoignez une partie, les deux ordinateurs échangent d'abord leurs adresses par le serveur et essaient de se connecter directement. S'ils n'y parviennent pas en 9 secondes environ, les échanges de la partie passent par le serveur (le relais).

wkbai n'a besoin de rien de particulier sur le serveur : ni module, ni scripts, ni classements, seulement Nakama avec quelques réglages. Le code source de wkbai en contient une configuration toute prête, le dossier `server`. Ce guide s'en sert. Le fichier `SOURCE.txt`, à côté de `wkbai.exe`, dit où obtenir le code source de wkbai.

## Choisir où l'installer <!-- #choose-where-it-runs -->

| | Un serveur loué (VPS) | Votre propre PC |
|---|---|---|
| Convient pour | un serveur très fréquenté, toujours allumé | un essai, quelques amis, une soirée jeu en réseau par Internet |
| Coût | un petit abonnement mensuel (1 processeur et 1 à 2 Go de mémoire suffisent largement) | rien, mais votre PC doit être allumé |
| Adresse | un nom de domaine, avec HTTPS | votre adresse Internet et un port, sans HTTPS |
| Il faut | un serveur Linux et un nom de domaine | Docker Desktop, et un port ouvert sur votre routeur |

Si vous voulez seulement voir comment cela marche, commencez par [votre propre PC](#way-b-on-your-own-windows-pc). Pour un serveur sur lequel d'autres comptent, prenez [un serveur loué](#way-a-on-a-rented-server).

## Méthode A : sur un serveur loué <!-- #way-a-on-a-rented-server -->

On installe ici Nakama, sa base de données (PostgreSQL), Caddy (un serveur web qui obtient un certificat HTTPS gratuit auprès de Let's Encrypt) et, si vous le voulez, un serveur STUN. Tout cela tourne dans Docker.

### 1. Louer un serveur et un nom <!-- #1-rent-a-server-and-a-name -->

1. Louez un petit serveur Linux chez l'hébergeur de votre choix. Ces étapes supposent Ubuntu 24.04 LTS (64 bits). Notez son adresse IP publique.
2. Procurez-vous un nom de domaine, ou un sous-domaine de celui que vous avez, par exemple `games.example.org`.
3. Dans les paramètres DNS de votre domaine, ajoutez pour ce nom un **enregistrement A** qui pointe vers l'adresse IP du serveur (et un enregistrement AAAA si le serveur a une adresse IPv6). Il faut parfois un certain temps pour que le nom fonctionne partout.

### 2. Installer Docker <!-- #2-install-docker -->

Connectez-vous au serveur en SSH et lancez le script d'installation de Docker, comme le montre la documentation de Docker :

```sh
curl -fsSL https://get.docker.com -o get-docker.sh
sudo sh get-docker.sh
```

Vérifiez que cela fonctionne :

```sh
sudo docker run hello-world
```

Docker affiche un court message d'accueil. Le script installe aussi Docker Compose (`docker compose`). Dans les étapes qui suivent, mettez `sudo` devant `docker`, sauf si vous avez ajouté votre utilisateur au groupe `docker`.

### 3. Ouvrir le pare-feu <!-- #3-open-the-firewall -->

Ces ports du serveur doivent être ouverts sur Internet :

| Port | Usage |
|---|---|
| TCP 22 | SSH, pour que vous puissiez toujours vous connecter |
| TCP 80 | Caddy, pour obtenir et renouveler le certificat |
| TCP 443 | HTTPS : l'identification de wkbai, la liste des parties et la connexion en temps réel |
| UDP 3478 | le serveur STUN, si vous l'utilisez (étape 6) |

Avec le pare-feu d'Ubuntu :

```sh
sudo ufw allow 22/tcp
sudo ufw allow 80/tcp
sudo ufw allow 443/tcp
sudo ufw allow 3478/udp
sudo ufw enable
```

Beaucoup d'hébergeurs ont aussi un pare-feu dans leur panneau de gestion web. Ouvrez-y les mêmes ports.

N'ouvrez jamais 7350, 7351 ni 5432 sur ce serveur : les ports de Nakama et la base de données restent à l'intérieur, et seul Caddy parle à Internet. Voir [Les ports](#the-ports).

### 4. Récupérer le dossier server <!-- #4-get-the-server-folder -->

Copiez sur le serveur le dossier `server` du code source de wkbai, par exemple avec `git` :

```sh
git clone <the address of wkbai's source>
cd wkbai/server
```

Ou copiez le dossier avec n'importe quel outil de transfert de fichiers (SFTP, `scp`) et entrez-y avec `cd`. Il contient :

- `docker-compose.yml` : les quatre programmes et la façon dont ils démarrent ;
- `nakama.yml` : les réglages de Nakama pour wkbai ;
- `Caddyfile` : HTTPS pour votre domaine ;
- `make_env.py` : écrit vos clés ;
- `README.md` : la même installation, en bref.

### 5. Créer vos clés <!-- #5-make-your-keys -->

```sh
python3 make_env.py games.example.org
```

Mettez votre propre nom de domaine. La commande écrit à côté un fichier `.env` avec votre domaine et de nouvelles clés aléatoires pour tout ce qui a une valeur par défaut dans Nakama (voir [Les clés](#the-keys)). Elle affiche ce que les joueurs doivent saisir :

```
Players set, on the Options page (Online):
  Nakama server:      https://games.example.org
  Nakama server key:  wkbai-...
```

Gardez `.env` en lieu sûr et faites-en une copie ailleurs. Si vous le perdez et créez de nouvelles clés, chaque joueur devra saisir la nouvelle clé du serveur. `make_env.py` n'écrase jamais un `.env` existant.

### 6. Démarrer <!-- #6-start-it -->

```sh
docker compose up -d
docker compose --profile stun up -d
```

La première ligne démarre Nakama, PostgreSQL et Caddy. La seconde démarre en plus le serveur STUN (coturn, STUN seulement). Il est facultatif mais recommandé : il indique aux joueurs leur adresse publique, dont la plupart des connexions directes entre réseaux domestiques ont besoin. Si vous n'en avez pas, les joueurs utilisent un serveur public.

Regardez Nakama démarrer :

```sh
docker compose logs -f nakama
```

Il est prêt quand le journal affiche `Startup done`. Ctrl+C arrête l'affichage ; le serveur continue de tourner. Après un redémarrage du serveur, les conteneurs repartent d'eux-mêmes.

### 7. Vérifier depuis l'extérieur <!-- #7-check-it-from-outside -->

Depuis n'importe quel ordinateur :

```sh
curl https://games.example.org/healthcheck
```

La réponse est `{}`. Vous pouvez aussi ouvrir cette adresse dans un navigateur. En cas d'échec, voir [Problèmes](#problems).

### 8. Prévenir les joueurs <!-- #8-tell-the-players -->

Donnez à vos joueurs les deux lignes affichées par `make_env.py`, et l'adresse STUN si vous avez démarré ce serveur (`games.example.org:3478`). La clé du serveur figure dans les paramètres de chaque joueur, elle n'est donc pas secrète : vous pouvez la publier avec l'adresse. Passez ensuite à [la configuration de wkbai](#set-up-wkbai).

## Méthode B : sur votre propre PC Windows <!-- #way-b-on-your-own-windows-pc -->

Nakama et sa base de données tournent ici dans Docker Desktop, sur votre PC. Vous jouez sur ce même PC, comme d'habitude.

### 1. Installer Docker Desktop <!-- #1-install-docker-desktop -->

1. Téléchargez Docker Desktop pour Windows sur docker.com et installez-le. Il utilise WSL 2 ; laissez l'installateur l'activer s'il le demande, et redémarrez quand il le demande.
2. Lancez Docker Desktop et attendez qu'il indique que le moteur tourne.
3. Ouvrez PowerShell et vérifiez :

   ```
   docker run hello-world
   ```

### 2. Créer un dossier avec les fichiers <!-- #2-make-a-folder-with-the-files -->

1. Copiez le dossier `server` du code source de wkbai dans un dossier à vous, par exemple `C:\nakama`. Vous avez besoin de `nakama.yml` et de `make_env.py`.
2. Créez les clés. N'importe quel nom contenant un point convient ici ; l'installation à domicile ne s'en sert pas, et vous pouvez ignorer la ligne `https://` affichée :

   ```
   cd C:\nakama
   python make_env.py home.example
   ```

   Il faut Python (de python.org ou du Microsoft Store). Sans Python, écrivez vous-même le fichier `.env` dans le Bloc-notes, avec les mêmes noms que dans [Les clés](#the-keys) et, pour chacun, une longue valeur au hasard, faite uniquement de lettres, de chiffres, de `-` et de `_` :

   ```
   POSTGRES_PASSWORD=...
   SERVER_KEY=...
   SESSION_KEY=...
   REFRESH_KEY=...
   CONSOLE_USER=admin
   CONSOLE_PASSWORD=...
   CONSOLE_SIGNING_KEY=...
   HTTP_KEY=...
   ```

3. Dans le même dossier, créez un fichier `docker-compose.home.yml` avec le texte suivant. C'est la configuration du dossier `server` sans Caddy ni STUN, avec le port de Nakama ouvert sur votre PC :

   ```yaml
   # Nakama for wkbai on a home PC (no HTTPS): docker compose -f docker-compose.home.yml up -d
   services:
     postgres:
       image: postgres:16-alpine
       restart: unless-stopped
       environment:
         POSTGRES_DB: nakama
         POSTGRES_PASSWORD: ${POSTGRES_PASSWORD:?run make_env.py first}
       volumes:
         - postgres:/var/lib/postgresql/data
       healthcheck:
         test: ["CMD", "pg_isready", "-U", "postgres", "-d", "nakama"]
         interval: 5s
         timeout: 5s
         retries: 10

     nakama:
       image: heroiclabs/nakama:3.41.0
       restart: unless-stopped
       depends_on:
         postgres:
           condition: service_healthy
       entrypoint:
         - /bin/sh
         - -ec
         - >
           /nakama/nakama migrate up --database.address "postgres:${POSTGRES_PASSWORD}@postgres:5432/nakama" &&
           exec /nakama/nakama --config /nakama/data/wkbai.yml
           --database.address "postgres:${POSTGRES_PASSWORD}@postgres:5432/nakama"
           --socket.server_key "${SERVER_KEY:?}"
           --session.encryption_key "${SESSION_KEY:?}"
           --session.refresh_encryption_key "${REFRESH_KEY:?}"
           --console.username "${CONSOLE_USER:?}"
           --console.password "${CONSOLE_PASSWORD:?}"
           --console.signing_key "${CONSOLE_SIGNING_KEY:?}"
           --runtime.http_key "${HTTP_KEY:?}"
       volumes:
         - ./nakama.yml:/nakama/data/wkbai.yml:ro
       ports:
         - "7350:7350"            # wkbai's port
         - "127.0.0.1:7351:7351"  # the console, this PC only
       healthcheck:
         test: ["CMD", "/nakama/nakama", "healthcheck"]
         interval: 10s
         timeout: 5s
         retries: 5

   volumes:
     postgres:
   ```

   Le fichier d'exemple de Heroic Labs ouvre le port de la base de données et la console à tout votre réseau ; celui-ci ne le fait pas.

### 3. Démarrer <!-- #3-start-it -->

```
cd C:\nakama
docker compose -f docker-compose.home.yml up -d
docker compose -f docker-compose.home.yml logs -f nakama
```

Attendez `Startup done`, puis appuyez sur Ctrl+C. Ouvrez `http://127.0.0.1:7350/healthcheck` dans votre navigateur : la page affiche `{}`.

Si le journal dit que Nakama ne peut pas lire son fichier de configuration, écrivez le chemin complet du fichier dans la ligne `volumes`, à la manière du guide Docker de Heroic Labs pour Windows, par exemple `/c/nakama/nakama.yml:/nakama/data/wkbai.yml:ro`.

### 4. Laisser entrer vos amis <!-- #4-let-your-friends-in -->

Sur votre propre PC, wkbai atteint le serveur à l'adresse `http://127.0.0.1:7350`. Les joueurs qui sont ailleurs doivent pouvoir passer votre routeur :

1. Dans les paramètres de votre routeur, redirigez le **port TCP 7350** vers l'adresse locale de votre PC (par exemple `192.168.1.20`). Cherchez « redirection de ports » (port forwarding) dans le manuel de votre routeur.
2. Autorisez TCP 7350 en entrée dans le pare-feu Windows Defender s'il le demande, ou ajoutez-y une règle de trafic entrant.
3. Trouvez votre adresse Internet publique (n'importe quel site « quelle est mon adresse IP » la montre). Vos amis saisissent `http://<that address>:7350` dans **Serveur Nakama**, avec votre adresse publique à la place de ce qui est entre chevrons.
4. La plupart des connexions domestiques changent d'adresse publique de temps en temps. Un nom DNS dynamique gratuit pointe toujours vers la bonne.

Ne redirigez que 7350. Ne redirigez jamais 7351 (la console).

Cette méthode n'offre pas HTTPS : le jeton d'identification circule en clair sur Internet. Entre amis, cela convient ; pour un serveur public, prenez [un serveur loué](#way-a-on-a-rented-server).

Certains fournisseurs d'accès partagent une même adresse publique entre de nombreux clients (carrier-grade NAT). La redirection de ports ne peut alors pas fonctionner : si l'adresse que votre routeur affiche pour lui-même n'est pas celle que montrent les sites web, vous êtes dans ce cas. Prenez plutôt un serveur loué.

## Configurer wkbai <!-- #set-up-wkbai -->

Chaque joueur, le propriétaire du serveur compris, fait ceci une fois :

1. Ouvrez les **Options** et allez à la page **En ligne**.
2. **Serveur Nakama :** l'adresse, par exemple `https://games.example.org` (serveur loué), `http://203.0.113.5:7350` (le PC de quelqu'un) ou `http://127.0.0.1:7350` (le serveur est sur ce PC). Toujours avec `https://` ou `http://` ; avec le port si ce n'est pas le port habituel.
3. **Clé du serveur Nakama :** la valeur `SERVER_KEY` du fichier `.env` du serveur.
4. **Son nom dans la liste des parties :** un nom de votre choix, 40 caractères au plus, qui sert de titre aux parties de ce serveur dans « Chercher des parties », par exemple le nom de votre communauté. Vide : « Nakama ».
5. **Parties par le serveur Nakama :** laissez **Si la connexion directe échoue**.
6. **Serveur STUN (adresse publique) :** `games.example.org:3478` si le serveur fait tourner le serveur STUN ; sinon, laissez le champ vide.
7. Cliquez sur **OK**. wkbai s'identifie aussitôt.

La page [En ligne](../options/online.md) explique chacun de ces paramètres. Ils sont conservés dans `wkconfig.json`, sous cette forme :

```json
"matchmaking": {
  "nakama": { "server": "https://games.example.org", "serverKey": "wkbai-...", "title": "Example League", "relay": "auto" },
  "stun": "games.example.org:3478"
}
```

## Vérifier que tout fonctionne <!-- #check-that-it-works -->

1. Ouvrez **Multijoueur**, puis l'onglet **Chercher des parties**. Sous les parties du réseau local se trouve un titre au nom de votre serveur. Pendant que wkbai s'identifie, il indique « (connexion) ». Quand il est prêt et que personne n'héberge, il indique « (aucune partie trouvée) ». S'il indique « (échec : ...) », voir [Problèmes](#problems).
2. Hébergez une partie : choisissez une carte dans l'onglet **Nouvelle partie** et cliquez sur **Créer**. Dans le salon de l'hôte, cochez votre serveur dans la rangée [Proposer sur](../ui/frontend/multiplayer/host.md#offer-on). Un serveur qui n'est pas prêt y est grisé et indique son état ; laissez la souris dessus pour lire pourquoi.
3. Sur un autre ordinateur (avec les mêmes paramètres), la partie apparaît sous le titre de votre serveur en quelques secondes. Votre propre partie n'apparaît jamais dans votre propre liste.
4. Rejoignez-la. Le premier essai est une connexion directe ; si elle ne s'établit pas en 9 secondes environ, wkbai passe de lui-même au relais.

wkbai s'identifie à son lancement et chaque fois que vous changez un paramètre de la page En ligne et cliquez sur OK. Après une identification manquée, par exemple parce que le serveur ne tournait pas encore, il réessaie toutes les 15 secondes environ tant que « Chercher des parties » est ouvert ou que vous proposez une partie sur ce serveur. Après une connexion perdue, il réessaie de lui-même, où que vous soyez dans wkbai, jusqu'à ce que le serveur réponde.

wkbai écrit aussi ce qui se passe dans sa sortie console, en lignes qui commencent par `Matchmaking: Nakama` (par exemple `signed in at ...` ou `sign-in failed: ...`).

## Problèmes <!-- #problems -->

| Ce que montre « Chercher des parties » | Ce que cela signifie | Que faire |
|---|---|---|
| (désactivé : aucun serveur défini ...) | Le champ **Serveur Nakama** est vide. | Saisissez l'adresse et cliquez sur OK. |
| (échec : pas de réponse de ...) | wkbai n'arrive pas du tout à joindre l'adresse. | Vérifiez l'adresse, `http` ou `https`, et le port. Le serveur tourne-t-il (`docker compose ps`) ? Le port est-il ouvert dans le pare-feu, dans le panneau de l'hébergeur ou sur le routeur ? `/healthcheck` répond-il dans un navigateur ? |
| (échec : le serveur a refusé l'identification (...)) | Le serveur a répondu, mais n'a pas accepté la clé. | Saisissez exactement la valeur `SERVER_KEY` du serveur, sans espaces. Un champ vide équivaut à `defaultkey`, qu'un serveur installé de cette façon n'accepte pas. |
| (échec : la réponse du serveur à l'identification n'a pas été comprise) | Autre chose que Nakama a répondu à cette adresse, par exemple une page web. | Vérifiez l'adresse ; si vous avez votre propre proxy inverse, vérifiez qu'il transmet tout au port 7350 de Nakama. |
| (échec : la connexion en temps réel : ...) | L'identification a réussi, mais pas la connexion en temps réel (un WebSocket sur `/ws`). | Un proxy inverse ou un pare-feu bloque les WebSockets. Le Caddy du dossier `server` les laisse passer. |
| (échec : la connexion au serveur a été perdue) | Le serveur s'est arrêté ou le réseau a été coupé. | Attendez : wkbai s'identifie de nouveau de lui-même, avec un essai toutes les 15 secondes, et y remet la partie que vous hébergez. Si cela dure, vérifiez le serveur. |
| Des parties apparaissent, puis disparaissent | L'hôte s'est arrêté ou a perdu sa connexion au serveur : les annonces non récrites depuis 60 secondes sont laissées de côté. C'est l'horloge du serveur qui compte ; une horloge déréglée sur le PC d'un joueur n'a donc pas d'importance. | Demandez à l'hôte. S'il propose toujours la partie, elle réapparaît dès que son wkbai s'est de nouveau identifié. |
| L'entrée dans une partie échoue toujours après un moment | Pas de connexion directe, et le relais est désactivé ou ne répond pas. | Réglez **Parties par le serveur Nakama** sur **Si la connexion directe échoue** ou **Toujours** sur le PC qui rejoint. |
| Une partie est grisée, « autre version » | L'hôte utilise une autre version de wkbai. | Les deux joueurs ont besoin de la même version. |

On entre plus vite dans une partie, et le serveur a moins à transporter, quand la connexion directe fonctionne. Ce qui aide :

- un serveur STUN (le vôtre ou le serveur public par défaut), pour que chaque côté apprenne son adresse publique ;
- sur le routeur de l'hôte, la redirection du port UDP 1234, celui du jeu ([hostPort](../options/config-file.md#hostport)), vers le PC de l'hôte. Ce n'est pas obligatoire : avec la plupart des routeurs, wkbai ouvre lui-même le passage.

## Les ports <!-- #the-ports -->

| Port | Programme | Ouvert sur Internet ? |
|---|---|---|
| TCP 7350 | Nakama : identification, liste des parties et connexion en temps réel (HTTP et WebSocket). Le seul port de Nakama que wkbai utilise. | PC à domicile : oui, redirigez-le. Serveur loué : non, Caddy y transmet les échanges. |
| TCP 443, TCP 80 | Caddy : HTTPS devant 7350, et le certificat | Serveur loué : oui |
| UDP 3478 | le serveur STUN (coturn) | oui, si vous l'utilisez |
| TCP 7351 | la console de Nakama | jamais |
| TCP 7349 | l'API gRPC de Nakama (wkbai ne s'en sert pas) | non ; le dossier `server` ne le publie pas |
| TCP 5432 | la base de données | jamais |

## Les clés <!-- #the-keys -->

Un nouveau serveur Nakama démarre avec des clés par défaut connues de tous. Le guide de configuration de Heroic Labs demande de les changer avant la mise en service. `make_env.py` écrit pour chacune une nouvelle valeur aléatoire dans `.env`, et `docker-compose.yml` les transmet à Nakama :

| Dans `.env` | Réglage de Nakama | Par défaut | Ce que c'est |
|---|---|---|---|
| `SERVER_KEY` | `socket.server_key` | `defaultkey` | La clé que chaque client envoie pour s'identifier. Les joueurs la saisissent dans **Clé du serveur Nakama**. Pas secrète. |
| `SESSION_KEY` | `session.encryption_key` | `defaultencryptionkey` | Signe les jetons de session des joueurs. Secrète. |
| `REFRESH_KEY` | `session.refresh_encryption_key` | `defaultrefreshencryptionkey` | Signe les jetons de renouvellement. Secrète. |
| `CONSOLE_USER`, `CONSOLE_PASSWORD` | `console.username`, `console.password` | `admin`, `password` | Votre identifiant et votre mot de passe pour la console. Secrets. |
| `CONSOLE_SIGNING_KEY` | `console.signing_key` | | Signe les connexions à la console. Secrète. |
| `HTTP_KEY` | `runtime.http_key` | `defaulthttpkey` | Pour les appels de serveur à serveur ; wkbai ne s'en sert pas, mais elle ne doit pas garder sa valeur par défaut. Secrète. |
| `POSTGRES_PASSWORD` | le mot de passe de la base de données | | Seul Nakama l'utilise. Secret. |

Changer plus tard une clé secrète est sans conséquence : les joueurs s'identifient simplement de nouveau. Si vous changez `SERVER_KEY`, chaque joueur doit saisir la nouvelle.

## Les réglages de nakama.yml <!-- #the-settings-in-nakamayml -->

Le fichier `nakama.yml` du dossier `server` change pour wkbai quelques valeurs par défaut de Nakama. Gardez-les :

- **`session.token_expiry_sec: 3600` :** une session dure une heure ; wkbai s'identifie de nouveau avant la fin.
- **`socket.max_message_size_bytes: 8192` :** une partie relayée envoie des messages d'environ 3,3 Ko. La limite par défaut de Nakama est de 4096 octets.
- **`socket.outgoing_queue_size: 256` :** combien de messages peuvent attendre un joueur lent avant que Nakama le déconnecte. Une partie relayée envoie beaucoup de données à son démarrage. wkbai lui-même n'a jamais plus de 32 de ses messages de jeu en route vers un joueur et attend qu'ils soient arrivés ; un invité dont la ligne est lente n'est donc pas déconnecté, il met seulement plus longtemps à entrer.

## HTTPS <!-- #https -->

wkbai accepte les adresses `https://`. Il utilise alors aussi, de lui-même, un WebSocket chiffré (`wss://`) pour la connexion en temps réel ; il n'y a rien d'autre à régler. Il se sert du HTTPS de Windows : le certificat doit donc être de ceux auxquels Windows fait confiance, comme ceux de Let's Encrypt. Un certificat auto-signé est refusé.

- Le Caddy du dossier `server` s'occupe de tout cela.
- Avec votre propre proxy inverse (nginx, Apache, Traefik), transmettez tout au port 7350 de Nakama, y compris le passage au WebSocket sur `/ws`.
- Nakama peut aussi assurer lui-même le HTTPS (`socket.ssl_certificate` et `socket.ssl_private_key`), mais le guide de configuration de Heroic Labs dit que ce n'est pas recommandé en production.

## La console <!-- #the-console -->

Nakama a une console web où vous voyez les comptes et les annonces enregistrées, et où vous pouvez bannir un compte. Elle n'est accessible que sur le serveur lui-même (port 7351).

- **Sur votre propre PC :** ouvrez `http://127.0.0.1:7351`.
- **Sur un serveur loué :** ouvrez un tunnel SSH depuis votre PC, puis `http://127.0.0.1:7351` sur votre PC :

  ```sh
  ssh -L 7351:127.0.0.1:7351 you@games.example.org
  ```

Connectez-vous avec `CONSOLE_USER` et `CONSOLE_PASSWORD`, tirés de `.env`. Tant que quelqu'un héberge une partie, son annonce est un objet de stockage de la collection `wkbai_games`.

## Mettre à jour <!-- #updating -->

1. Lisez les notes de la nouvelle version sur la page GitHub de Nakama (github.com/heroiclabs/nakama/releases).
2. Faites une [sauvegarde](#backups).
3. Dans `docker-compose.yml` (ou `docker-compose.home.yml`), remplacez la version de `image: heroiclabs/nakama:3.41.0` par la nouvelle.
4. Redémarrez avec la nouvelle version :

   ```sh
   docker compose pull
   docker compose up -d
   ```

   (avec `-f docker-compose.home.yml` sur un PC à domicile.) La base de données est mise à niveau à chaque démarrage (`nakama migrate up`), avant que Nakama démarre.

wkbai a été testé avec Nakama 3.41.0, la version du dossier `server`. Le guide Docker de Heroic Labs montre la 3.37.0, et des versions plus récentes existent (3.42.0 au moment où ces lignes sont écrites). wkbai n'utilise que les fonctions de base de Nakama (identification par appareil, stockage, parties relayées), qu'une version 3.x plus récente devrait conserver ; faites tout de même un essai avant de modifier un serveur dont d'autres se servent.

Les autres programmes se mettent à jour de la même façon : `postgres:16-alpine` et `caddy:2` reçoivent leurs correctifs avec `docker compose pull`. Ne changez pas la version principale de PostgreSQL (16) sur une base de données déjà remplie sans déplacer vous-même les données.

## Sauvegardes <!-- #backups -->

Tout est dans la base de données : les comptes et les annonces en cours. Rien n'y est précieux, car les joueurs obtiennent un nouveau compte en s'identifiant de nouveau. Ce qui compte, c'est `.env` : gardez-en donc une copie.

Pour sauvegarder quand même la base de données :

```sh
docker compose exec postgres pg_dump -U postgres nakama > nakama-backup.sql
```

- `docker compose down` arrête tout et garde les données.
- `docker compose down -v` supprime aussi la base de données. À n'utiliser que pour repartir de zéro.

## À propos de la base de données <!-- #about-the-database -->

Heroic Labs prend officiellement en charge CockroachDB, et Nakama fonctionne avec toute base de données compatible avec PostgreSQL. Leur guide Docker utilise PostgreSQL, et le dossier `server` de wkbai aussi (PostgreSQL 16). Pour un serveur de liste de parties, PostgreSQL suffit.

## Bon à savoir <!-- #things-to-know -->

- **Les coûts :** la liste des parties est minuscule : une petite écriture par partie hébergée toutes les 20 secondes, et une demande de liste toutes les quelques secondes par joueur qui regarde « Chercher des parties ». Une partie relayée fait passer tous ses échanges par le serveur, environ 120 Ko au départ, puis un flux régulier ; c'est donc un serveur STUN, qui permet à la plupart des parties de se connecter directement, qui économise le plus.
- **Les adresses sont visibles :** une annonce contient l'adresse publique et les adresses de réseau local de l'hôte, comme dans tous les navigateurs de parties. Tous ceux qui utilisent le serveur les voient.
- **Pas de modération :** quiconque a la clé du serveur peut s'identifier et annoncer des parties. Chaque compte ne peut écrire que sa propre annonce, mais des annonces indésirables sont possibles. Vous pouvez bannir un compte dans la console.
- **Un serveur à la fois :** wkbai montre les parties d'un seul serveur Nakama. Les joueurs qui veulent se retrouver doivent utiliser le même.

> wkbai : le jeu en ligne de l'original passait par GameSpy, qui n'existe plus. Ce serveur est la solution de remplacement propre à wkbai. wkbai n'est pas affilié à Heroic Labs.
