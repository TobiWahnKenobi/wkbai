---
title: 帝国騎士
order: 10
translation-of: 46abe3c9fdba
---

# 帝国騎士

<!-- gen:icon -->
![帝国騎士](game:interface/icons/characters/Celestial_Knight.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Celestial Knight
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料100、金10 |
| 食料消費 | 2 |
| 耐久力 | 160 |
| 防御力 | 16（正面16、側面8、背面3） |
| 近接攻撃 | 34、2.5秒ごと |
| 速度 | 8.5 |
| 視界 | 4 (20m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

帝国騎士は、純粋な帝国の道の騎士です。[大天使像](../buildings/michael-statue.md)が完成すると、駐留中や船の上も含めて、持っている[騎士](knight.md)がすべて帝国騎士になります。そのあと訓練する騎士も、帝国騎士として現れます。騎士と比べると、耐久力は180ではなく160ですが、正面の防御力は12ではなく16、一撃は29ではなく34で、費用の金は15ではなく10です。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [厩舎](../buildings/stables.md)
- **由来：** [騎士](knight.md)、建設：[大天使像](../buildings/michael-statue.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[大天使像](../buildings/michael-statue.md)
- 帝国または中立の陣営のみ。[メイポール](../buildings/maypole.md)を建てる（異教の道）とボタンは消えます。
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
- [尋問](../commands/interrogate.md)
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

## 能力 <!-- #abilities -->

- **くさび形：** [くさび形](../mechanics/formations.md)では、それぞれの騎兵の最初の一撃が3倍のダメージになります。
- **離脱：** くさび形でないときに、隊形を組んだ重歩兵を正面から攻撃すると、一撃のあと離脱し、25～35m離れます。
- ほかに特別な能力はありません。

## 有利な相手 <!-- #strong-against -->

以下のダメージは、1撃または1発ごとの値です。研究、経験、高さ、隊形の補正は含みません。攻撃から、当たった面の防御力を引いた値です（[戦闘](../mechanics/combat.md)を参照）。

- **射撃部隊：** 弓兵や銃兵には一撃32で、2撃ずつで倒せます。正面から受けるのは矢で1、銃弾で4だけです。
- **攻城兵器：** マンゴネルには一撃29です。どの兵器も重騎兵に不利と評価されています。
- **歩兵の側面と背面：** [重装兵](pikeman.md)の側面には28、背面には33です。

## 不利な相手 <!-- #weak-against -->

- **正面のパイクと槍：** [重装兵](pikeman.md)は19、[太陽の戦士](pagan-pikeman.md)は24を与えてきます。くさび形で攻めないかぎり、正面からは一撃で離脱します。ゲームの評価では、パイク兵、槍兵、民兵は重騎兵に有利です。
- **軽騎兵：** 投槍兵と騎乗の弓兵は帝国騎士に有利と評価されていて、しかも追いつけません。
- **乱戦で足が止まること：** 背面の防御力は3です。

## ヒント <!-- #tips -->

- 騎士と同じように使いましょう。側面と射撃部隊に突撃し、最初の一撃にはくさび形を使います。
- 長引く乱戦からは引き上げ、もう一度突撃しましょう。
