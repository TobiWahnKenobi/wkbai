---
title: 工兵
order: 10
translation-of: 873e65f8e7b7
---

# 工兵

<!-- gen:icon -->
![工兵](game:interface/icons/characters/unaligned_sapper.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Sapper
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料150、金25 |
| 食料消費 | 1 |
| 耐久力 | 100 |
| 防御力 | 5（正面5、側面3.75、背面0.5） |
| 近接攻撃 | 15、2秒ごと |
| 建物へのダメージ | 20（1撃ごと） |
| 速度 | 4 |
| 視界 | 5 (25m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

工兵は軍の技術者です。攻城兵器（[破城槌](battering-ram.md)、[攻城塔](siege-tower.md)、[トレビュシェット](trebuchet.md)、[ロケット発射台](rocket-launcher.md)）、木製の[杭柵](../buildings/palings.md)、[訓練用の人形](../buildings/training-dummy.md)、爆薬地雷を作り、戦場で兵器を修理します。[武器庫](../buildings/armoury-stone.md)で訓練し、費用は食料150と金25、耐久力は100です。工兵自身の一撃も、建物の強度を20削ります。

## 能力 <!-- #abilities -->

- **爆薬地雷：** [爆薬地雷](../upgrades/explosive-mine.md)の研究（武器庫で金100）のあと、工兵1人につき1個の[地雷](../buildings/explosive-mine.md)を、無料で0.5秒で仕掛けられます。新しく仕掛けると古い地雷は消え、工兵が死んでも消えます。
- **[地雷を起爆](../commands/detonate-mine.md)：** 工兵が、地雷まで続く導火線に火を付けます。爆発は敵味方を問わず30m以内のすべてのユニットと建物に及び、中心では耐久力480、強度300まで、離れるほど小さいダメージを与えます。そのあと、工兵は次の地雷を仕掛けられます。
- **[地雷を解除](../commands/defuse-mine.md)：** どの地雷でも、そばで5秒かければ取り除けます。
- **[修理（ユニット）](../commands/repair-character.md)：** 攻城兵器、荷車、船を直します。木材1につき耐久力3ずつです。
- **[修理（工兵）](../commands/sapper-repair.md)：** 自分の杭柵の建設を速めます。
- **杭柵**（木材20、建設5秒）は、どのユニットも越えられない柵です。目の前に杭柵があると、弓兵は敵が来ても散兵戦で後退しません。

## 有利な相手 <!-- #strong-against -->

- **城壁と建物：** 作った兵器と地雷で攻めます。
- **密集した部隊：** 地雷の上を通ったところを狙います。

## 不利な相手 <!-- #weak-against -->

- **すべての兵士：** 工兵の耐久力は100、防御力は5です。
- **地雷の近くの味方：** 爆発は誰も容赦しません。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [武器庫](../buildings/armoury-stone.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 訓練する建物と費用のほかに条件はありません。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **建設できるもの：** [爆薬地雷](../buildings/explosive-mine.md)、[訓練用の人形](../buildings/training-dummy.md)、[杭柵](../buildings/palings.md)、[破城槌](battering-ram.md)、[攻城塔](siege-tower.md)、[トレビュシェット](trebuchet.md)、[ロケット発射台](rocket-launcher.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占領](../commands/capture.md)
- [地雷を起爆](../commands/detonate-mine.md)
- [地雷を解除](../commands/defuse-mine.md)
- [停止](../commands/halt.md)
- [闇の門に入る](../commands/enter-dark-portal.md)
- [修理（ユニット）](../commands/repair-character.md)
- [尋問](../commands/interrogate.md)
- [攻撃](../commands/attack.md)
- [攻城塔から城壁に登る](../commands/scale-siege-tower.md)
- [建設](../commands/build.md)
- [荷車を引き取る](../commands/take-cart.md)
- [修理（工兵）](../commands/sapper-repair.md)
- [建設を完了](../commands/finish-building.md)
- [城壁を完成](../commands/finish-wall.md)
- [城壁を修理](../commands/repair-wall.md)
- [兵士を農民に戻す](../commands/military-unit-convert-to-peasant.md)
- [駐留](../commands/garrison.md)
- [船に乗る](../commands/board-vessel.md)
- [弾薬を補充](../commands/resupply.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 工兵を軍に同行させましょう。攻城兵器は、破りたい城壁のすぐ近くで、その場で作れます。
- 門や狭い通り道に地雷を仕掛け、自軍を30mより遠くへ下げ、敵が上に来たら起爆しましょう。
- 弓兵を杭柵で囲めば、騎兵は近づけません。
