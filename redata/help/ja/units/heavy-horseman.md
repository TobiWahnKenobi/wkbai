---
title: バトルライダー
order: 10
translation-of: 2cb1fefe3fc3
---

# バトルライダー

<!-- gen:icon -->
![バトルライダー](game:interface/icons/characters/pagan_heavy_horseman.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Heavy Horseman
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料100、木材40 |
| 食料消費 | 2 |
| 耐久力 | 150 |
| 防御力 | 12（正面10、側面5、背面0） |
| 近接攻撃 | 29、2.5秒ごと |
| 速度 | 8.5 |
| 視界 | 3 (15m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

バトルライダーは異教の重騎兵です。耐久力150、防御力は正面10、側面5、背面0で、速度8.5で走り、29の一撃を与えます。費用は食料100、木材40です。[聖なる森](../buildings/temple.md)か[ウィッカーマン](../buildings/wickerman.md)が必要で、帝国の道では訓練できません。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [厩舎](../buildings/stables.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[聖なる森](../buildings/temple.md)
- 異教または中立の陣営のみ。[教会](../buildings/church-stone.md)を建てる（帝国の道）とボタンは消えます。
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
- [闇の門に入る](../commands/enter-dark-portal.md)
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
- **[ウィッカーマン](../buildings/wickerman.md)：** 完成すると、持っているバトルライダーがすべて[ウォーライダー](heavy-horseman-upgrade.md)になり、新しく訓練するものもウォーライダーとして現れます。
- 待機中は[アバドン](abaddon.md)と[ベヒモス](behemoth.md)から逃げ出します。

## 有利な相手 <!-- #strong-against -->

以下のダメージは、1撃または1発ごとの値です。研究、経験、高さ、隊形の補正は含みません。攻撃から、当たった面の防御力を引いた値です（[戦闘](../mechanics/combat.md)を参照）。

- **射撃部隊：** 一撃で弓兵や銃兵に27、[暁の女狩人](pagan-archer.md)に26を与え、2撃ずつで倒せます。
- **攻城兵器：** マンゴネルや射石砲に一撃24です。兵器はバトルライダーに不利と評価されています。
- **側面と背面：** [重装兵](pikeman.md)の側面には23、背面には28です。

## 不利な相手 <!-- #weak-against -->

- **正面のパイクと槍：** [重装兵](pikeman.md)は25、[帝国パイク兵](man-at-arms.md)は28を与えてきます。くさび形でないかぎり、正面からは一撃で離脱します。
- **背後からの飛び道具：** 背面の防御力は0なので、背中に当たった矢は15がそのまま通ります。
- **軽騎兵：** バトルライダーに有利と評価されていて、速すぎて追いつけません。

## ヒント <!-- #tips -->

- 敵の射撃部隊と側面に突撃し、最初の一撃はくさび形で与えましょう。
- 乱戦に立たせたままにしてはいけません。引き上げて、もう一度突撃しましょう。
- ウィッカーマンを建てれば、騎兵を一度にすべてアップグレードできます。
