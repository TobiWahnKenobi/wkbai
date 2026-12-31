---
title: 城塁の門
order: 10
translation-of: aa5c5ff63a69
---

# 城塁の門

<!-- gen:facts -->
```facts
blueprint: Celestial Gatehouse Closed
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材600 |
| 建設時間 | 20秒 |
| 強度（建物の頑丈さ） | 900 |
| 視界 | 19 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

城塁の門は、城塁に設ける門です。強度は900です。自軍のユニットが通るときは開き、閉じていれば道をふさぎます。

## 効果 <!-- #what-it-does -->

- **城壁の扉：** 開いていれば（[開く](../commands/open-celestial-gatehouse.md)）自軍の部隊が通り抜けられます。閉じていれば（[閉じる](../commands/close-celestial-gatehouse.md)）城壁と同じように道をふさぎます。
- **攻撃はしません。** 兵を駐留させることもできません。隣の城壁を塔に改築して守りましょう。

## 防御 <!-- #defence -->

- **強度：** 900。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **修理：** 農民が[修理](../commands/repair.md)します。費用は修理が進むにつれて少しずつ支払います（[強度と修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **建設するユニット：** [農民](../units/peasant.md)
- **由来：** [城塁へのアップグレード](../upgrades/technological-wall-to-celestial-wall.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- [城塁へのアップグレード](../upgrades/technological-wall-to-celestial-wall.md)
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- 新しいものはありません。ユニットの訓練も研究もできません。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [開く（城塁の門）](../commands/open-celestial-gatehouse.md)
- [閉じる（城塁の門）](../commands/close-celestial-gatehouse.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 敵が近くにいるときは閉じておきましょう。
- 両隣の城壁を城塁の塔に改築しましょう。
