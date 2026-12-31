---
title: 銃剣兵
order: 10
translation-of: a1362943de18
---

# 銃剣兵

<!-- gen:icon -->
![銃剣兵](game:interface/icons/characters/tech_gunner.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Gunner Bayonet
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料100、金15 |
| 食料消費 | 1 |
| 耐久力 | 80 |
| 防御力 | 6（正面10、側面5、背面2） |
| 近接攻撃 | 35、3秒ごと |
| 建物へのダメージ | 1（1発ごと） |
| 速度 | 4.5 |
| 視界 | 14 (70m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

[銃剣](../upgrades/upgrade-to-bayonet.md)を研究すると（[写字室](../buildings/scriptorium.md)または[大学](../buildings/university.md)、180秒）、[銃兵](gunner.md)はすべて銃剣兵になります。射撃は銃兵と同じですが、耐久力は50ではなく80、正面の防御力は5です。銃剣を付けると重歩兵になります。射撃はできませんが、3秒ごとに35の一撃で近接戦を行い、正面の防御力は10です。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [兵舎](../buildings/barracks-stone.md)
- **由来：** [銃兵](gunner.md)、[銃剣](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- [銃剣](../upgrades/upgrade-to-bayonet.md)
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
- [整列](../commands/formation.md)
- [銃剣を外す](../commands/convert-to-gunner.md)
- [稽古](../commands/train.md)
- [攻城塔から城壁に登る](../commands/scale-siege-tower.md)
- [弾薬を補充](../commands/resupply.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
- [射撃中止](../commands/hold-fire.md)
- [自由射撃](../commands/fire-at-will.md)
- [陣地固守（隊形）](../commands/hold-ground.md)
- [散兵戦](../commands/skirmish-mode.md)
- [撃つ（銃弾）](../commands/fire-bullet.md)
- [銃剣を付ける](../commands/convert-to-bayonet.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

- **マスケット銃（銃剣なし）：** [撃つ（銃弾）](../commands/fire-bullet.md)が使えます。約4秒ごとにダメージ20、射程70m、16発で、目標がはっきり見えている必要があります。銃弾は矢への防御力を貫きます。
- **[銃剣を付ける](../commands/convert-to-bayonet.md)：** 銃剣を取り付けます。重歩兵として戦い、射撃はできなくなります。
- **[銃剣を外す](../commands/convert-to-gunner.md)：** 銃剣を外し、また撃てるようにします。
- 切り替えには、装填の動作と同じだけ時間がかかります。

## 有利な相手 <!-- #strong-against -->

以下のダメージは、1撃または1発ごとの値です。研究、経験、高さ、隊形の補正は含みません。攻撃から、当たった面の防御力を引いた値です（[戦闘](../mechanics/combat.md)を参照）。

- **重騎兵（銃剣あり）：** 騎士の正面に一撃23を与え、騎士からは19しか受けません。ゲームの評価では重騎兵に有利で、隊形を組んでいるところへ正面から攻めてきた重騎兵は離脱します。
- **攻城兵器と聖職者（銃剣なし）：** 普通の銃兵と同じく、矢がまったく効かない相手に1発15を与えます。

## 不利な相手 <!-- #weak-against -->

- **飛び道具（銃剣あり）：** 撃ち返せなくなります。ゲームの評価では、弓兵と騎乗の弓兵は銃剣兵に有利です。
- **軽騎兵：** 投槍兵と騎乗の弓兵は距離を保ってきます。
- **長い乱戦での本物の重歩兵：** [重装兵](pikeman.md)の一撃は25を与えます。

## ヒント <!-- #tips -->

- 敵が近づくあいだは撃ち、騎兵が迫ったら銃剣を付けましょう。銃兵のまま蹴散らされてはいけません。
- 騎兵が去ったら銃剣を外しましょう。銃兵は刃より弾のほうが役に立ちます。
