---
title: 槍兵
order: 10
translation-of: d8aee7b1220e
---

# 槍兵

<!-- gen:icon -->
![槍兵](game:interface/icons/characters/unaligned_spearman.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Spearman
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料60 |
| 食料消費 | 1 |
| 耐久力 | 120 |
| 防御力 | 13（正面8、側面4、背面1） |
| 近接攻撃 | 30、2.5秒ごと |
| 速度 | 3.6 |
| 視界 | 3 (15m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

槍兵は、最も安い正規の兵士です。[兵舎](../buildings/barracks-stone.md)で食料60、研究は不要です。耐久力120、2.5秒ごとに30の一撃、防御力は正面8、側面4、背面1。重歩兵で、戦列を保ち、騎兵を食い止めるのが役目です。

## 有利な相手 <!-- #strong-against -->

- **正面からの重騎兵：** [騎士](knight.md)は槍兵の正面に21（29 − 8）、槍兵は騎士に18（30 − 12）を与えます。[バトルライダー](heavy-horseman.md)には一撃20です。
- **隊形への騎兵の突撃：** 隊形を組んだ重歩兵の正面に突っ込んだ重騎兵は、くさび形で攻撃しない限り、一撃のあと馬が棒立ちになり、25～35m離れていきます。そのため、隊形を組んだ槍の戦列は騎兵の突撃を何度でもくじきます。
- **槍が届いた攻城兵器：** [マンゴネル](mangonel.md)の正面の防御力は5なので、一撃25です。
- ゲームの評価でも、重歩兵にとって最良の目標は騎兵と破城槌です。その上では[攻撃カーソル](../mechanics/combat.md#unit-classes)が緑になります。

## 不利な相手 <!-- #weak-against -->

- **射撃部隊：** 軽騎兵にとって、槍兵は理想の目標と評価されています。[騎乗の女狩人](pagan-mounted-bowoman.md)と[竜騎兵](mounted-hand-gunner.md)は3倍も速く（速度3.6に対し12）、18～20の矢や銃弾で、正面でも10～12、背面なら17～19を与えます。
- **より重装備の歩兵：** [重装兵](pikeman.md)は槍兵に27を与え、受けるのは18だけです。
- **側面と背面：** 防御力は側面4、背面1。背後からの騎士の一撃は28です。
- **範囲ダメージ：** マンゴネルやトレビュシェットの石弾は8m以内の全員を傷つけるので、密集した槍兵は1発ごとに人数を減らします。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [兵舎](../buildings/barracks-stone.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 訓練する建物と費用のほかに条件はありません。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- なし。建物、ユニット、研究を解放しません。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占領](../commands/capture.md)
- [荷車を引き取る](../commands/take-cart.md)
- [隊形に加わる](../commands/join-formation.md)
- [停止](../commands/halt.md)
- [自由攻撃](../commands/aggression.md)
- [陣地固守](../commands/passivity.md)
- [闇の門に入る](../commands/enter-dark-portal.md)
- [尋問](../commands/interrogate.md)
- [攻撃](../commands/attack.md)
- [駐留](../commands/garrison.md)
- [兵士を農民に戻す](../commands/military-unit-convert-to-peasant.md)
- [船に乗る](../commands/board-vessel.md)
- [稽古](../commands/train.md)
- [整列](../commands/formation.md)
- [攻城塔から城壁に登る](../commands/scale-siege-tower.md)
- [弾薬を補充](../commands/resupply.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 槍兵は[横隊](../commands/formation.md)にして、敵の騎兵のほうへ向けましょう。横隊は攻撃と防御力を5分の1上げ（[隊形](../mechanics/formations.md#bonuses)）、突撃してきた騎兵を正面で跳ね返します。
- 弓兵が相手なら円陣を組みましょう。円陣の重歩兵は、飛び道具のダメージが30%減ります。
- 序盤に使いましょう。後半は、[重装兵](pikeman.md)や[暁の女戦士](pagan-spearwoman.md)が同じ役目をよりうまく果たします。
- 槍兵を倒すには、騎乗の弓兵で射るか、側面を突きましょう。
