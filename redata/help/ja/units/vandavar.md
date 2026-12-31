---
title: ヴァンダヴァー蛮族
order: 10
translation-of: f63b9591a00c
---

# ヴァンダヴァー蛮族

<!-- gen:icon -->
![ヴァンダヴァー蛮族](game:interface/icons/characters/pagan_vandavar_barbarian.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Vandavar
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料80 |
| 食料消費 | 1 |
| 耐久力 | 120 |
| 防御力 | 10（正面5、側面2、背面0） |
| 近接攻撃 | 27、1.5秒ごと |
| 速度 | 3 |
| 視界 | 6 (30m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

ヴァンダヴァー蛮族は、[交易所](../buildings/trading-post.md)で訓練する異教の略奪者です。[聖なる森](../buildings/temple.md)があれば、食料80で訓練できます。耐久力120で、1.5秒ごとに27の素早い一撃を与えます。ただし防御力は低く（正面5、側面2、背面なし）、隊形は組めません。略奪と放火が仕事です。

## 能力 <!-- #abilities -->

- **[略奪](../commands/plunder.md)：** 敵の[村](../buildings/village-wood.md)、倉庫、荘園で、5秒ごとに資源を1ずつ奪います。金、木材、食料の順です。村ではその村の蓄えを、倉庫と荘園では敵の備蓄全体から奪います。何も残っていなければ、建物に火を付けます。捨てられた荷車からも略奪できます。
- **[放火](../commands/arson.md)：** 建物のそばに15秒間とどまり、火を付けます。
- **[資源袋を拾う](../commands/vandavar-pick-up-sack.md)：** 袋の資源は、運んで帰らなくても直接自分の備蓄に入ります。
- **荷を奪う：** 資源を運んでいる働き手を倒すと、その荷は直接自分のものになります。

## 有利な相手 <!-- #strong-against -->

- **農民と荷車：** 農民に一撃26を与え、四撃で倒します。
- **近接戦での弓兵と銃兵：** 一撃25を、ほとんどの兵士の2倍の速さで繰り出します。
- **守りのない村と倉庫：** 略奪と火で攻めます。

## 不利な相手 <!-- #weak-against -->

- **重騎兵：** [騎士](knight.md)の一撃は24で、受けるのは15です。
- **隊形を組んだ槍とパイク：** [重装兵](pikeman.md)の一撃は30です。
- **飛び道具：** 正面でも、[暁の女狩人](pagan-archer.md)や[銃兵](gunner.md)から1発15を受けます。
- [大天使](michael.md)、[アバドン](abaddon.md)、[ベヒモス](behemoth.md)が来ると、待機中のヴァンダヴァー蛮族は逃げ出します。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [交易所](../buildings/trading-post.md)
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
- [略奪](../commands/plunder.md)
- [停止](../commands/halt.md)
- [闇の門に入る](../commands/enter-dark-portal.md)
- [尋問](../commands/interrogate.md)
- [放火](../commands/arson.md)
- [攻撃](../commands/attack.md)
- [駐留](../commands/garrison.md)
- [船に乗る](../commands/board-vessel.md)
- [稽古](../commands/train.md)
- [資源袋を拾う（ヴァンダヴァー蛮族）](../commands/vandavar-pick-up-sack.md)
- [弾薬を補充](../commands/resupply.md)
- [攻城塔から城壁に登る](../commands/scale-siege-tower.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 敵の軍ではなく、離れた場所にある村や農場を襲いましょう。
- 荘園か倉庫を略奪すれば、敵の備蓄全体から、金を先に奪えます。
- 耐久力120では本職の兵士相手に長くもちません。襲ったらすぐ引き揚げましょう。
