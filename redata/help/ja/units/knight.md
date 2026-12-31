---
title: 騎士
order: 10
translation-of: ae699ce3f9f5
---

# 騎士

<!-- gen:icon -->
![騎士](game:interface/icons/characters/unaligned_knight.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Knight
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料100、金15 |
| 食料消費 | 2 |
| 耐久力 | 180 |
| 防御力 | 14（正面12、側面5、背面1） |
| 近接攻撃 | 29、2.5秒ごと |
| 速度 | 8.5 |
| 視界 | 4 (20m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

騎士は帝国の重騎兵です。耐久力180、防御力は正面12、側面5、背面1で、速度8.5で走り、29の一撃を与えます。費用は食料100、金15で、[騎士道](../upgrades/chivalry.md)か[大天使像](../buildings/michael-statue.md)が必要です。

![くさび形で敵の弓兵に突撃する騎士](shot:gamedata-knight-charge)

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [厩舎](../buildings/stables.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- [騎士道](../upgrades/chivalry.md)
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
- [駐留](../commands/garrison.md)
- [兵士を農民に戻す](../commands/military-unit-convert-to-peasant.md)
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
- **[荷車を引き取る](../commands/take-cart.md)：** 御者が殺された荷車を自分のものにできます。
- **[大天使像](../buildings/michael-statue.md)：** 完成すると、持っている騎士がすべて[帝国騎士](celestial-knight.md)になります。

## 有利な相手 <!-- #strong-against -->

以下のダメージは、1撃または1発ごとの値です。研究、経験、高さ、隊形の補正は含みません。攻撃から、当たった面の防御力を引いた値です（[戦闘](../mechanics/combat.md)を参照）。

- **射撃部隊：** 弓兵や銃兵に一撃27で、2撃ずつで倒せます。正面から受けるのは矢で3、銃弾で8です。
- **攻城兵器：** マンゴネルや射石砲に一撃24です。兵器は重騎兵に不利と評価されています。
- **歩兵の側面と背面：** [重装兵](pikeman.md)の側面には23、背面には28です。

## 不利な相手 <!-- #weak-against -->

- **正面のパイクと槍：** [重装兵](pikeman.md)は23、[帝国パイク兵](man-at-arms.md)は26、[太陽の戦士](pagan-pikeman.md)は28を与えてきます。くさび形で攻めないかぎり、正面からは一撃で離脱します。ゲームの評価では、パイク兵、槍兵、民兵は重騎兵に有利です。
- **軽騎兵：** 投槍兵と騎乗の弓兵は騎士に有利と評価されていて、速すぎて追いつけません。
- **乱戦で足が止まること：** 背面の防御力は1です。

## ヒント <!-- #tips -->

- 弓兵、攻城兵器、歩兵の側面に突撃しましょう。パイクの戦列の正面は避けます。
- 突撃の前にくさび形を組みましょう。最初の一撃が3倍のダメージになります。
- 背面の防御力は1です。乱戦で足が止まったら、引き上げてもう一度突撃しましょう。
