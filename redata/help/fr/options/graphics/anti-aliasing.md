---
title: Anticrénelage
order: 80
translation-of: 1a9266bccc36
---

# Anticrénelage <!-- #anti-aliasing -->

Les contours lissés, le rendu à une résolution inférieure puis agrandi pour gagner en vitesse, la netteté de l'image et celle des textures vues sous un angle rasant.

![Graphismes > Anticrénelage](shot:options-quality)

## Anticrénelage <!-- #anti-aliasing -->

Comment les contours en escalier sont lissés :

- **Désactivé :** aucun lissage ; les contours et les lignes fines scintillent quand la caméra bouge.
- **FXAA** (par défaut) : une passe rapide qui adoucit les contours dans l'image finie.
- **TAA :** la caméra se décale d'une fraction de pixel à chaque image, et les images sont fondues entre elles ; contours plus lisses et sans scintillement, image un peu plus douce (ce que compense « Netteté »).
- **AMD FSR 3.1 :** l'anticrénelage temporel d'AMD en pleine résolution, qui suit aussi le mouvement des objets : les contours les plus propres et le moins de traînées.

Grisé quand la mise à l'échelle est activée avec l'upscaler FSR 3.1 ou FSR 4, qui lisse lui-même les contours. **Coût :** FXAA et TAA presque rien ; FSR 3.1 en pleine résolution environ 0,5 ms.

## Mise à l'échelle (AMD FSR) <!-- #upscaling-amd-fsr -->

Dessine la scène 3D à une résolution inférieure et l'agrandit à la taille de la fenêtre, ce qui accélère chaque image. L'interface garde toute sa netteté, à la résolution de la fenêtre.

- **Désactivé** (par défaut) : la résolution de la fenêtre.
- **Ultra-qualité :** 77 % de la largeur et de la hauteur.
- **Qualité :** 67 %.
- **Équilibré :** 59 %.
- **Performances :** 50 %.

**Coût :** elle fait au contraire gagner du temps. Lors d'une mesure, FSR 3.1 sur Qualité a pris 2,2 ms par image contre 2,6 ms pour TAA en pleine résolution ; Performances, 2,1 ms. Le gain est le plus grand sur une carte graphique lente ou dans une grande fenêtre.

## Upscaler <!-- #upscaler -->

Quand la mise à l'échelle est activée : la version d'AMD FSR qui agrandit l'image.

- **FSR 1 :** agrandit l'image finie, déjà lissée ; rapide, un peu plus doux.
- **FSR 3.1** (par défaut) : lisse les contours et agrandit en même temps, à l'aide des images précédentes ; plus net et plus stable. Il remplace le réglage « Anticrénelage ».
- **FSR 4.1** (affiché avec sa version, par exemple *FSR 4.1.2*) : l'upscaler d'AMD qui a appris à partir d'images ; les détails les plus fins et les contours les plus stables, même en mouvement. Il n'est dans la liste qu'une fois que vous avez [ajouté les fichiers FSR 4 d'AMD](#amd-fsr-4) et si votre carte graphique le prend en charge. Comme FSR 3.1, il remplace le réglage « Anticrénelage ».

**Coût** de l'upscaler lui-même, mesuré sur une Radeon RX 6900 XT qui agrandit 1280 × 720 en 1920 × 1080 (Qualité) : FSR 3.1 environ 0,5 ms par image, FSR 4.1 environ 1,9 ms avec Direct3D 12 et environ 5 ms avec Vulkan.

## AMD FSR 4 <!-- #amd-fsr-4 -->

FSR 4 ne fonctionne qu'avec les fichiers signés d'AMD, qu'AMD distribue sous une autre licence que celle de wkbai ; wkbai ne peut donc pas les fournir. Vous les ajoutez vous-même :

1. Téléchargez le SDK FSR d'AMD, version 2.4.0 ou ultérieure, depuis [sa page de versions](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK/releases).
2. Depuis son dossier `Kits\FidelityFX\signedbin`, copiez ces quatre fichiers dans `plugins\fsr4`, dans le dossier de wkbai, à côté de `wkbai_fsr4.dll` :
   - `amd_fidelityfx_loader_dx12.dll` et `amd_fidelityfx_upscaler_dx12.dll` (pour Direct3D 12)
   - `amd_fidelityfx_loader_vk.dll` et `amd_fidelityfx_upscaler_vk.dll` (pour [Vulkan](../system.md#renderer))
3. Démarrez wkbai, réglez un niveau de **Mise à l'échelle** et choisissez **FSR 4.1** comme **Upscaler**.

**Ce qu'il lui faut :**

- **Radeon RX 9000** (RDNA 4) : fait tourner le modèle complet d'AMD.
- **Radeon RX 7000** (RDNA 3) : un modèle plus léger du même upscaler.
- **Radeon RX 6000** (RDNA 2) : le même modèle plus léger, mais seulement avec **AMD Software: Adrenalin Edition 26.10.1** (octobre 2026) ou ultérieur.
- **Vulkan** et les processeurs Ryzen avec puce graphique Radeon demandent eux aussi Adrenalin 26.10.1 ou ultérieur.
- Windows 10 ou 11.

Sur toute autre carte graphique, les fichiers d'AMD ne proposent que FSR 3.1 : FSR 4.1 n'apparaît donc pas, et le FSR 3.1 de wkbai reste en place.

**Si FSR 4.1 n'apparaît pas :** un fichier manque ou n'est pas signé par AMD, le pilote est trop ancien ou la carte ne le prend pas en charge. wkbai garde alors FSR 3.1 ; et si FSR 4 cesse de fonctionner en cours de partie, il passe de lui-même à FSR 3.1. Pour savoir pourquoi, lancez `wkbai.exe` depuis une invite de commandes : ce qu'il y écrit indique ce que le plugin FSR 4 a trouvé.

## Netteté <!-- #sharpening -->

Quand la mise à l'échelle est activée, ou l'anticrénelage sur TAA ou FSR 3.1 : de combien l'image est rendue plus nette ensuite, de 0 (douce) à 1 (la plus nette). Par défaut 0,8.

## Filtrage anisotrope <!-- #anisotropic-filtering -->

Garde nettes les textures du sol, de l'eau et des modèles là où vous les voyez sous un angle rasant, comme sur un sol lointain : **Désactivé**, **2x**, **4x**, **8x** ou **16x** (par défaut). Prend effet après un redémarrage (ou avec la prochaine carte). **Coût :** très faible sur les cartes graphiques d'aujourd'hui.

> wkbai : l'original n'a ni anticrénelage ni mise à l'échelle ; ils sont propres à wkbai. AMD FidelityFX Super Resolution (FSR) est une technique d'AMD ; FSR 1 et 3.1 sont utilisés sous leur licence open source. Le plugin FSR 4 de wkbai est du code propre à wkbai, sous licence MIT ; les fichiers FSR 4 d'AMD appartiennent à AMD et ne font pas partie de wkbai.
