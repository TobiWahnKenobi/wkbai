---
title: 月の神殿
order: 10
translation-of: 33b52d1b0bfd
---

# 月の神殿

<!-- gen:icon -->
![月の神殿](game:interface/icons/buildings/blackmass.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Black Mass
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材800、金200 |
| 建設時間 | 80秒 |
| 強度（建物の頑丈さ） | 1000 |
| 修理費用 | 木材800、金200 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

月の神殿では大ドルイドを訓練し、[フォモール族を召喚](../upgrades/sacrifice-for-the-formorians.md)、[亡霊軍](../upgrades/ghost-army.md)、[狂気の呪文](../upgrades/charm-of-madness.md)を研究できます。完成すると天守が異教城になり、戦士の館、秘術院、ウィッカーマンを建てられるようになります。

## 効果 <!-- #what-it-does -->

- **訓練と研究：** 大ドルイドの訓練と、フォモール族、亡霊軍、狂気の呪文の研究（下の一覧を参照）。
- **マナ：** 1.9秒ごとに2ずつ、最大300までたまります（空から約5分）。[狂気の呪文](../commands/charm-of-madness.md)は300すべてを使います。
- **生け贄：** 儀式の進行中に農民を選択し、神殿を右クリックします（[ウィッカーマンの生贄](../commands/wickerman-sacrifice.md)）。農民を一人火に捧げるごとに、残り時間が10秒縮まります。[フォモール族を召喚](../upgrades/sacrifice-for-the-formorians.md)にかかる時間は300秒です。
- **異教城：** 完成すると、天守が異教城になります。

## 防御 <!-- #defence -->

- **強度：** 1000。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火矢が当たるたびに、5%の確率で燃え始めます。放っておくと火は大きくなり、やがて建物が焼け落ちます。25m以内の建物に燃え移ることもあります。農民に[火を消す](../commands/extinguish.md)よう命じましょう。
- **修理：** 農民が[修理](../commands/repair.md)します。費用は修理が進むにつれて少しずつ支払います（[強度と修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **建設するユニット：** [農民](../units/peasant.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[聖なる森](temple.md)
- 異教または中立の陣営のみ。[教会](church-stone.md)を建てる（帝国の道）とボタンは消えます。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **訓練できるもの：** [大ドルイド](../units/arch-druid.md)
- **ここで研究できるもの：** [フォモール族を召喚](../upgrades/sacrifice-for-the-formorians.md)、[亡霊軍](../upgrades/ghost-army.md)、[狂気の呪文](../upgrades/charm-of-madness.md)
- **建設すると解放されるもの：** [秘術院](arcanum.md)、[戦士の館](hall-of-warriors.md)、[ウィッカーマン](wickerman.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [狂気の呪文](../commands/charm-of-madness.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- [狂気の呪文](../commands/charm-of-madness.md)は、研究が済めばこの建物から直接唱えられます。
