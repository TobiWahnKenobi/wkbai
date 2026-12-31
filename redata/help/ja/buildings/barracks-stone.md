---
title: 兵舎
order: 10
translation-of: d4eb925cfa12
---

# 兵舎

<!-- gen:icon -->
![兵舎](game:interface/icons/buildings/barracksstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Barracks Stone
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材200 |
| 建設時間 | 50秒 |
| 強度（建物の頑丈さ） | 600 |
| 修理費用 | 木材200 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

兵舎では歩兵を訓練できます。最初から訓練できるのは弓兵と槍兵で、研究を進めると重装兵、帝国パイク兵、帝国弓兵、銃兵が加わります。武器庫、訓練用の人形、監視塔、砦も建てられるようになります。

## 効果 <!-- #what-it-does -->

- **訓練：** 歩兵を予約した順に一人ずつ訓練します（下の一覧を参照）。
- **弾薬の補充：** 25m以内にいる自軍と同盟者の弓兵、銃兵、攻城兵器など、弾薬を使う部隊は、約5秒ごとに弾薬を10ずつ補充します。[兵站術](../upgrades/logistics.md)の研究後は50m以内に広がります。
- **集合地点：** [訓練用の人形](training-dummy.md)に設定すると、新兵がすぐに稽古を始めます。

## 防御 <!-- #defence -->

- **強度：** 600。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火矢が当たるたびに、2.5%の確率で燃え始めます。放っておくと火は大きくなり、やがて建物が焼け落ちます。25m以内の建物に燃え移ることもあります。農民に[火を消す](../commands/extinguish.md)よう命じましょう。
- **修理：** 農民が[修理](../commands/repair.md)します。費用は修理が進むにつれて少しずつ支払います（[強度と修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **建設するユニット：** [農民](../units/peasant.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 費用のほかに条件はありません。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **訓練できるもの：** [弓兵](../units/archer.md)、[槍兵](../units/spearman.md)、[重装兵](../units/pikeman.md)、[帝国弓兵](../units/celestial-archer.md)、[帝国パイク兵](../units/man-at-arms.md)、[銃兵](../units/gunner.md)、[銃剣兵](../units/gunner-bayonet.md)
- **建設すると解放されるもの：** [武器庫](armoury-stone.md)、[砦](fort-wood.md)、[訓練用の人形](training-dummy.md)、[監視塔](watch-tower.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- 固有の命令はありません。
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 早めに建てましょう。弓兵と槍兵が数人いるだけで、序盤の襲撃を防ぎやすくなります。
- 弓兵が戦う場所のそばに建てましょう。矢が補充されます。
- 訓練用の人形を二、三体そばに置けば、新兵全員が少し経験を積めます。
