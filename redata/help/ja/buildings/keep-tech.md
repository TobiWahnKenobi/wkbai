---
title: ルネサンス天守
order: 10
translation-of: 5c5b2620f6d7
---

# ルネサンス天守

<!-- gen:facts -->
```facts
blueprint: Keep_Tech
```

<!-- facts:static -->
| | |
|---|---|
| 強度（建物の頑丈さ） | 1500 |
| 飛び道具の攻撃 | 15（矢1本ごと） |
| 修理費用 | 木材750、金150 |
| 視界 | 10 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

ルネサンス天守は荘園の第二段階です。風車か製材所が完成すると、荘園が自動的にこの天守になります。荘園より頑丈で（強度1500）、引き続き農民と荷車を訓練でき、鍛冶屋の第二段階の研究が解放されます。

## 効果 <!-- #what-it-does -->

- **専属の弓兵：** 中に四人の弓兵が住んでいて、それぞれ約5秒ごとに矢を放ちます。射程は視界と同じです（10、約50m。高台では少し伸びます）。狙うのは敵のユニットだけで、建物は撃ちません。近い敵から順に、矢二本ごとに一つの目標を狙います。矢のダメージは15で、目標が低い所にいるほど増え、最大で倍になります。鍛冶屋で[軽歩兵の武器](../upgrades/light-infantry-iron-tipped-weapon.md)を研究すると、威力がさらに上がります。
- **農民の避難所：** 定員は50です。[避難（鐘を鳴らす）](../commands/ring-bell.md)を使うと、農民は全員、200m以内で空きのあるいちばん近い建物に逃げ込みます。[避難（農民を呼び戻す）](../commands/recall-peasants.md)で元の仕事に戻ります。兵士は中に入れません（入れるのはアルトスだけです）。[クロスボウ](../upgrades/crossbow.md)の研究後は、避難中の農民も含め、中にいる全員が矢を放ちます。
- **資源の保管：** 農民と荷車がここに資源を届けると、そのまま備蓄に加わります。敵に破壊されると、備蓄の一部を奪われます（[資源袋と損失](../mechanics/resources.md#sacks-and-losses)）。
- **民兵：** [全農民を民兵に徴集](../commands/conscript-all-peasants.md)で農民全員が一斉に武器を取り、[全民兵を復員](../commands/demob-all-militia.md)で仕事に戻ります。
- **弾薬の補充：** 25m以内にいる自軍と同盟者の弓兵、銃兵、攻城兵器など、弾薬を使う部隊は、約5秒ごとに弾薬を10ずつ補充します。[兵站術](../upgrades/logistics.md)の研究後は50m以内に広がります。
- **陥落間近：** 強度が10%を切ると、中にいる全員が無傷で外へ逃げ出します。

## 防御 <!-- #defence -->

- **強度：** 1500。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火矢が当たるたびに、2.5%の確率で燃え始めます。放っておくと火は大きくなり、やがて建物が焼け落ちます。25m以内の建物に燃え移ることもあります。農民に[火を消す](../commands/extinguish.md)よう命じましょう。
- **修理：** 農民が[修理](../commands/repair.md)します。費用は修理が進むにつれて少しずつ支払います（[強度と修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **由来：** 建設：[製材所](sawmill.md)、建設：[風車](windmill.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 費用のほかに条件はありません。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **訓練できるもの：** [農民](../units/peasant.md)、[荷車](../units/cart.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [攻撃（砦）](../commands/fort-attack.md)
- [駐留解除](../commands/ungarrison.md)
- [射撃中止](../commands/hold-fire.md)
- [自由射撃](../commands/fire-at-will.md)
- [避難（鐘を鳴らす）](../commands/ring-bell.md)
- [避難（農民を呼び戻す）](../commands/recall-peasants.md)
- [全農民を民兵に徴集](../commands/conscript-all-peasants.md)
- [全民兵を復員](../commands/demob-all-militia.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 襲撃を受けたら、[避難（鐘を鳴らす）](../commands/ring-bell.md)で農民を避難させましょう。
- 荘園と違い、近くの弓兵と攻城兵器の弾薬を補充します。
- 荘園の第二段階が必要な研究が、ここで選べるようになります。
