---
title: 砦
order: 10
translation-of: 10908c932ed4
---

# 砦

<!-- gen:icon -->
![砦](game:interface/icons/buildings/Fortwood.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Fort Wood
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材700、金70 |
| 建設時間 | 40秒 |
| 強度（建物の頑丈さ） | 400 |
| 飛び道具の攻撃 | 15（矢1本ごと） |
| 修理費用 | 木材700、金70 |
| 視界 | 18 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

砦は、十人が入れる木造の拠点です。兵を駐留させるとまわりの敵を撃ち、弓兵の弾薬も補充します。建てるには、ギルド会館の[砦（研究）](../upgrades/fort-wood.md)と兵舎が必要です。石造りの[聖なる砦](fort-stone.md)に建て替えることもできます。

## 効果 <!-- #what-it-does -->

- **駐留：** 自軍のユニットが10人まで入れます。歩兵も騎兵も農民も入れますが、攻城兵器と荷車は入れません。ユニットを選択して砦を右クリックします（[駐留](../commands/garrison.md)）。
- **射撃：** 誰かが中にいる間だけ攻撃します。中の弓兵は約5秒ごとに矢を放ち、銃兵は弾を撃ちます（ダメージ25）。ほかの部隊は身を守れるだけで攻撃しませんが、大聖堂で[クロスボウ](../upgrades/crossbow.md)を研究すると、中にいる全員が攻撃するようになります。
- **射程とダメージ：** 射程は視界と同じです（18、約90m。高台では少し伸びます）。狙うのは敵のユニットだけで、建物は撃ちません。近い敵から順に、二発ごとに一つの目標を狙います。矢のダメージは15で、目標が低い所にいるほど増え、最大で倍になります。鍛冶屋で[軽歩兵の武器](../upgrades/light-infantry-iron-tipped-weapon.md)を研究すると、威力がさらに上がります。
- **命令：** [攻撃（砦）](../commands/fort-attack.md)で射程内の目標を指定します。[射撃中止](../commands/hold-fire.md)で攻撃をやめ、[自由射撃](../commands/fire-at-will.md)で再開します。
- **外に出る：** [駐留解除](../commands/ungarrison.md)で全員が外に出て、まわり10mの輪に並びます。[近接兵の駐留解除](../commands/ungarrison-hand-to-hand-units.md)では、射撃しない兵だけが出ます。強度が10%を切ると、中にいる全員が無傷で外へ逃げ出します。
- **弾薬の補充：** 25m以内にいる自軍と同盟者の弓兵、銃兵、攻城兵器など、弾薬を使う部隊は、約5秒ごとに弾薬を10ずつ補充します。[兵站術](../upgrades/logistics.md)の研究後は50m以内に広がります。
- **アップグレード：** [神の盾](../upgrades/masonry.md)の研究後に、[聖なる砦へのアップグレード](../upgrades/upgrade-to-stone-fort.md)ができます。定員は20、強度は900になります。

## 防御 <!-- #defence -->

- **強度：** 400。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火矢が当たるたびに、7.5%の確率で燃え始めます。放っておくと火は大きくなり、やがて建物が焼け落ちます。25m以内の建物に燃え移ることもあります。農民に[火を消す](../commands/extinguish.md)よう命じましょう。
- **修理：** 農民が[修理](../commands/repair.md)します。費用は修理が進むにつれて少しずつ支払います（[強度と修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **建設するユニット：** [農民](../units/peasant.md)
- **由来：** [監視塔を砦に改築](../upgrades/upgrade-to-wooden-fort.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- [砦（研究）](../upgrades/fort-wood.md)
- 建設：[兵舎](barracks-stone.md)
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **ここで研究できるもの：** [聖なる砦へのアップグレード](../upgrades/upgrade-to-stone-fort.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [攻撃（砦）](../commands/fort-attack.md)
- [駐留解除](../commands/ungarrison.md)
- [近接兵の駐留解除](../commands/ungarrison-hand-to-hand-units.md)
- [射撃中止](../commands/hold-fire.md)
- [自由射撃](../commands/fire-at-will.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 弓兵か銃兵を入れましょう。ほかの部隊は、クロスボウを研究するまで身を守れるだけです。
- 弓兵が十人いれば、5秒ごとに五つの目標へ十本の矢を放ちます。
- そばで戦う弓兵と攻城兵器は、弾薬が切れません。
- [神の盾](../upgrades/masonry.md)を研究したら、[聖なる砦へのアップグレード](../upgrades/upgrade-to-stone-fort.md)を行いましょう。
