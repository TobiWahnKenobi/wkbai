---
title: 胸壁の塔
order: 10
translation-of: 5b070c719b1c
---

# 胸壁の塔

<!-- gen:facts -->
```facts
blueprint: Technological Tower Stone
```

<!-- facts:static -->
| | |
|---|---|
| 強度（建物の頑丈さ） | 700 |
| 飛び道具の攻撃 | 15（矢1本ごと） |
| 視界 | 19 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

胸壁の塔は、胸壁の一区画を塔に改築したものです（[城壁を胸壁の塔に改築](../upgrades/upgrade-to-technological-tower.md)）。強度は700で、中の部隊が外の敵を撃ちます。

## 効果 <!-- #what-it-does -->

- **駐留：** 自軍のユニットが5人まで入れます。歩兵も騎兵も農民も入れますが、攻城兵器と荷車は入れません。ユニットを選択して塔を右クリックします（[駐留](../commands/garrison.md)）。
- **射撃：** 誰かが中にいる間だけ攻撃します。中の弓兵は、それぞれ約5秒ごとに矢を放ちます。ほかの部隊は身を守れるだけで攻撃しませんが、大聖堂で[クロスボウ](../upgrades/crossbow.md)を研究すると、中にいる全員が攻撃するようになります。
- **射程とダメージ：** 射程は視界と同じです（19、約95m。高台では少し伸びます）。狙うのは敵のユニットだけで、建物は撃ちません。近い敵から順に、矢二本ごとに一つの目標を狙います。矢のダメージは15で、目標が低い所にいるほど増え、最大で倍になります。鍛冶屋で[軽歩兵の武器](../upgrades/light-infantry-iron-tipped-weapon.md)を研究すると、威力がさらに上がります。
- **命令：** [攻撃（砦）](../commands/fort-attack.md)で射程内の目標を指定します。[射撃中止](../commands/hold-fire.md)で攻撃をやめ、[自由射撃](../commands/fire-at-will.md)で再開します。
- **外に出る：** [駐留解除](../commands/ungarrison.md)で全員が外に出て、まわり10mの輪に並びます。強度が10%を切ると、中にいる全員が無傷で外へ逃げ出します。
- **城壁から改築：** 塔は、城壁の一区画を選んで研究を行い、改築したものです。まわりの城壁と同じように道をふさぎます。

## 防御 <!-- #defence -->

- **強度：** 700。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火に強く、火矢では燃えません。ただし、密偵の放火、ギリシア火、稲妻では燃えることがあります。
- **修理：** 農民が[修理](../commands/repair.md)します。費用は修理が進むにつれて少しずつ支払います（[強度と修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **由来：** [城壁を胸壁の塔に改築](../upgrades/upgrade-to-technological-tower.md)、[胸壁へのアップグレード](../upgrades/unaligned-wall-to-technological-wall.md)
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
- [攻撃（砦）](../commands/fort-attack.md)
- [駐留解除](../commands/ungarrison.md)
- [射撃中止](../commands/hold-fire.md)
- [自由射撃](../commands/fire-at-will.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 空の塔は攻撃しません。それぞれに弓兵を五人入れましょう。
- 攻め手が密集しやすい曲がり角や門の隣を塔にしましょう。
