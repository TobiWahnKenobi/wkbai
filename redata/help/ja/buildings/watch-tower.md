---
title: 監視塔
order: 10
translation-of: f804f876f2a9
---

# 監視塔

<!-- gen:icon -->
![監視塔](game:interface/icons/buildings/pagan_watchtower.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Watch Tower
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材400 |
| 建設時間 | 15秒 |
| 強度（建物の頑丈さ） | 150 |
| 飛び道具の攻撃 | 18（矢1本ごと） |
| 修理費用 | 木材400 |
| 視界 | 15 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

監視塔は、一つだけで建つ木造の見張り塔です。遠くまで見え、敵が来ると知らせます。部隊を入れれば敵を撃ちます。建てるには兵舎が必要です。[砦](fort-wood.md)にアップグレードすることもできます。

## 効果 <!-- #what-it-does -->

- **駐留：** 自軍のユニットが5人まで入れます。歩兵も騎兵も農民も入れますが、攻城兵器と荷車は入れません。ユニットを選択して塔を右クリックします（[駐留](../commands/garrison.md)）。
- **射撃：** 誰かが中にいる間だけ攻撃します。中の弓兵は約5秒ごとに矢を放ち、銃兵は弾を撃ちます（ダメージ28）。ほかの部隊は身を守れるだけで攻撃しませんが、大聖堂で[クロスボウ](../upgrades/crossbow.md)を研究すると、中にいる全員が攻撃するようになります。
- **射程とダメージ：** 射程は視界と同じです（15、約75m。高台では少し伸びます）。狙うのは敵のユニットだけで、建物は撃ちません。近い敵から順に、二発ごとに一つの目標を狙います。矢のダメージは18で、目標が低い所にいるほど増え、最大で倍になります。鍛冶屋で[軽歩兵の武器](../upgrades/light-infantry-iron-tipped-weapon.md)を研究すると、威力がさらに上がります。
- **命令：** [攻撃（砦）](../commands/fort-attack.md)で射程内の目標を指定します。[射撃中止](../commands/hold-fire.md)で攻撃をやめ、[自由射撃](../commands/fire-at-will.md)で再開します。
- **外に出る：** [駐留解除](../commands/ungarrison.md)で全員が外に出て、まわり10mの輪に並びます。[近接兵の駐留解除](../commands/ungarrison-hand-to-hand-units.md)では、射撃しない兵だけが出ます。強度が10%を切ると、中にいる全員が無傷で外へ逃げ出します。
- **弾薬の補充：** 25m以内にいる自軍と同盟者の弓兵、銃兵、攻城兵器など、弾薬を使う部隊は、約5秒ごとに弾薬を10ずつ補充します。[兵站術](../upgrades/logistics.md)の研究後は50m以内に広がります。
- **見張り：** 敵を見つけると、斥候と同じように知らせます。
- **アップグレード：** ギルド会館で[砦（研究）](../upgrades/fort-wood.md)が済んでいれば、[監視塔を砦に改築](../upgrades/upgrade-to-wooden-fort.md)で[砦](fort-wood.md)になります（定員10、強度も向上）。

## 防御 <!-- #defence -->

- **強度：** 150。拠点としてはもろく、攻城兵器の攻撃を数発受けると崩れます。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火矢が当たるたびに、7.5%の確率で燃え始めます。放っておくと火は大きくなり、やがて建物が焼け落ちます。25m以内の建物に燃え移ることもあります。農民に[火を消す](../commands/extinguish.md)よう命じましょう。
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
- **ここで研究できるもの：** [監視塔を砦に改築](../upgrades/upgrade-to-wooden-fort.md)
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

- 空の監視塔は攻撃しません。弓兵を五人入れましょう。
- 離れた村へ続く道のそれぞれに一つずつ建てましょう。早めの警告が時間を稼ぎます。
- 高台に建てましょう。視界も射程も伸び、矢の威力も上がります。
- ギルド会館で砦を研究したら、[監視塔を砦に改築](../upgrades/upgrade-to-wooden-fort.md)しましょう。
