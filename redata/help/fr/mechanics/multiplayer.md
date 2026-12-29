---
title: Multijoueur
order: 210
translation-of: cc8760a46149
---

# Multijoueur <!-- #multiplayer -->

Les règles d'une partie multijoueur sont celles d'une escarmouche. Cette page traite de ce qui change à plusieurs. Comment héberger et rejoindre une partie est expliqué dans [les écrans multijoueurs](help:ui/frontend/multiplayer).

## L'hôte <!-- #the-host -->

- **Chaque ordinateur calcule la partie** (lockstep, activé par défaut : [Héberger en lockstep](../options/online.md#host-games-in-lockstep)). Les ordres de tous vont à l'hôte, qui les transmet tour par tour à chaque ordinateur, une fraction de seconde à l'avance : tous les jouent donc au même moment et obtiennent la même partie. Cela demande peu de trafic : environ 1 ko par seconde dans une partie à six avec des généraux IA.
- **La vérification :** à intervalles de quelques étapes, l'hôte compare sa partie avec celle de chaque invité. Un invité dont la partie diffère la quitte (un général IA joue son camp) et peut aussitôt la [rejoindre à nouveau](#during-the-game) ; les autres continuent.
- **Sans cette option,** la partie ne tourne que sur l'ordinateur de l'hôte ; les autres y envoient leurs ordres et reçoivent ce qui se passe (7 à 9 ko par seconde dans la même partie).
- **Quand l'hôte quitte** une partie en cours, elle s'arrête, et chaque invité la sauvegarde (`saved\Save_Games\Host left <date time>.sav`). L'un d'eux peut héberger cette sauvegarde depuis le menu multijoueur, et les autres la rejoignent. Quand l'hôte quitte une partie déjà terminée, elle s'arrête simplement.
- **Jusqu'à 8 joueurs**, humains et généraux IA confondus.
- **Chaque joueur ne commande que son camp :** un invité ne peut ni donner d'ordres, ni supprimer, ni construire avec les unités et les bâtiments d'un autre.
- **L'hôte sauvegarde** (et les invités quand l'hôte s'en va). Charger une partie multijoueur sauvegardée ouvre son salon : chaque joueur de la sauvegarde revient à l'invité du même nom, ou est attribué par l'hôte ; ceux que personne ne prend sont joués par des généraux IA.
- **Les généraux IA de l'hôte :** ceux que l'hôte a créés dans l'[Éditeur de généraux IA](help:ui/frontend/generaleditor) sont envoyés à tous les invités pour la partie (les fichiers de l'invité restent tels quels). Une sauvegarde les garde : une partie chargée se joue donc avec les généraux du départ, même sur un ordinateur qui ne les a pas. Un fichier de général de plus de 4 Mo (un général modifié pèse quelques ko) n'est pas envoyé ; le fichier journal de l'hôte le nomme, et les invités jouent le leur.
- **Le mode triche** n'est jamais disponible avec des invités.

## Avant le début <!-- #before-the-start -->

- Chaque joueur humain doit choisir une couleur que personne d'autre n'a et cliquer sur Prêt.
- Les équipes, Autoriser la diplomatie et Reconnaissance d'équipe déterminent les relations ([diplomatie](diplomacy.md)).
- **Les ports** n'apparaissent que si aucun général IA ne joue ([navires](naval.md)).
- **Mot de passe** et **Verrouiller** écartent les inconnus : un serveur verrouillé refuse les nouveaux invités ; ceux qui sont déjà là restent.

## Pendant la partie <!-- #during-the-game -->

- **Discussion :** Entrée (ou Tab) ouvre une ligne pour tout le monde ; Tab dans la ligne la réserve à vos alliés ([Discussion](../ui/hud/chat.md#typing-a-message)).
- **Un joueur s'en va :** avec *L'IA remplace les joueurs qui partent* (activé par défaut), un général IA tiré au hasard reprend sa ville et son armée, et tout le monde en est averti. Sinon, son camp reste inactif.
- **Rejoindre une partie en cours :** un invité qui se connecte plus tard peut reprendre un joueur que joue une IA (ou que son humain a quitté), ou regarder. Il reçoit la partie telle qu'elle est et rattrape le retard en quelques secondes.
- **Commencer ensemble :** l'horloge est arrêtée jusqu'à ce que l'hôte et tous les invités qui jouent aient chargé la carte ; la partie commence donc à son heure de départ pour tous. L'hôte attend son propre écran aussi longtemps qu'il le faut, puis un invité pendant 3 minutes au plus.
- **Attente :** quand l'ordinateur ou la connexion d'un invité retient la partie plus d'une seconde, tout le monde voit « En attente de <name>… » avec les secondes. Au bout d'une minute, cet invité quitte la partie, comme celui dont la partie diffère. Un invité qui ne reçoit plus rien de l'hôte voit « En attente de l'hôte… ». L'hôte se sépare d'un invité dont l'ordinateur n'envoie plus rien du tout pendant 15 secondes en cours de partie.
- **Exclu ou coupé :** un invité retiré de la partie, ou dont la connexion est perdue, voit une fenêtre qui explique pourquoi, avec **Rejoindre à nouveau** (la même partie) et **Menu principal**. Une partie arrêtée pour tout le monde ne propose que **Menu principal**.
- **Les spectateurs** (si l'hôte les autorise, jusqu'à un nombre fixé) voient toute la carte et les statistiques de tous les joueurs, mais ne peuvent pas agir. L'hôte peut les envoyer vers un [relais des spectateurs](../multiplayer/spectator-relay.md), qui leur montre la partie avec quelques minutes de retard, afin que ce qu'ils voient ne puisse aider aucun joueur. Ils lisent la discussion adressée à tous (pas celle entre alliés) ; la leur ne va qu'aux autres spectateurs ([discussion des spectateurs](../ui/hud/chat.md#spectators-chat)).
- **L'hôte contrôle les ordres des invités :** un ordre vers un endroit qui ne peut pas être sur la carte (un déplacement, un bâtiment, une patrouille, un point de ralliement) est refusé, tout comme un point de ralliement posé sur une unité ou un bâtiment qui n'existe pas ; et si un invité envoie bien plus de messages qu'un joueur ne le peut, l'excédent est ignoré ; de brèves rafales, comme des ordres à une grande sélection, ne posent pas de problème. Un invité ne peut répondre qu'aux fenêtres de texte du jeu qui lui ont été montrées, et n'interrompre que les trajets de caméra qu'il a vus. Dans tous les cas, chaque ordinateur joue la même partie.
- **Les options de l'hôte comptent :** une option qui change le déroulement du jeu, comme [Formations mixtes améliorées](../options/controls/mouse.md#improved-mixed-formations), est celle de l'hôte pour tous les invités. Le réglage d'un invité n'est pas modifié ; il vaut de nouveau dans ses propres parties.
- **Les joueurs battus** peuvent rester et regarder ; ils voient alors tout, et leur discussion n'atteint que les autres spectateurs : ils ne peuvent donc pas dire aux joueurs ce qu'ils voient.

## Mods et versions <!-- #mods-and-versions -->

- Tout le monde doit utiliser un wkbai compatible. L'hôte choisit à quel point : la même version réseau, la même version de wkbai (par défaut) ou une copie strictement identique. La version réseau doit être la même dans tous les cas ; elle change quand les parties de l'ancien et du nouveau wkbai ne se dérouleraient plus de la même façon. Un invité qui en a une autre est refusé et apprend les deux versions. Elle a changé depuis la 0.9.2 : ce wkbai ne peut donc pas jouer en ligne avec la 0.9.2 ou une version antérieure. Le plus simple : tout le monde installe la même version publiée.
- **La carte :** un invité qui n'a pas la carte de l'hôte (un des dossiers de carte propres à wkbai), ou qui en a une autre du même nom, télécharge celle de l'hôte dans le salon ; tous les ordinateurs jouent alors la même carte. Voir [rejoindre une partie](../ui/frontend/multiplayer/guest.md#the-hosts-map). La première fois qu'un ordinateur charge une partie, il crée les [transitions du sol](../ui/editor/map-format.md#generated-transitions), ce qui peut prendre un moment, avec un décompte sur l'écran de chargement ; pendant ce temps, les invités restent connectés à l'hôte.
- **Les mods qui changent les règles** (données du jeu, cartes, niveaux) doivent concorder avec ceux de l'hôte, sauf si l'hôte envoie les siens aux invités pour la partie. Ceux qui ne changent que l'aspect ou le son sont libres. L'hôte peut aussi n'autoriser aucun mod, ou seulement les siens. Voir [mods](mods.md#mods-in-multiplayer). Un fichier de mod, une IA ou une carte envoyés qui portent un nom que Windows réserve à un périphérique (`CON`, `NUL`, `COM1.lua` et autres) sont ignorés, et les mods d'un hôte comptent 100000 fichiers au plus.

> **wkbai.** Le service GameSpy de l'original a disparu depuis longtemps ; wkbai a sa propre recherche de parties et son propre protocole réseau, et ne peut donc pas jouer contre le jeu d'origine. Le lockstep, l'arrivée en cours de partie, les spectateurs, la relève par l'IA et la vérification de version sont propres à wkbai.

![Un salon multijoueur avec deux humains et un général IA](shot:mech-multiplayer-lobby)
