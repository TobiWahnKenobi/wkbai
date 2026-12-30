---
title: Rejoindre une partie
order: 20
translation-of: ef531a1ae859
---

# Rejoindre une partie <!-- #joining-a-game -->

Le salon de l'invité : ce que l'hôte a préparé, la discussion et votre place dans la partie. L'hôte choisit la carte et les règles ; vous choisissez une position, votre couleur et votre équipe, et vous dites quand vous êtes prêt.

![Le salon de l'invité](shot:frontend-mpguest)

## Connexion <!-- #connection -->

La ligne du haut : « Connexion à … » pendant la connexion, « Connecté sous le nom » suivi de votre nom une fois entré, ou, en rouge, qu'il n'y a pas de connexion, ou que l'hôte vous a refusé l'entrée et pourquoi (mauvais mot de passe, aucune place libre, mods ou version qui ne conviennent pas, partie verrouillée).

## Le salon de l'hôte <!-- #the-hosts-lobby -->

Le nom de la carte, puis une ligne par position de départ : son numéro, le joueur, la couleur, l'équipe et « prêt » pour chaque invité qui l'est. Votre ligne est en orange, l'hôte et les autres invités en vert, les généraux IA en jaune, les positions vides en gris.

Un clic sur une position libre (celle d'un général IA ou une position vide) la demande à l'hôte. Si vous changez de position, vous n'êtes plus prêt.

Sous la liste : combien de temps chaque joueur peut mettre en pause la partie de cet hôte (« Chaque joueur peut mettre en pause 5 min par tranche de 30 min de jeu », ou « La pause est désactivée dans cette partie »). La vitesse d'une partie multijoueur est fixe. Voir [Temps de pause](host.md#pause-time).

## La carte de l'hôte <!-- #the-hosts-map -->

Quand l'hôte joue sur une carte que vous n'avez pas, ou dont le nom est le même mais le contenu différent, une question apparaît : « Pour jouer chez cet hôte, vous devez télécharger la carte … », avec sa taille. **Télécharger** récupère la copie de l'hôte ; la ligne en haut à droite montre où en est le téléchargement. **Annuler** quitte le salon.

La copie téléchargée est rangée à part de vos propres cartes (dans le dossier `netmaps` de votre dossier personnel) et ne sert qu'aux parties jouées sur la carte de cet hôte : votre propre carte du même nom reste telle quelle. Elle est gardée pour d'autres parties et pour leurs enregistrements (les 16 dernières cartes). La liste de ces cartes est écrite en entier : un plantage ou une coupure de courant pendant l'écriture la laisse telle qu'elle était. Tant que vous n'avez pas la carte de l'hôte, vous ne pouvez ni vous déclarer prêt ni prendre une place dans une partie en cours, et l'hôte ne peut pas commencer. Quand vous rejoignez une partie déjà lancée, le téléchargement vient d'abord, et l'état de la partie seulement ensuite.

Si la carte de l'hôte se révèle endommagée au chargement de la partie, votre ordinateur la refuse avec un message « Erreur : … » et wkbai se ferme ; il ne joue jamais sur une carte abîmée.

## Votre couleur et votre équipe <!-- #your-colour-and-team -->

Dans votre ligne, un clic sur la couleur passe à la suivante, un clic sur l'équipe à l'équipe suivante (de 1 à 4, ou aucune). Ce sont des demandes : le salon de l'hôte les applique, et vous les voyez un instant plus tard.

## Rejoindre une partie en cours <!-- #joining-a-running-game -->

Quand la partie a déjà commencé, la liste montre à la place les camps que vous pouvez reprendre : ceux que joue un général IA et ceux dont le joueur est parti. Cliquez sur l'un d'eux pour le jouer. **Regarder la partie** (si l'hôte autorise les spectateurs) vous fait entrer comme spectateur ; le nombre de places de spectateur libres est indiqué à côté. Quand les spectateurs de l'hôte passent par un [relais des spectateurs](../../../multiplayer/spectator-relay.md), **Regarder par le relais** vous y conduit à la place : la partie est montrée avec quelques minutes de retard. Si vous avez donné le mot de passe des spectateurs et non celui des joueurs, vous ne pouvez que regarder. « Aucune place n'est libre. » signifie que vous pouvez seulement regarder, ou pas entrer du tout. Votre ordinateur reçoit l'état de la partie et le rattrape en quelques secondes.

## Discussion <!-- #chat -->

La moitié droite de l'écran : les messages du salon. Écrivez dans la ligne du bas et appuyez sur Entrée pour envoyer.

## Composition des armées <!-- #army-enlistment -->

Dans une partie Valhalla : ouvre votre panneau [Composition des armées](../skirmish/army.md) à la place de la discussion ; cliquez de nouveau pour revenir à la discussion. Votre armée est envoyée à l'hôte au fur et à mesure que vous la changez.

## Prêt <!-- #ready -->

Dit à l'hôte que vous êtes prêt ; le bouton indique alors **Pas prêt**, pour revenir en arrière. L'hôte ne peut commencer que lorsque tous les invités sont prêts.

## Retour <!-- #back -->

Quitte le salon de la partie. Échap fait de même.

> wkbai : le salon de l'invité est propre à wkbai ; celui de l'original passait par GameSpy.
