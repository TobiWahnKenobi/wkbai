---
title: 木柵の門
order: 10
translation-of: ae471a0b742f
---

# 木柵の門

<!-- gen:icon -->
![木柵の門](game:interface/icons/buildings/Stockade_gatehouse.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Stockade Gatehouse Closed
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材600 |
| 建設時間 | 20秒 |
| 強度（建物の頑丈さ） | 50 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

木柵の門は、木柵に設ける門です。開いていれば自軍のユニットが通れます。敵を入れたくないときは閉じましょう。

## 効果 <!-- #what-it-does -->

- **城壁の扉：** 開いていれば（[開く（木柵の門）](../commands/open-stockade-gatehouse.md)）自軍の部隊が通り抜けられます。閉じていれば（[閉じる（木柵の門）](../commands/close-stockade-gatehouse.md)）城壁と同じように道をふさぎます。
- **攻撃はしません。** 兵を駐留させることもできません。隣の城壁を塔に改築して守りましょう。

## 防御 <!-- #defence -->

- **強度：** 50。まわりの柵よりもろく、攻め手が真っ先に狙います。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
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
- [開く（木柵の門）](../commands/open-stockade-gatehouse.md)
- [閉じる（木柵の門）](../commands/close-stockade-gatehouse.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 開け閉めには[開く（木柵の門）](../commands/open-stockade-gatehouse.md)と[閉じる（木柵の門）](../commands/close-stockade-gatehouse.md)を使います。
