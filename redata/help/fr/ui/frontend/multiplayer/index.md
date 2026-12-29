---
title: Multijoueur
order: 55
translation-of: 306fee31b5f6
---

# Multijoueur <!-- #multiplayer -->

Jouez avec d'autres personnes sur un réseau local ou par Internet. D'ici, vous hébergez une nouvelle partie sur une carte, hébergez une partie sauvegardée pour la poursuivre, rejoignez une partie par son adresse ou en choisissez une dans la liste des parties proposées.

![L'écran Multijoueur, onglet « Chercher des parties »](shot:frontend-multiplayer-games)

## Les onglets <!-- #the-tabs -->

- **Nouvelle partie :** héberger une nouvelle partie sur une carte.
- **Charger une partie :** héberger une partie sauvegardée pour la continuer.
- **Chercher des parties :** les parties hébergées par d'autres, pour en rejoindre une.

## Nouvelle partie <!-- #new-game -->

La liste des cartes, comme dans le [salon d'escarmouche](../skirmish/settings.md#the-map-list). Choisissez-en une, saisissez votre nom et cliquez sur **Créer**.

![L'écran Multijoueur, onglet « Nouvelle partie »](shot:frontend-multiplayer)

## Charger une partie <!-- #load-game -->

Les parties sauvegardées. Choisissez-en une et cliquez sur **Créer** : le [salon de la partie sauvegardée](mpload.md) s'ouvre, où vous décidez qui joue lequel des joueurs de la sauvegarde.

## Chercher des parties <!-- #find-games -->

Les parties proposées, groupées selon l'endroit où elles ont été trouvées : d'abord le réseau local, puis chaque service de mise en relation en ligne, sous son nom. Un titre indique si un service est désactivé, encore en cours de connexion ou en échec, et pourquoi. La liste est actualisée toutes les cinq secondes. Un service en ligne a besoin d'un serveur Nakama : voir [Héberger un serveur Nakama](../../../multiplayer/nakama-server.md).

Chaque partie affiche :

- **Partie :** son nom.
- **Carte :** la carte sur laquelle elle se joue.
- **Joueurs :** les joueurs présents et le nombre de places ; « +n spect. » quand des spectateurs peuvent entrer.
- **Verrou :** « verrouillée » quand il faut un mot de passe.
- **Mods :** les mods de l'hôte, en vert quand les vôtres conviennent, en rouge sinon. « autre version » quand l'hôte utilise une autre version de wkbai.
- **Ping :** le temps que met un message pour aller jusqu'à l'hôte et revenir.
- La dernière colonne : **salon** (pas encore commencée) ou **en cours** (vous pouvez encore rejoindre une partie en cours s'il y a une place libre, ou la regarder).

Une partie en gris ne peut pas être rejointe ; quand vous la sélectionnez, la raison s'affiche en bas de l'écran. Un double clic rejoint une partie.

## Cacher les pleines et Cacher les verrouillées <!-- #hide-full-and-hide-locked -->

Les deux interrupteurs ronds au-dessus de la liste en retirent les parties sans place libre et celles qui demandent un mot de passe.

## Actualiser <!-- #refresh -->

Cherche des parties tout de suite, sans attendre l'actualisation suivante au bout de cinq secondes.

## Nom <!-- #name -->

Votre nom aux yeux des autres joueurs, 24 caractères au plus. Il est retenu pour la prochaine fois. Il en faut un pour héberger comme pour rejoindre une partie. L'hôte garde le nom de chaque invité sans retours à la ligne ni autres caractères de contrôle, et sans espaces au début et à la fin ; un caractère qui n'est pas du texte valide (envoyé par un programme défectueux ou étranger) s'affiche comme « ? », dans les noms comme dans la discussion.

## Adresse de l'hôte <!-- #host-address -->

L'adresse de l'ordinateur à rejoindre : un nom ou une adresse IP, avec `:port` si l'hôte n'utilise pas le port habituel 1234 (par exemple `192.168.1.20` ou `example.org:1240`). Les espaces sont ignorés. L'adresse est retenue pour la prochaine fois ; Entrée dans ce champ rejoint la partie.

## Mot de passe <!-- #password -->

**Pour héberger :** un mot de passe que les invités doivent donner pour entrer (vide : tout le monde peut entrer). **Pour rejoindre :** le mot de passe de l'hôte. Il s'affiche sous forme d'étoiles.

## Créer <!-- #create -->

Héberge une partie : dans l'onglet « Nouvelle partie », le [salon de l'hôte](host.md) s'ouvre sur la carte choisie ; dans l'onglet « Charger une partie », le [salon de la partie sauvegardée](mpload.md). Il faut un nom et une carte ou une sauvegarde. Absent de l'onglet « Chercher des parties ».

## Rejoindre une adresse IP <!-- #join-ip-address -->

Rejoint la partie à l'adresse de l'hôte ; le [salon de l'invité](guest.md) s'ouvre et se connecte.

## Rejoindre la partie <!-- #join-game -->

Dans l'onglet « Chercher des parties » : rejoint la partie sélectionnée (avec le mot de passe, si elle en a un). Grisé quand la partie ne peut pas être rejointe.

## Retour <!-- #back -->

Revient au [menu principal](../main.md).

## Conseils <!-- #tips -->

- Sur un réseau local, les parties apparaissent d'elles-mêmes dans « Chercher des parties » ; inutile de saisir une adresse.
- Pour héberger par Internet sans service de mise en relation, le port 1234 (UDP) doit atteindre votre ordinateur, ce qui peut obliger à le rediriger sur votre routeur.
- Le service de mise en relation en ligne se configure dans la page [Options en ligne](../../../options/online.md).

> wkbai : le multijoueur de l'original passait par GameSpy, disparu depuis longtemps. Celui de wkbai a son propre jeu en réseau, une liste de parties locales, une mise en relation en ligne facultative, des mots de passe, des spectateurs et la possibilité de rejoindre une partie en cours.
