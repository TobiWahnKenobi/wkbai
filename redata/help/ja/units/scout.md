---
title: 斥候
order: 10
translation-of: f238741e37e9
---

# 斥候

<!-- gen:icon -->
![斥候](game:interface/icons/characters/unaligned_scout.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Scout
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料60 |
| 食料消費 | 1 |
| 耐久力 | 50 |
| 防御力 | 5（正面1、側面0、背面0） |
| 近接攻撃 | 4、2秒ごと |
| 速度 | 8 |
| 視界 | 20 (100m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

斥候の仕事は探索です。足が速く（速度8）、100m先まで見えます（視界20）。これは歩兵と騎兵の中で最も遠い値です。ただし、耐久力は50、一撃は4しかありません。[交易所](../buildings/trading-post.md)で訓練し、費用は食料60です。ほかのユニットには登れない山の斜面も登れます。

## 能力 <!-- #abilities -->

- **[偵察](../commands/recon.md)：** 斥候が自分の判断で探索し、敵の拠点のうち最も調べていない所へ向かいます。敵の塔、砦、城門、本拠地、弓兵、軽騎兵に初めて見つかると、100m退いて別の道を試し、怖い目に遭った場所を避けるようになります。耐久力が半分を切ると、補給馬車か修道院があれば、治療のために戻ります。
- **[探索をやめる](../commands/stop-recon.md)：** 再び自分で操作できるようになります。
- **警告：** 探索中でなければ、敵の兵士を見つけるたびに警報を鳴らします。密偵の変装は見破れません。
- **[望遠鏡](../upgrades/telescope.md)：** この研究（[天文台](../buildings/observatory.md)で金100）のあと、立ち止まった斥候は望遠鏡を構え、2倍の200m先まで見えるようになります。

## 有利な相手 <!-- #strong-against -->

- なし。戦力にはなりません。

## 不利な相手 <!-- #weak-against -->

- **すべての敵：** 軽騎兵にとって理想の目標と評価されているうえ、足も斥候より速いです。
- **塔：** 耐久力が50しかないので、近くでは長くもちません。
- [大天使](michael.md)、[アバドン](abaddon.md)、[ベヒモス](behemoth.md)が来ると、待機中の斥候は逃げ出します。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [交易所](../buildings/trading-post.md)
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
- [荷車を引き取る](../commands/take-cart.md)
- [停止](../commands/halt.md)
- [闇の門に入る](../commands/enter-dark-portal.md)
- [尋問](../commands/interrogate.md)
- [攻撃](../commands/attack.md)
- [兵士を農民に戻す](../commands/military-unit-convert-to-peasant.md)
- [駐留](../commands/garrison.md)
- [船に乗る](../commands/board-vessel.md)
- [攻城塔から城壁に登る](../commands/scale-siege-tower.md)
- [偵察](../commands/recon.md)
- [探索をやめる](../commands/stop-recon.md)
- [稽古](../commands/train.md)
- [弾薬を補充](../commands/resupply.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [逃走](../commands/run-away.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 序盤に[偵察](../commands/recon.md)に出し、敵がどこに建物を建てているか探りましょう。
- 望遠鏡があれば、敵の進路に近い丘の上に斥候を置くだけで、安上がりな見張りになります。
- 国境の近くに1人残しておけば、攻撃を知らせてくれます。
