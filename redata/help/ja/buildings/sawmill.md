---
title: 製材所
order: 10
translation-of: ab7a6f89d118
---

# 製材所

<!-- gen:icon -->
![製材所](game:interface/icons/buildings/Sawmill.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Sawmill
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材300、金25 |
| 建設時間 | 50秒 |
| 強度（建物の頑丈さ） | 400 |
| 修理費用 | 木材300、金25 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

製材所は木材の生産を高めます。風車と同じく、完成すると荘園がルネサンス天守になります。

## 効果 <!-- #what-it-does -->

- **木材が倍に：** 木こりが木材を届ける途中で40m以内を通ると、運ぶ量が倍になります。[改良型製材所](../upgrades/advanced-sawmill.md)の研究後は×2.5です。製材所を選択すると、40mの範囲が表示されます。働き手は先に製材所へ寄るので、その分時間がかかります。全体の収穫量の伸びは約四分の一です（製材所が保管場所から30mの場合）。
- **ルネサンス天守：** 風車か製材所の最初の一つが完成すると、荘園がルネサンス天守になります。
- 建てた農民は、そのままいちばん近い木を伐りに行きます。

## 防御 <!-- #defence -->

- **強度：** 400。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火矢が当たるたびに、15%の確率で燃え始めます。放っておくと火は大きくなり、やがて建物が焼け落ちます。25m以内の建物に燃え移ることもあります。農民に[火を消す](../commands/extinguish.md)よう命じましょう。
- **修理：** 農民が[修理](../commands/repair.md)します。費用は修理が進むにつれて少しずつ支払います（[強度と修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **建設するユニット：** [農民](../units/peasant.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[ギルド会館](guildhall-stone.md)
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **建設すると解放されるもの：** [天文台](observatory.md)、[砦（研究）](../upgrades/fort-wood.md)、[重騎兵：鎖の馬鎧](../upgrades/heavy-cavalry-mail-barding.md)、[重歩兵：鎖かたびら](../upgrades/heavy-infantry-chainmail.md)、[重歩兵：模様鍛接鋼](../upgrades/heavy-infantry-pattern-welded-blade.md)、[馬具](../upgrades/horse-harness.md)、[軽騎兵：鎖の馬鎧](../upgrades/light-cavalry-mail-barding.md)、[軽騎兵：鋼の穂先](../upgrades/light-cavalry-steel-tipped-weapon.md)、[軽歩兵：硬化革鎧](../upgrades/light-infantry-hardened-leather-armour.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- 固有の命令はありません。
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 大学で[改良型製材所](../upgrades/advanced-sawmill.md)を研究すれば、さらに増えます。
- 森と、木材を届ける建物の間に建てましょう。
