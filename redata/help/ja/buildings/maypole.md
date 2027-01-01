---
title: メイポール
order: 10
translation-of: 1adf2ed8a6d9
---

# メイポール

<!-- gen:icon -->
![メイポール](game:interface/icons/buildings/Pagan_Maypole.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Maypole
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材150 |
| 建設時間 | 30秒 |
| 強度（建物の頑丈さ） | 200 |
| 修理費用 | 木材150 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

メイポールは、異教の道で最初に建てる建物です。蛮族を雇えるようになり、聖なる森を建てられるようになります。建てると異教の道に入り、帝国の建物とユニットは使えなくなります。

## 効果 <!-- #what-it-does -->

- **踊り：** 農民は資源を七回届けるごとに一休みします。その帰り道、50m以内に自分か同盟者のメイポールがあれば立ち寄って踊り、それからは1.5倍の速さで畑を耕すようになります（[教会とメイポール](../mechanics/peasants-and-work.md#church-and-maypole)）。メイポールを選択すると、50mの範囲が表示されます。
- **解放されるもの：** 蛮族と聖なる森。

## 防御 <!-- #defence -->

- **強度：** 200。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火矢が当たるたびに、15%の確率で燃え始めます。放っておくと火は大きくなり、やがて建物が焼け落ちます。25m以内の建物に燃え移ることもあります。農民に[火を消す](../commands/extinguish.md)よう命じましょう。
- **修理：** 農民が[修理](../commands/repair.md)します。費用は修理が進むにつれて少しずつ支払います（[強度と修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **建設するユニット：** [農民](../units/peasant.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[村](village-wood.md)
- 異教または中立の陣営のみ。[教会](church-stone.md)を建てる（帝国の道）とボタンは消えます。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **建設すると解放されるもの：** [蛮族](../units/barbarian.md)、[聖なる森](temple.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- 固有の命令はありません。
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- よく考えてから建てましょう。その試合では、もう帝国の道に進めなくなります。
- 農場に囲まれた場所に建てましょう。踊りの効果がいちばん大きいのは、畑を耕す農民です。
