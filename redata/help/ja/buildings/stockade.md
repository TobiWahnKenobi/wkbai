---
title: 木柵
order: 10
translation-of: e7ef95f71f2a
---

# 木柵

<!-- gen:icon -->
![木柵](game:interface/icons/buildings/Stockade.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Stockade
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材30 |
| 建設時間 | 5秒 |
| 強度（建物の頑丈さ） | 100 |
| 修理費用 | 木材30 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

木柵は最初の城壁です。木の柵なので安く（木材30）すぐに建ちますが、もろいのが難点です（強度100）。[強化城壁へのアップグレード](../upgrades/stockade-to-unaligned-wall.md)を研究すると、代わりに石の城壁を建てられます。

## 効果 <!-- #what-it-does -->

- **都市とともに拡大：** 都市の建物を新しく建てるたびに、木柵がその建物を囲むように外へ広がります（[建物の配置](../mechanics/buildings-and-construction.md#placing-a-building)）。
- **道をふさぐ：** 敵は城壁を破るか、門から入るしかありません。
- **石造りに変化：** [強化城壁へのアップグレード](../upgrades/stockade-to-unaligned-wall.md)を研究すると、石の城壁になります。

## 防御 <!-- #defence -->

- **強度：** 100。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火矢が当たるたびに、30%の確率で燃え始めます。放っておくと火は大きくなり、やがて建物が焼け落ちます。25m以内の建物に燃え移ることもあります。農民に[火を消す](../commands/extinguish.md)よう命じましょう。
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
- 新しいものはありません。ユニットの訓練も研究もできません。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- 固有の命令はありません。
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 右ボタンのドラッグで一列に建てられます。列から外れる方へドラッグすると、角を曲がれます（[城壁の建て方](../controls/building-placement.md#laying-a-wall)）。
- 自軍のユニットが通れるように、列の途中に[門](stockade-gatehouse-closed.md)を設けましょう。
- 燃えやすいので、敵が火矢を手に入れる前に石の城壁を研究しましょう。
