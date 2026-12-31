---
title: 武器庫
order: 10
translation-of: 48c1c23307fa
---

# 武器庫

<!-- gen:icon -->
![武器庫](game:interface/icons/buildings/armoury.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Armoury Stone
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材300、金50 |
| 建設時間 | 70秒 |
| 強度（建物の頑丈さ） | 800 |
| 修理費用 | 木材300、金50 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

武器庫では工兵と攻城兵器を訓練できます。マンゴネル、射石砲、爆薬荷車のほか、帝国の道では戦象も加わります。建てるには兵舎が必要です。

## 効果 <!-- #what-it-does -->

- **訓練：** 工兵と攻城兵器（下の一覧を参照）。
- **研究：** [爆薬地雷](../upgrades/explosive-mine.md)。工兵が[爆薬地雷](explosive-mine.md)を埋められるようになります。
- **弾薬の補充：** 25m以内にいる自軍と同盟者の弓兵、銃兵、攻城兵器など、弾薬を使う部隊は、約5秒ごとに弾薬を10ずつ補充します。[兵站術](../upgrades/logistics.md)の研究後は50m以内に広がります。

## 防御 <!-- #defence -->

- **強度：** 800。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火矢が当たるたびに、5%の確率で燃え始めます。放っておくと火は大きくなり、やがて建物が焼け落ちます。25m以内の建物に燃え移ることもあります。農民に[火を消す](../commands/extinguish.md)よう命じましょう。
- **修理：** 農民が[修理](../commands/repair.md)します。費用は修理が進むにつれて少しずつ支払います（[強度と修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **建設するユニット：** [農民](../units/peasant.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[兵舎](barracks-stone.md)
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **訓練できるもの：** [工兵](../units/sapper.md)、[マンゴネル](../units/mangonel.md)、[射石砲](../units/bombard.md)、[帝国戦象](../units/war-elephant.md)、[爆薬荷車](../units/explosive-cart.md)
- **ここで研究できるもの：** [爆薬地雷](../upgrades/explosive-mine.md)
- **建設すると解放されるもの：** [キャラック船](../units/mangonel-boat.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [工兵を探す](../commands/sapper-locator.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- ここで工兵を訓練しておけば、戦場で破城槌、攻城塔、トレビュシェットを造れます。
- 攻城兵器をそばに置いておくと、弾薬が補充されます。
- [爆薬地雷](../upgrades/explosive-mine.md)はここで研究します。
