---
title: ウィッカーマン
order: 10
translation-of: f4f051f0717f
---

# ウィッカーマン

<!-- gen:icon -->
![ウィッカーマン](game:interface/icons/buildings/wickerman.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Wickerman
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材1000、金100 |
| 建設時間 | 200秒 |
| 強度（建物の頑丈さ） | 500 |
| 修理費用 | 木材1000、金300 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

ウィッカーマンは、純粋な異教の道の頂点です。建てると、バトルライダーがウォーライダーに、暁の女狩人が太陽の女狩人になり、太陽の戦士が解放されます。さらに[アバドンの召喚](../upgrades/sacrifice-for-abaddon.md)で、悪魔の王を呼び出せるようになります。

## 効果 <!-- #what-it-does -->

- **完成すると：** バトルライダーはウォーライダーに、暁の女狩人は太陽の女狩人になり、太陽の戦士が解放されます。
- **アバドン：** [アバドンの召喚](../upgrades/sacrifice-for-abaddon.md)（600秒）を行うと、悪魔の王[アバドン](../units/abaddon.md)が現れます。
- **生け贄：** 儀式の進行中に農民を選択し、聖なる森を右クリックします（[ウィッカーマンの生贄](../commands/wickerman-sacrifice.md)）。農民を一人火に捧げるごとに、残り時間が10秒縮まります。
- **異教宮殿：** 完成すると、城が異教宮殿になります。

## 防御 <!-- #defence -->

- **強度：** 500。わらの巨人なので、もろくて燃えやすい建物です。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火矢が当たるたびに、30%の確率で燃え始めます。放っておくと火は大きくなり、やがて建物が焼け落ちます。25m以内の建物に燃え移ることもあります。農民に[火を消す](../commands/extinguish.md)よう命じましょう。
- **修理：** 農民が[修理](../commands/repair.md)します。費用は修理が進むにつれて少しずつ支払います（[強度と修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **建設するユニット：** [農民](../units/peasant.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[月の神殿](black-mass.md)
- 異教または中立の陣営のみ。[教会](church-stone.md)を建てる（帝国の道）とボタンは消えます。
- ウィッカーマンの道を選ぶと表示されます。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **ここで研究できるもの：** [アバドンの召喚](../upgrades/sacrifice-for-abaddon.md)
- **建設すると解放されるもの：** [アバドンの召喚](../upgrades/sacrifice-for-abaddon.md)、[ベヒモス](../units/behemoth.md)、[ウォーライダー](../units/heavy-horseman-upgrade.md)、[蜘蛛の悪魔](../units/horde-spewer.md)、[太陽の女狩人](../units/pagan-archer-upgrade.md)、[太陽の戦士](../units/pagan-pikeman.md)
- **完成すると変化・召喚するもの：** [アバドン](../units/abaddon.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- 固有の命令はありません。
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 費用は木材1000と金100、建設には200秒かかります。完成するまで守りましょう。
- 建てた後は、銃兵、射石砲、銀行、大学が使えなくなります。
