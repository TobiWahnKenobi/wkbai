---
title: Éditeur de généraux IA
order: 100
parent: ui/frontend/editors
translation-of: 402e694726ff
---

# Éditeur de généraux IA <!-- #ai-general-editor -->

Créez vos propres généraux IA. Un général enregistré ici rejoint ceux du jeu dans la liste du salon d'escarmouche (à son rang) et peut vous être attribué comme adversaire dans la campagne. L'IA Kingmaker lit ses quatorze traits de personnalité pour décider comment il construit, se bat et traite avec les autres joueurs.

![L'Éditeur de généraux IA](shot:frontend-generaleditor)

## Portrait <!-- #portrait -->

L'image qui représente le général dans le salon et dans ses messages pendant une partie. **<** et **>** font défiler les portraits ; le compteur placé entre les deux indique le numéro du portrait et leur nombre.

## Nom <!-- #name -->

Le nom du général, 32 caractères au plus : cliquez dans le champ et saisissez-le (il est vide pour un nouveau général). C'est aussi le nom du fichier : les caractères interdits dans un nom de fichier sont donc ignorés. « Enregistrer le général IA » exige un nom. Il s'affiche tel que vous l'avez saisi dans toutes les [langues](help:option/language) ; seuls les noms des généraux du jeu sont traduits.

## Catégorie <!-- #category -->

Le bouton sous les flèches du portrait, **Rang : ...** : le rang du général, **Conscrit**, **Vétéran** ou **Élite**. Un clic passe au suivant. Le salon d'escarmouche range le général à ce rang, et la campagne attribue ses généraux d'après leur rang.

## Allégeance <!-- #alignment -->

Le bouton sous le rang, **Voie : ...** : celle des trois voies du jeu que suit le général, **Païen**, **Renaissance** ou **Impérial**. Un clic passe à la suivante.

## Tout au hasard <!-- #randomise-all -->

Donne à chaque curseur une valeur au hasard et choisit un portrait au hasard. Le nom, la catégorie, l'allégeance et le passé ne changent pas.

## Comportement militaire <!-- #military-behaviour -->

Sept curseurs de 0 à 100, avec leur valeur affichée. Un curseur à deux extrémités penche vers l'une ou l'autre ; 50 est le milieu.

- **Économie - Armée :** développer la ville, ou renforcer l'armée.
- **Raids - Siège :** de petits raids rapides, ou de grandes attaques contre les villes.
- **Païen - Renaissance - Impérial :** laquelle des trois voies de recherche il préfère.
- **Infanterie - Cavalerie :** des soldats à pied ou à cheval.
- **Lourde - Légère :** des troupes bien cuirassées, ou légères et rapides.
- **Commandement :** son talent pour mener ses armées.
- **Ferveur :** l'ardeur avec laquelle il se jette dans la bataille.

## Comportement diplomatique <!-- #diplomatic-behaviour -->

Sept autres curseurs, pour la façon dont le général traite les autres joueurs quand la diplomatie est autorisée.

- **Lèche-bottes - Neutre - Arrogant :** humble et accommodant, impartial, ou hautain.
- **Fréquence diplomatique :** à quel rythme il fait des offres et change ses relations.
- **Avidité :** ce qu'il exige en retour, par exemple sous forme de tribut.
- **Traîtrise :** avec quelle facilité il rompt une alliance.
- **Orgueil :** à quel point un affront le touche.
- **Amabilité :** la bienveillance qu'il montre aux autres.
- **Loquacité :** à quel rythme il envoie des messages.

## Vos généraux <!-- #your-generals -->

Le bouton à gauche de Supprimer passe d'un de vos généraux à l'autre et charge ses valeurs pour que vous puissiez les changer. Il montre le nom du général en cours de modification, ou **Vos généraux (n)** avec leur nombre pendant que vous en créez un nouveau. Il indique **Vos généraux : aucun pour l'instant** et reste grisé tant que vous n'en avez pas enregistré.

## Supprimer <!-- #delete -->

Supprime le général en cours de modification, après confirmation. Seuls vos propres généraux peuvent être supprimés.

## Nouveau général IA <!-- #new-ai-general -->

Commence un nouveau général : tous les curseurs reviennent à 50, avec le premier portrait, Vétéran, Renaissance, sans nom ni passé.

## Passé <!-- #background -->

Le long champ au-dessus de « Enregistrer le général IA » : l'histoire du général, 200 caractères au plus, facultative. Le salon d'escarmouche l'affiche à côté du portrait quand le général est choisi ou sous la souris.

## Enregistrer le général IA <!-- #save-ai-general -->

Enregistre le général (un message le confirme). Enregistrer sous le nom d'un général que vous avez déjà créé remplace celui-ci. Le fichier va dans votre dossier personnel (`%APPDATA%\wkbai\saved\Warrior Kings Game Set\AI Generals`), jamais dans le dossier du jeu.

## Retour <!-- #back -->

Revient à l'écran [Éditeurs](editors/index.md). Les changements non enregistrés sont perdus.

## Conseils <!-- #tips -->

- En multijoueur, les généraux créés par l'hôte sont envoyés à tous les invités : tout le monde joue donc avec la même liste.
- Pour essayer un général, lancez une escarmouche, sélectionnez une position d'IA dans l'[onglet « Joueurs »](skirmish/players.md) et choisissez-le à son rang.

> wkbai : la fenêtre de l'original a aussi une case « au hasard » par curseur et une liste de personnalités pour les messages ; wkbai n'a encore ni l'une ni l'autre.
