---
title: 密偵
order: 10
translation-of: 878aab0f2c28
---

# 密偵

<!-- gen:icon -->
![密偵](game:interface/icons/characters/unaligned_spy.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Spy
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料100、金50 |
| 食料消費 | 1 |
| 耐久力 | 120 |
| 防御力 | 5（正面5、側面3.75、背面0.5） |
| 近接攻撃 | 15、2秒ごと |
| 速度 | 3 |
| 視界 | 10 (50m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

密偵は敵陣の奥で働きます。農民に変装して歩き回り、荷車に潜み、建物に火を付け、城門を爆破し、敵の農民を味方に引き入れます。[酒場](../buildings/tavern-wood.md)で訓練し、費用は食料100と金50です。耐久力は120、50m先まで見えますが、戦いの腕は農民並みです（一撃15、防御力5）。

## 能力 <!-- #abilities -->

- **変装：** 敵には常に農民に見え、敵の兵士が自分から攻撃してくることはありません。敵の[司祭](priest.md)か司教（25m）、異端審問官（70m）、女大祭司（30m）、大ドルイド（35m）、密偵（50m）に見られると正体が暴かれ、全員から攻撃されます。そのどれもが視界からいなくなると、再び変装します。斥候と塔には見破られません。くわしくは[変装と密偵](../mechanics/disguises-and-spies.md)へ。
- **[荷車に乗る](../commands/enter-cart.md)：** 荷車1台に1人だけ潜み、見つからずに運ばれていきます。荷車が荷を届けるか壊されると降ります。4秒ごとに、荷車のいる場所が一瞬見えます。
- **[城門を爆破](../commands/blow-open-gates.md)：** 敵の城門のそばに10秒間とどまると、門を一気に破壊します。
- **[歩兵を探る](../commands/spy-on-infantry.md)：** 敵の兵舎か戦士の館のそばに5秒間とどまると、そのプレイヤーの全歩兵が短い間マップに表示されます。
- **[放火](../commands/arson.md)：** 敵の建物のそばに15秒間とどまると、火を付けます。
- **[聖なる伝道](../commands/start-mission.md)：** 自分の[修道院](../buildings/monastery.md)があると使えます。20秒ごとに、25m以内で最も近い敵の農民が密偵と祈りに来て、修道院へ歩いていき、自軍の[弓兵](archer.md)、[従騎士](mounted-spearman.md)、[槍兵](spearman.md)のどれかになります（人口上限に達していない間）。[敵の農民の改宗をやめる](../commands/stop-mission.md)で終わります。

## 有利な相手 <!-- #strong-against -->

- **城門と建物：** 刃ではなく策を使って攻めます。
- **敵の農民：** 伝道で自軍の兵士に変えます。

## 不利な相手 <!-- #weak-against -->

- **聖職者と術者：** 正体を暴かれると、次はどの兵士も敵になります。
- 正面から戦えば、ほとんどの相手に負けます。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [酒場](../buildings/tavern-wood.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 訓練する建物と費用のほかに条件はありません。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **変化・召喚するもの：** [弓兵](archer.md)、[従騎士](mounted-spearman.md)、[槍兵](spearman.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占領](../commands/capture.md)
- [荷車を引き取る](../commands/take-cart.md)
- [荷車に乗る](../commands/enter-cart.md)
- [停止](../commands/halt.md)
- [城門を爆破](../commands/blow-open-gates.md)
- [歩兵を探る](../commands/spy-on-infantry.md)
- [尋問](../commands/interrogate.md)
- [放火](../commands/arson.md)
- [攻撃](../commands/attack.md)
- [船に乗る](../commands/board-vessel.md)
- [駐留](../commands/garrison.md)
- [弾薬を補充](../commands/resupply.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
- [聖なる伝道](../commands/start-mission.md)
- [敵の農民の改宗をやめる](../commands/stop-mission.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 自軍が着くのに合わせて、[城門を爆破](../commands/blow-open-gates.md)で敵の門を開けましょう。
- 荷車で敵の町に入り、荷が届いたらそっと抜け出しましょう。
- 密偵を送り込む前に、敵の司祭がいないか確かめましょう。1人に見られるだけで正体が暴かれます。
- 自分の司祭と密偵は、敵の密偵の正体を暴きます。兵舎と門の近くに1人置きましょう。
