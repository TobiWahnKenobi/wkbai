---
title: 傭兵
order: 10
translation-of: 8ab09b0dc874
---

# 傭兵

<!-- gen:icon -->
![傭兵](game:interface/icons/characters/unaligned_mercenary.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Mercenary
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 金20 |
| 耐久力 | 120 |
| 防御力 | 8（正面10、側面5、背面2） |
| 近接攻撃 | 25、3秒ごと |
| 速度 | 3 |
| 視界 | 3 (15m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

傭兵の費用は金だけで（[酒場](../buildings/tavern-wood.md)で金20）、食料も消費しません。食料が足りないときに重宝します。耐久力120の重歩兵で、3秒ごとに25の一撃を与え、防御力は正面10、側面5、背面2です。建物に火を付けることもできます。

## 能力 <!-- #abilities -->

- **[放火](../commands/arson.md)：** 敵の建物のそばに15秒間とどまり、火を付けます。途中で邪魔されると何も燃えません。付いたばかりの火は、すぐに強度を5削ります。そのあとも勢いを増しながら燃え続け、農民が消すまで25m以内の建物に燃え広がります。隊形にこの命令を出すと、隊形は解け、全員がそれぞれ火を付けます。

## 有利な相手 <!-- #strong-against -->

- **建物：** 放火が有効です。通常の一撃は強度を0.1しか削りませんが、火ははるかに大きな被害を与えます。
- **軽装の歩兵：** [弓兵](archer.md)や[銃兵](gunner.md)には一撃23です。

## 不利な相手 <!-- #weak-against -->

- **正規の重歩兵：** [槍兵](spearman.md)に3秒ごとに17を与えますが、槍兵は2.5秒ごとに20を返してきます。
- **騎兵：** [騎士](knight.md)の一撃は19、傭兵の反撃は13だけです。
- **[大天使](michael.md)、[アバドン](abaddon.md)、[ベヒモス](behemoth.md)：** 待機中の傭兵は逃げ出します。
- 視界が狭く（視界3）、足も遅いです（速度3）。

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
- なし。建物、ユニット、研究を解放しません。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占領](../commands/capture.md)
- [隊形に加わる](../commands/join-formation.md)
- [停止](../commands/halt.md)
- [自由攻撃](../commands/aggression.md)
- [陣地固守](../commands/passivity.md)
- [荷車を引き取る](../commands/take-cart.md)
- [闇の門に入る](../commands/enter-dark-portal.md)
- [攻城塔から城壁に登る](../commands/scale-siege-tower.md)
- [尋問](../commands/interrogate.md)
- [放火](../commands/arson.md)
- [攻撃](../commands/attack.md)
- [兵士を農民に戻す](../commands/military-unit-convert-to-peasant.md)
- [駐留](../commands/garrison.md)
- [船に乗る](../commands/board-vessel.md)
- [整列](../commands/formation.md)
- [稽古](../commands/train.md)
- [弾薬を補充](../commands/resupply.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 農場の食料ではこれ以上兵士を養えないときに、傭兵を雇いましょう。
- 軍が敵を引きつけている間に、離れた場所にある敵の建物を焼かせましょう。
- 足の速いユニットと組ませ、敵を見つけてもらいましょう。
