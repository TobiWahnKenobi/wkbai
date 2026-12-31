---
title: Installer et lancer wkbai
order: 2
translation-of: b524ee2ffbae
---

# Installer et lancer wkbai <!-- #installing-and-starting-wkbai -->

wkbai est un nouveau moteur pour *Warrior Kings: Battles*. Il ne contient pas de jeu : il lit les cartes, les modèles, les sons et les règles de votre exemplaire du jeu.

## Ce qu'il vous faut <!-- #what-you-need -->

- **Votre propre exemplaire de *Warrior Kings: Battles*.** wkbai a besoin de son fichier `data.bcp`. wkbai ne modifie jamais le dossier du jeu, il ne fait qu'y lire.
- **Windows 64 bits.** Pour l'instant, wkbai ne fonctionne que sous Windows.
- **Une carte graphique et un pilote compatibles avec Direct3D 12 ou Vulkan.** wkbai utilise l'un des deux pour l'affichage (voir [Moteur de rendu](options/system.md#renderer)).
- **Pour le ray tracing (facultatif) :** une carte graphique capable de lancer des rayons depuis ses shaders. Sans elle, les réglages en ray tracing reviennent à la méthode ordinaire ([ray tracing](options/graphics/index.md#ray-tracing)).

## Ce que contient wkbai <!-- #whats-in-the-package -->

wkbai est livré avec un installateur. Il demande où se trouve votre jeu et propose l'exemplaire de Steam s'il en trouve un. Il installe wkbai pour votre seul compte Windows, sans droits d'administrateur, normalement dans `%LOCALAPPDATA%\Programs\wkbai` ; il refuse le dossier du jeu lui-même. Le menu Démarrer contient ensuite **wkbai** et **Aide de wkbai** (ces pages dans votre navigateur web).

Le dossier de wkbai contient :

- `wkbai.exe`, le programme, et les fichiers DLL dont il a besoin ;
- le dossier `redata` : les menus, les scripts de l'interface, les IA Lua et cette aide ;
- `LICENSE`, `README.md`, `THIRD-PARTY-NOTICES.md`, le dossier `licenses` et `SOURCE.txt` : les licences et l'emplacement du code source ([à propos de wkbai](about.md)).

Si vous avez reçu wkbai sous forme de fichier zip, décompressez-le dans un dossier à part où vous pouvez écrire, par exemple dans vos documents, et lancez-le de là. Dans les deux cas, gardez tous ces fichiers ensemble.

## Le premier lancement <!-- #the-first-start -->

Lancez **wkbai** depuis le menu Démarrer, ou `wkbai.exe` dans son dossier. Au premier lancement, wkbai :

1. **Recherche le jeu.** Si le dossier indiqué dans ses paramètres ne contient pas `data.bcp`, il recherche l'installation Steam de *Warrior Kings: Battles*, dans le dossier de Steam et dans toutes ses bibliothèques. Quand il la trouve, il retient ce dossier.
2. **Détermine de quel jeu il s'agit.** Un dossier qui contient le programme de *Battles* ou son fichier `WKB_Plus.bcp` est considéré comme *Warrior Kings: Battles*.
3. **Écrit son fichier de paramètres** `wkconfig.json` dans le dossier depuis lequel il a été lancé ([paramètres sans menu](options/config-file.md)).
4. **Crée votre dossier personnel,** `%APPDATA%\wkbai`, pour les sauvegardes, les enregistrements, les campagnes et les rapports d'erreur ([fichiers et dossiers](files.md)).
5. **Joue la vidéo d'introduction du jeu**, si elle se trouve dans le dossier du jeu, puis affiche le [menu principal](ui/frontend/main.md). Échap, Espace, Entrée ou un clic gauche passe la vidéo.

### La langue <!-- #the-language -->

Sur une nouvelle installation, un wkbai livré avec plusieurs langues prend celle de Windows si sa traduction est complète. Sinon, **Choisissez la langue** s'affiche avant le menu principal : cliquez sur l'une d'elles. Celles qui portent la mention « Incomplète : certaines parties sont en anglais » sont encore en cours de traduction. Vous pouvez en changer à tout moment dans [Options > Système > Langue](options/system.md#language).

### Graphismes et shaders <!-- #graphics-and-shaders -->

Au premier lancement, wkbai choisit aussi une [qualité graphique](options/graphics/quality.md#on-the-first-start) adaptée à votre carte ; le [test de performances](options/graphics/quality.md#benchmark) des options trouve la meilleure en la mesurant.

Le premier lancement et le premier chargement d'une carte sont plus longs : wkbai prépare ses shaders pour votre carte graphique. Il les conserve, si bien que les lancements suivants sont bien plus rapides. Après une mise à jour du pilote, il les prépare une nouvelle fois.

Une fenêtre de texte s'ouvre en même temps que la fenêtre du jeu. Elle montre ce que fait wkbai (son journal). Laissez-la ouverte : la fermer ferme wkbai.

Réglez ensuite le jeu à votre goût dans les [options](options/index.md), ou passez directement à [votre première escarmouche](getting-started.md).

## Quand wkbai ne trouve pas le jeu <!-- #when-wkbai-cant-find-the-game -->

Si le jeu n'est pas dans un dossier Steam, wkbai signale qu'il ne trouve pas `data.bcp` et se ferme. Indiquez-lui alors où se trouve le jeu :

1. Fermez wkbai.
2. Ouvrez `wkconfig.json` (dans le dossier de wkbai) avec un éditeur de texte, par exemple le Bloc-notes.
3. Donnez à `gamePath` le dossier du jeu, celui qui contient `data.bcp`. Doublez chaque barre oblique inverse : `"gamePath": "D:\\Games\\Warrior Kings Battles",`
4. Enregistrez le fichier et relancez wkbai.

Vous pouvez aussi copier `data.bcp` (avec le reste du dossier du jeu) dans le dossier de wkbai : par défaut, `gamePath` désigne le dossier de wkbai lui-même.

## Mettre wkbai à jour <!-- #updating-wkbai -->

Chaque version de wkbai a deux installateurs :

- **La mise à jour** (`…-update-x64.exe`) est petite : elle laisse de côté les sons que vous avez déjà. Elle trouve toute seule votre wkbai installé. Si elle ne peut pas le mettre à jour, elle dit pourquoi et ne change rien.
- **L'installateur complet** (`…-setup-x64.exe`) convient à tous. Gardez le dossier qu'il propose.

Fermez d'abord wkbai. Dans les deux cas, vos paramètres et le dossier du jeu restent tels quels.

wkbai peut [chercher les nouvelles versions](options/system.md#look-for-new-versions-once-a-day) et vous les signaler dans le menu principal.

Si vous avez wkbai sous forme de fichier zip, la mise à jour ne convient pas : décompressez la nouvelle version par-dessus l'ancienne ou dans un nouveau dossier. Vos sauvegardes, enregistrements, campagnes et armées restent dans votre dossier personnel, et toutes les versions les retrouvent. Si vous choisissez un nouveau dossier et voulez garder vos paramètres, copiez-y `wkconfig.json`.

> wkbai : le jeu d'origine est livré avec un lanceur, « Game Starter.exe ». wkbai n'en a pas besoin : son menu principal donne accès à toutes les options et au [gestionnaire de mods](ui/frontend/mods.md).
