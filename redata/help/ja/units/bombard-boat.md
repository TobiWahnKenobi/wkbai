---
title: ガレアス船
order: 10
translation-of: 83ff6c0c5633
---

# ガレアス船

<!-- gen:icon -->
![ガレアス船](game:interface/icons/characters/unaligned_bombard_boat.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Bombard Boat
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材800、金100 |
| 食料消費 | 4 |
| 耐久力 | 700 |
| 防御力 | 30（正面22、側面22、背面22） |
| 近接攻撃 | 20、2秒ごと |
| 飛び道具の攻撃 | 50、10秒ごと、射程150m |
| 建物へのダメージ | 35（1発ごと） |
| 速度 | 5 |
| 視界 | 20 (100m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

ガレアス船は最も重い軍船です。耐久力700、防御力は全面22で、大砲が10秒ごとに50（建物には35）の弾を約150m先まで撃ちます。費用は木材800、金100です。弾が尽きることはありません。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [港](../buildings/dock-wood.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- [射石砲（研究）](../upgrades/gunpowder.md)
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- なし。建物、ユニット、研究を解放しません。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [停止](../commands/halt.md)
- [射撃中止](../commands/hold-fire.md)
- [自由射撃](../commands/fire-at-will.md)
- [撃つ（射石砲）](../commands/fire-bombard.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [修理（港で）](../commands/docking.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

- **[撃つ（射石砲）](../commands/fire-bombard.md)：** ダメージ50、建物へのダメージ35、10秒ごと。着弾点から8m以内のユニットは、味方も含めて10分の1のダメージを受けます。陸の射石砲と違い、最短射程も弾数の制限もありません。
- **[修理（港で）](../commands/docking.md)：** 自分の港から25m以内にいると、毎秒10ずつ耐久力が回復します。費用は毎秒木材1です。

## 有利な相手 <!-- #strong-against -->

以下のダメージは、1撃または1発ごとの値です。研究、経験、高さ、隊形の補正は含みません。攻撃から、当たった面の防御力を引いた値です（[戦闘](../mechanics/combat.md)を参照）。

- **ほかの船：** 1発で[コルセア船](arrow-boat.md)に42、[コグ船](cog.md)の船首に25、側面に40を与えます。[火船](fire-boat.md)は2発で沈みます。
- **沿岸の町と岸の部隊：** 相手の手がまったく届かない距離から撃てます。

## 不利な相手 <!-- #weak-against -->

- **火船の群れ：** 1隻の矢は防御力越しに1本8、それが2秒ごとに3本で、しかも足が速いです。
- **遅い射撃：** 10秒ごとに1発では、動く目標をよく外します。

## ヒント <!-- #tips -->

- 海を支配し、相手の届かないところから沿岸の町を砲撃しましょう。
- コルセア船を連れていき、火船が近づく前に沈めましょう。
