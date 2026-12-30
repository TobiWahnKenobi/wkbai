---
title: Régions
order: 80
translation-of: 5b900bdf7544
---

# Régions <!-- #regions -->

La [chronologie (F7)](../hud/chronicle.md#timeline) nomme ses événements d'après le lieu où ils se produisent : « Bataille d'Ergor ». Ces lieux sont les **régions** de la carte. wkbai les détermine lui-même la première fois qu'une carte est jouée, d'après le sol : forêt, collines, eau, etc. Le mode **Régions** vous permet de les modifier et de les nommer vous-même.

Une région se compose de **cellules** de 8 cases sur 8 (40 m de côté). Les limites des cellules sont dessinées sur la carte : des lignes blanches nettes entre les régions, plus discrètes à l'intérieur d'une région. La région choisie est remplie de sa couleur, et le nom de chaque région figure en son centre.

## Peindre les cellules et Choisir une région <!-- #paint-cells-and-pick-a-region -->

- **Peindre les cellules :** maintenez le bouton gauche sur le sol : les cellules sous le pinceau rejoignent la région choisie.
- **Choisir une région :** cliquez sur la carte pour choisir la région qui s'y trouve.

## Rayon (m) <!-- #radius-m -->

La taille du pinceau : de 2,5 à 150 mètres.

## La liste des régions <!-- #the-region-list -->

Les régions de la carte, chacune avec son nom, son type et son nombre de cellules. Cliquez sur l'une d'elles pour la choisir.

## Nom <!-- #name -->

Le nom de la région choisie, tel que l'affiche la chronologie.

## Type <!-- #kind -->

La nature de la région : plaines, prés, forêt, collines, montagnes, marais, désert, côte, eau ou mer.

## Supprimer la région <!-- #delete-region -->

Supprime la région choisie. Ses cellules passent à la région voisine. La dernière région ne peut pas être supprimée.

## Nouvelle région <!-- #new-region -->

Choisissez un type dans la liste placée avant le bouton, puis cliquez sur **Nouvelle région**. Elle reçoit un nom de ce type et devient la région choisie, prête à être peinte.

## Enregistrer les régions <!-- #save-regions -->

Conserve vos régions pour cette carte, dans votre dossier utilisateur (`saved\Regions\<map>.json`).

- Les régions enregistrées restent quand la carte est modifiée, tant qu'elle garde sa taille.
- **Enregistrer la carte** enregistre aussi les régions modifiées sous le nouveau nom de votre carte.
- Les modifications de régions peuvent être annulées.

> wkbai : le jeu d'origine n'a ni chronologie ni régions.
