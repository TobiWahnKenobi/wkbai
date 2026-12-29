---
title: Héberger une partie
order: 10
translation-of: 20be6c3ceda5
---

# Héberger une partie <!-- #hosting-a-game -->

Le salon de l'hôte est le [salon d'escarmouche](../skirmish/index.md) avec, en plus, les invités qui l'ont rejoint, une discussion et quelques paramètres. La partie tourne sur l'ordinateur de l'hôte ; ceux des invités l'affichent et envoient leurs ordres.

![Le salon de l'hôte avec deux invités](shot:frontend-mphost)

## Les invités <!-- #the-guests -->

La liste à côté de l'histoire du général, sous « Joueur (votre nom, hôte) » : tous les invités présents. Pour un invité qui occupe une position, elle indique son numéro et s'il est **prêt** ou **pas prêt** ; pour un invité sans position, son nom seulement. « En attente de joueurs… » signifie que personne n'est encore venu.

- **Placer un invité :** sélectionnez une position dans la liste des positions de départ, puis cliquez sur l'invité. Un invité peut aussi prendre lui-même une position libre (celle d'un général IA ou une position vide) depuis son écran.
- **Retirer :** apparaît au bout de la ligne sous la souris ; un clic déconnecte cet invité.

## Discussion <!-- #chat -->

Sous les invités : les messages du salon. Écrivez dans la ligne du bas et appuyez sur Entrée pour envoyer.

## Proposer sur <!-- #offer-on -->

La rangée en bas à gauche : où la partie est proposée. Le réseau local est toujours coché. Vous pouvez cocher chaque service de mise en relation en ligne que vous avez configuré pour que la partie y figure aussi ; un service qui n'est pas prêt indique son état, et la souris dessus en montre davantage. Si un service perd sa connexion, wkbai s'identifie de nouveau et y remet votre partie de lui-même. Pour configurer un service : les options [En ligne](../../../options/online.md) et [Héberger un serveur Nakama](../../../multiplayer/nakama-server.md).

## Agents joueurs dans la partie <!-- #agent-players-in-the-game -->

Quand un invité (ou vous) laisse un programme jouer grâce au contrôle par agent, une ligne jaune en bas de tous les onglets donne leurs noms. Tout le monde la voit dans le salon.

## Les paramètres de l'hôte <!-- #the-hosts-settings -->

Dans l'[onglet « Paramètres »](../skirmish/settings.md), l'hôte dispose aussi de ceux-ci :

## Verrouiller <!-- #lock-server -->

Activé : plus aucun invité ne peut entrer. Ceux qui sont déjà là restent. Héberger une nouvelle partie lève le verrou.

## L'IA remplace les joueurs qui partent <!-- #ai-takes-over-players-who-leave -->

Activé au départ : quand un invité quitte une partie en cours, un général IA reprend son camp, avec « (AI) » après le nom. Un autre invité peut ensuite prendre cette place. Désactivé : plus personne ne joue ce camp.

## Autoriser les spectateurs <!-- #allow-spectators -->

Désactivé au départ. Activé : les invités sans position peuvent regarder la partie, et des invités peuvent rejoindre une partie en cours pour la regarder. **au plus** fixe leur nombre : de 1 à 12, 4 au départ (jusqu'à 200 par un relais). Les spectateurs voient toute la carte et lisent la discussion destinée à tous les joueurs ; ce qu'ils écrivent ne va qu'aux autres spectateurs.

**Spectateurs : comme invités** ou **par le relais** choisit où ils regardent : comme vos invités, en direct, ou sur un [relais des spectateurs](../../../multiplayer/spectator-relay.md), qui leur montre la partie en retard (**Délai**) et les prend en charge à la place de votre ordinateur. Le mot de passe **Spectateurs**, dans l'écran Multijoueur, permet de laisser des gens regarder sans les laisser jouer ([mots de passe](../../../multiplayer/spectator-relay.md#passwords)).

## Temps de pause <!-- #pause-time -->

**Pause : 5 min chacun** et **toutes les 30 min** (au départ) : chaque joueur, l'hôte aussi, peut mettre la partie en pause pendant ce nombre de minutes, par tranche de tant de minutes de jeu. Cliquez sur l'un ou l'autre bouton pour faire défiler les choix ; **Pause : désactivée** signifie que personne ne peut mettre en pause.

- Le temps est décompté à celui qui a demandé la pause. N'importe qui peut appuyer sur P pour reprendre, et cela ne coûte rien.
- Quand un joueur a épuisé son temps de pause, la partie reprend d'elle-même, et il ne peut plus demander de pause avant le début de la tranche suivante. Le temps de jeu ne s'écoule pas pendant une pause : une longue pause ne rapproche donc jamais la tranche suivante.
- Un joueur qui part alors que la partie est en pause à sa demande ne la fait pas attendre : elle reprend aussitôt.
- Quand la partie reprend d'elle-même, la discussion de chaque joueur dit pourquoi (« Temps de pause épuisé pour Anna (5 min par tranche de 30) : la partie continue », ou qu'Anna est partie pendant la pause).
- Pendant une pause, la ligne sous le panneau du haut dit qui l'a demandée et combien de temps de pause il lui reste.
- La vitesse du jeu ne peut pas être changée dans une partie multijoueur : elle reste normale, et + et − du pavé numérique ne font rien.

## Mods <!-- #mods -->

Ce que doivent être les mods des invités (un clic passe au choix suivant) :

- **Mods : mêmes règles de jeu que l'hôte** (au départ) : les mods qui changent les règles doivent être les mêmes que les vôtres ; ceux qui ne changent que l'aspect ou les sons sont libres.
- **Mods : l'hôte envoie les siens :** un invité à qui il manque vos mods qui changent les règles en reçoit les fichiers pour cette partie, et retrouve ses propres mods ensuite.
- **Mods : aucun autorisé :** les invités ne peuvent avoir aucun mod.
- **Mods : ceux de l'hôte seulement :** les invités ne peuvent avoir que des mods que vous avez activés (ou ceux que nomme le paramètre [`modAllowList`](../../../options/config-file.md#modallowlist)).

Un invité qui ne remplit pas la condition se voit refuser l'entrée, avec la raison.

## Versions <!-- #builds -->

Quel wkbai les invités doivent utiliser (un clic passe au choix suivant) :

- **Versions : toutes celles de ce protocole réseau :** n'importe quel wkbai qui parle la même version du protocole réseau. C'est le minimum : un invité dont la version réseau est différente est toujours refusé, avec la raison.
- **Versions : celle de l'hôte** (au départ) : la même version que la vôtre, non modifiée.
- **Versions : strictement identiques à l'hôte :** un programme identique au vôtre, vérifié par une épreuve à la connexion de l'invité.

## Agents joueurs <!-- #agent-players -->

**Agents joueurs : autorisés** (au départ) ou **interdits** : si des invités peuvent entrer alors qu'un programme joue à leur place grâce au [contrôle par agent](../../../options/agent-control.md).

## Commencer <!-- #start -->

Lance la partie dès que tous les invités ont une position (ou le droit de regarder) et sont prêts ; voir [pourquoi Commencer est grisé](../skirmish/index.md#why-start-is-grey).

## Retour <!-- #back -->

Ferme le salon et met fin à l'hébergement : tous les invités sont déconnectés. Échap fait de même.

## Conseils <!-- #tips -->

- Le mode triche n'est jamais disponible en multijoueur.
- Une partie multijoueur sauvegardée s'héberge depuis l'onglet « Charger une partie » de l'écran Multijoueur, voir [le salon de la partie sauvegardée](mpload.md).

> wkbai : Verrouiller vient de l'original. Les spectateurs, le remplacement par l'IA, l'entrée dans une partie en cours et les contrôles des mods et des versions sont propres à wkbai.
