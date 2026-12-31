---
title: うめく群れ
order: 10
translation-of: 80269b601531
---

# うめく群れ

<!-- gen:icon -->
![うめく群れ](game:interface/icons/characters/pagan_gibbering_horde.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Gibbering Horde
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料30 |
| 食料消費 | 2 |
| 耐久力 | 40 |
| 防御力 | 5（正面4、側面2、背面0） |
| 近接攻撃 | 30、2.5秒ごと |
| 速度 | 5 |
| 視界 | 6 (30m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

うめく群れは[環状列石](../buildings/henge.md)から現れる安い異教の生き物です。食料30、耐久力40、防御力は正面4、背面0ですが、2.5秒ごとに30の一撃を与えます。[女大祭司](high-priestess.md)が敵ユニットをこの群れに変えることもできます。うめく群れは、大地を食い荒らして増えていきます。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [環状列石](../buildings/henge.md)
- **由来：** [うめく群れへの変身の術](../commands/summon-gibbering-horde.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 異教または中立の陣営のみ。[教会](../buildings/church-stone.md)を建てる（帝国の道）とボタンは消えます。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- なし。建物、ユニット、研究を解放しません。
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占領](../commands/capture.md)
- [停止](../commands/halt.md)
- [闇の門に入る](../commands/enter-dark-portal.md)
- [尋問](../commands/interrogate.md)
- [攻撃](../commands/attack.md)
- [むさぼり食う](../commands/devour.md)
- [駐留](../commands/garrison.md)
- [船に乗る](../commands/board-vessel.md)
- [弾薬を補充](../commands/resupply.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## 能力 <!-- #abilities -->

- **[むさぼり食う](../commands/devour.md)：** 木、農場、岩場、金鉱を、3秒ごとに少しずつ食べます。価値が最も高いのは金で、農場と岩、木と続きます。40ポイントたまり（マナバーで分かります）、人口上限に空きがあれば、新しい群れが分かれ、100m以内の最も近い食べ物へ向かいます。食べても傷は治りません。
- **悪魔：** 聖なる炎のダメージが2倍になり、[悪魔祓い](../commands/exorcism.md)も効きます。

## 有利な相手 <!-- #strong-against -->

以下のダメージは、1撃または1発ごとの値です。研究、経験、高さ、隊形の補正は含みません。攻撃から、当たった面の防御力を引いた値です（[戦闘](../mechanics/combat.md)を参照）。

- **安くて高いダメージ：** 一撃30で、弓兵に28、騎士の正面に18、背面に29です。
- **攻城兵器と孤立した騎兵：** ゲームの評価では、どちらにも有利です。
- **敵の経済：** 放っておかれた群れは農場、森、鉱床を食べ、増え続けます。

## 不利な相手 <!-- #weak-against -->

- **攻撃してくるものすべて：** 耐久力は40です。騎士は2撃（1撃25）で倒し、矢は11を与えます。
- **軽騎兵：** 投槍兵と騎乗の弓兵に射倒されます。ゲームの評価でも、うめく群れに有利です。
- **[異端審問官](inquisitor.md)：** 聖なる炎は56を与えます。

## ヒント <!-- #tips -->

- 数をそろえて敵にぶつけ、攻撃を引き受けさせているあいだに主力を進めましょう。
- 拠点の近くで何体かに金や農場を食べさせ、ただで数を増やしましょう。
- うめく群れが相手なら、土地を食べている群れを、分かれる前に早く狩りましょう。
