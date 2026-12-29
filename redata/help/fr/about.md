---
title: À propos de wkbai
order: 950
translation-of: ae0a4af35fb5
---

# À propos de wkbai <!-- #about-wkbai -->

wkbai est un nouveau moteur pour le jeu de stratégie en temps réel *Warrior Kings: Battles* (2003). C'est un projet de fans indépendant, réalisé avec l'aide de l'IA et en étudiant le fonctionnement du jeu d'origine.

## Aucune affiliation <!-- #not-affiliated -->

wkbai n'est ni affilié ni lié à Black Cactus Games, ni aux créateurs, aux éditeurs ou aux ayants droit de *Warrior Kings* et de *Warrior Kings: Battles*, ni approuvé par eux. Il n'est pas non plus lié à wkbre2 ou à son auteur AdrienTD. *Warrior Kings* est une marque de ses propriétaires.

wkbai ne contient aucune partie du jeu : ni code, ni cartes, ni modèles, ni textures, ni sons, ni textes. Il vous faut votre propre exemplaire de *Warrior Kings: Battles*, que wkbai lit ([installer wkbai](install.md)). Les captures d'écran de l'aide sont prises sur votre ordinateur à partir de votre exemplaire ; elles ne sont jamais fournies avec wkbai.

## La licence <!-- #the-licence -->

wkbai est un logiciel libre sous **licence publique générale GNU, version 3** (GPL-3). Le texte complet se trouve dans le fichier `LICENSE`, à côté de `wkbai.exe`. En bref :

- Vous pouvez utiliser wkbai à toutes fins et en donner des copies à qui vous voulez.
- Vous pouvez le modifier. Si vous distribuez une version modifiée, elle doit être sous la même licence et accompagnée de son code source.
- wkbai est fourni sans aucune garantie.

## Le code source <!-- #the-source-code -->

Le fichier `SOURCE.txt`, à côté de `wkbai.exe`, indique la version exacte du code source dont est issue votre copie, et où l'obtenir gratuitement.

wkbai est une version modifiée de **wkbre2**, le moteur libre d'AdrienTD pour *Warrior Kings* et *Warrior Kings: Battles*, lui aussi sous GPL-3. Tout le mérite de wkbre2 revient à AdrienTD et à ses contributeurs.

## Le travail des autres <!-- #other-peoples-work -->

wkbai s'appuie sur d'autres logiciels libres, chacun sous sa propre licence, toutes compatibles avec la GPL-3. `THIRD-PARTY-NOTICES.md` en donne la liste avec leurs versions, et le dossier `licenses` contient le texte complet de leurs licences. Entre autres :

| Composant | Son rôle dans wkbai | Licence |
|---|---|---|
| Diligent Engine | affiche le jeu avec Direct3D 12 et Vulkan | Apache-2.0 |
| SDL | la fenêtre, le clavier et la souris | Zlib |
| OpenAL Soft | le son 3D | LGPL-2.0 ou ultérieure |
| mpg123 | joue la musique | LGPL-2.1 |
| Lua | les scripts des menus et de l'interface, les IA Lua | MIT |
| Dear ImGui | dessine les formes et les textes des menus et des fenêtres, ainsi que les outils de développement | MIT |
| AMD FidelityFX | mise à l'échelle FSR et anticrénelage | MIT |
| En-têtes de l'API AMD FSR | permettent au module FSR 4 de wkbai de communiquer avec les fichiers d'AMD | MIT |
| ENet | le jeu en réseau | MIT |
| MD4C, lunasvg | les pages et les schémas de cette aide | MIT |

Les deux bibliothèques sous LGPL sont des fichiers DLL séparés : on peut donc les remplacer par d'autres compilations de la même version.

**Ne font pas partie de wkbai :** les fichiers FSR 4 signés par AMD, que vous pouvez ajouter vous-même ([AMD FSR 4](options/graphics/anti-aliasing.md#amd-fsr-4)) ; le module de wkbai qui les utilise est du code propre à wkbai, sous licence MIT. Le serveur de jeu Nakama, que vous pouvez faire tourner pour les parties en ligne, est un programme distinct de Heroic Labs, sous licence Apache-2.0 ([héberger un serveur Nakama](multiplayer/nakama-server.md)).

## Crédits <!-- #credits -->

L'écran [Crédits](ui/frontend/credits.md) du menu principal présente les personnes qui ont fait *Warrior Kings: Battles*, puis celles de wkbai.
