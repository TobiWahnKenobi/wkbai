---
title: 普通の農場
order: 10
translation-of: 4dd7492659b8
---

# 普通の農場

<!-- gen:icon -->
![普通の農場](game:interface/icons/buildings/farms.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Standard Farm
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材50 |
| 建設時間 | 15秒 |
| 強度（建物の頑丈さ） | 100 |
| 修理費用 | 木材50 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

農場は食料の源です。農民が畑を耕します。兵士は誰もが食料を消費するので、養える軍の大きさは畑で働く農民の数で決まります。肥沃な土地では多く、やせた土地では少なく取れます。

## 効果 <!-- #what-it-does -->

- **農民は一人：** 一つの農場で一度に働ける農民は一人だけです。二人目は、空いているいちばん近い農場へ行きます。
- **土地しだい：** 肥沃な土地に建てると肥沃な農場（鍬を一回振るごとに食料1.5）、やせた土地ではやせた農場（0.5）になります（[農場と土地](../mechanics/resources.md#farms-and-the-ground)）。
- **食料供給：** 畑で働く農民一人が、軍の食料消費のうち4をまかないます。農業の研究でさらに増えます（[食料供給](../mechanics/population-and-food.md#the-food-support)）。
- **風車：** 農民の帰り道から40m以内に[風車](windmill.md)があると、運ぶ量が倍になります。農場を選択すると、自分の風車の届く範囲が表示されます。
- **矢は上を通過：** 飛び道具をさえぎりません。

## 防御 <!-- #defence -->

- **強度：** 100。畑は燃えやすく、建て直すのも簡単です。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火矢が当たるたびに、20%の確率で燃え始めます。放っておくと火は大きくなり、やがて建物が焼け落ちます。25m以内の建物に燃え移ることもあります。農民に[火を消す](../commands/extinguish.md)よう命じましょう。
- **修理：** 農民が[修理](../commands/repair.md)します。費用は修理が進むにつれて少しずつ支払います（[強度と修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **建設するユニット：** [農民](../units/peasant.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[村](village-wood.md)
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- 新しいものはありません。ユニットの訓練も研究もできません。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- 固有の命令はありません。
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 食料消費に気をつけましょう。食料が赤字になる新しいユニットは、訓練を断られるか、警告が出ます。
- ギルド会館の農業の研究（[重い犂](../upgrades/heavy-plough.md)、[馬具](../upgrades/horse-harness.md)、[輪作](../upgrades/crop-rotation.md)）で、農民一人が養える数が増えます。
