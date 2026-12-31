---
title: 補給馬車
order: 10
translation-of: 69f1cf69dbd0
---

# 補給馬車

<!-- gen:icon -->
![補給馬車](game:interface/icons/characters/unaligned_supply_wagon.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Supply Wagon
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料100、木材150 |
| 食料消費 | 1 |
| 耐久力 | 100 |
| 防御力 | 5（正面5、側面3.75、背面0.5） |
| 近接攻撃 | 5、2秒ごと |
| 速度 | 3.3 |
| 視界 | 5 (25m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

補給馬車は、野戦病院と弾薬車を兼ねています。自分の食料を使って周りの負傷した部隊を治療し、マナバーを補充し、資源袋を集められます。費用は食料100と木材150、耐久力は100で、足は遅めです（速度3.3）。ほかの馬車と同じく、森と岩場には入れません。矢には強く、ダメージは4分の1しか受けません。

## 能力 <!-- #abilities -->

- **[食料を配る（補給馬車）](../commands/supply.md)：** 負傷した味方のもとへ行き、1秒ごとに、30m以内の負傷した味方全員の耐久力を5（[外科術](../upgrades/surgery.md)のあとは約8）回復します。1回の治療ごとに食料1がかかります。近くに負傷者がいなくなるか、食料が尽きると止まります。攻城兵器や精霊など、治療できないユニットは飛ばします。
- **[食料を配る（隊形）](../commands/formation-supply.md)：** 自軍の隊形の一つについて、負傷した全員に同じことをします。
- **補充：** 25m以内（[兵站術](../upgrades/logistics.md)があれば50m以内）の自軍は、5秒ごとにマナが10余分に回復します。弓兵、銃兵、攻城兵器の弾薬がずっと早く戻ります。[弾薬を補充](../commands/resupply.md)の命令を受けたユニットは、補給馬車から10m以内まで歩き、そこで治療も受けます。
- **[資源袋を拾う](../commands/supply-wagon-pick-up-sack.md)：** 袋の資源を（800まで）積み、資源の置き場へ運びます。
- **護衛中：** 護衛するユニットから15m以内の負傷した味方を治療します。

## 有利な相手 <!-- #strong-against -->

- なし。戦力にはなりません（一撃5）。

## 不利な相手 <!-- #weak-against -->

- **すべての兵士：** 特に騎兵が危険です。補給馬車は格好の獲物で、重騎兵にとって最良の目標の一つと評価されています。
- **攻城兵器：** 攻城兵器にとっても最良の目標と評価されています。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [倉庫](../buildings/warehouse-stone.md)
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
- [停止](../commands/halt.md)
- [尋問](../commands/interrogate.md)
- [食料を配る（隊形）](../commands/formation-supply.md)
- [食料を配る（補給馬車）](../commands/supply.md)
- [船に乗る](../commands/board-vessel.md)
- [資源袋を拾う（補給馬車）](../commands/supply-wagon-pick-up-sack.md)
- [弾薬を補充](../commands/resupply.md)
- [資源を届ける（建物へ）](../commands/deliver-resources-to-deliverable-building.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 長い遠征では、隊形のすぐ後ろに補給馬車を置きましょう。兵士は治療のために戻らずに済み、矢も切れません。
- 食料に注意しましょう。回復する耐久力の分だけ減っていきます。
- 数人の槍兵で守りましょう。拠点から遠い所で失うと、軍は治療を受けられなくなります。
