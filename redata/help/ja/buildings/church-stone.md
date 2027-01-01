---
title: 教会
order: 10
translation-of: 154c2afb317b
---

# 教会

<!-- gen:icon -->
![教会](game:interface/icons/buildings/church_stone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Church Stone
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材250 |
| 建設時間 | 40秒 |
| 強度（建物の頑丈さ） | 500 |
| 修理費用 | 木材275 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

教会は、帝国の道で最初に建てる建物です。司祭を訓練でき、農民や兵士をかくまえます。建てると帝国の道に入り、異教の建物とユニットは使えなくなります。

## 効果 <!-- #what-it-does -->

- **祈り：** 農民は資源を七回届けるごとに一休みします。その帰り道、50m以内に自分か同盟者の教会があれば立ち寄って祈り、それからは一度に10ではなく12を運ぶようになります（[教会とメイポール](../mechanics/peasants-and-work.md#church-and-maypole)）。教会を選択すると、50mの範囲が表示されます。
- **信仰心：** [司祭](../units/priest.md)、[司教](../units/bishop.md)、[異端審問官](../units/inquisitor.md)のいずれか一人に、教会で[祈り](../commands/pray-at-church.md)を命じましょう。そこで祈った農民は、それぞれ13、14、15を運ぶようになります。
- **避難所：** 自軍のユニットが20人まで入れます。中から攻撃はしません。鐘を鳴らすと、ここが空きのあるいちばん近い建物なら、農民が逃げ込みます。
- **訓練：** 司祭。

## 防御 <!-- #defence -->

- **強度：** 500。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火矢が当たるたびに、7.5%の確率で燃え始めます。放っておくと火は大きくなり、やがて建物が焼け落ちます。25m以内の建物に燃え移ることもあります。農民に[火を消す](../commands/extinguish.md)よう命じましょう。
- **修理：** 農民が[修理](../commands/repair.md)します。費用は修理が進むにつれて少しずつ支払います（[強度と修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **建設するユニット：** [農民](../units/peasant.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[村](village-wood.md)
- 帝国または中立の陣営のみ。[メイポール](maypole.md)を建てる（異教の道）とボタンは消えます。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **訓練できるもの：** [司祭](../units/priest.md)
- **建設すると解放されるもの：** [修道院](monastery.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [駐留解除](../commands/ungarrison.md)
- [近接兵の駐留解除](../commands/ungarrison-hand-to-hand-units.md)
- [司祭を探す](../commands/priest-locator.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- よく考えてから建てましょう。その試合では、もう異教の道に進めなくなります。
- 農民の仕事場の近くに建てましょう。休みの日の通り道になります。
- 司教がそこで祈っていれば、訪れた農民は一度に運ぶ量がさらに二つ増えます。
- 修道院を建てられるようになります。
