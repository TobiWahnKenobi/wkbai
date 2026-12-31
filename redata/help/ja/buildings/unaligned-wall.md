---
title: 強化城壁
order: 10
translation-of: 0daa2534f086
---

# 強化城壁

<!-- gen:facts -->
```facts
blueprint: Unaligned Wall
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材30 |
| 建設時間 | 10秒 |
| 強度（建物の頑丈さ） | 500 |
| 修理費用 | 木材25 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

石造りの強化城壁は、[強化城壁へのアップグレード](../upgrades/stockade-to-unaligned-wall.md)を研究すると、木柵の代わりに建てられます。強度は一区画につき500で、すでにある木柵も石に変わります。区画ごとに塔へ改築できます。

## 効果 <!-- #what-it-does -->

- **道をふさぐ：** 敵は城壁を破るか、門から入るしかありません。
- **塔：** 一区画を選択し、[城壁を強化塔に改築](../upgrades/upgrade-to-unaligned-tower.md)を使うと、弓兵五人が入れる塔になります。
- **次の段階：** [胸壁へのアップグレード](../upgrades/unaligned-wall-to-technological-wall.md)で、さらに頑丈な城壁に建て替わります。

## 防御 <!-- #defence -->

- **強度：** 500。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **修理：** 農民が[修理](../commands/repair.md)します。費用は修理が進むにつれて少しずつ支払います（[強度と修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **建設するユニット：** [農民](../units/peasant.md)
- **由来：** [強化城壁へのアップグレード](../upgrades/stockade-to-unaligned-wall.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- [強化城壁へのアップグレード](../upgrades/stockade-to-unaligned-wall.md)または[胸壁へのアップグレード](../upgrades/unaligned-wall-to-technological-wall.md)
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **ここで研究できるもの：** [城壁を強化塔に改築](../upgrades/upgrade-to-unaligned-tower.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- 固有の命令はありません。
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 曲がり角や門のそばの城壁には、[城壁を強化塔に改築](../upgrades/upgrade-to-unaligned-tower.md)を使いましょう。
