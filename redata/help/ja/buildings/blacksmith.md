---
title: 鍛冶屋
order: 10
translation-of: f6dd90177e1f
---

# 鍛冶屋

<!-- gen:icon -->
![鍛冶屋](game:interface/icons/buildings/Blacksmith.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Blacksmith
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材200、金50 |
| 建設時間 | 60秒 |
| 強度（建物の頑丈さ） | 500 |
| 修理費用 | 木材300、金100 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

鍛冶屋では、重歩兵、軽歩兵、重騎兵、軽騎兵のすべてについて、武器と防具を強化できます。どの系統も三段階あり、二段階目には荘園の第二段階（天守）、三段階目には第三段階（城）が必要です。

## 効果 <!-- #what-it-does -->

- **研究：** 重歩兵、軽歩兵、重騎兵、軽騎兵それぞれの武器と防具を三段階（下の一覧を参照）。二段階目以降は、天守と城ができるまで研究できません。
- **塔にも有効：** 軽歩兵の武器を研究すると、荘園、砦、監視塔、城壁の塔が放つ矢も鋭くなります。

## 防御 <!-- #defence -->

- **強度：** 500。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火矢が当たるたびに、10%の確率で燃え始めます。放っておくと火は大きくなり、やがて建物が焼け落ちます。25m以内の建物に燃え移ることもあります。農民に[火を消す](../commands/extinguish.md)よう命じましょう。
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
- **ここで研究できるもの：** [重騎兵：蹄鉄](../upgrades/horse-shoe.md)、[重騎兵：あぶみ](../upgrades/stirrup.md)、[重騎兵：軍馬](../upgrades/warhorse.md)、[重騎兵：革の馬鎧](../upgrades/heavy-cavalry-leather-barding.md)、[重騎兵：鎖の馬鎧](../upgrades/heavy-cavalry-mail-barding.md)、[重騎兵：板金の馬鎧](../upgrades/heavy-cavalry-plate-barding.md)、[重歩兵：鎖かたびら](../upgrades/heavy-infantry-chainmail.md)、[重歩兵：鱗鎧](../upgrades/heavy-infantry-scalemail.md)、[重歩兵：板金鎧](../upgrades/heavy-infantry-plate-armour.md)、[重歩兵：ダマスカス鋼](../upgrades/heavy-infantry-damascene-blade.md)、[重歩兵：模様鍛接鋼](../upgrades/heavy-infantry-pattern-welded-blade.md)、[重歩兵：焼き戻し鋼](../upgrades/heavy-infantry-tempered-steel-blade.md)、[軽騎兵：鉄の穂先](../upgrades/light-cavalry-iron-tipped-weapon.md)、[軽騎兵：鋼の穂先](../upgrades/light-cavalry-steel-tipped-weapon.md)、[軽騎兵：徹甲の穂先](../upgrades/light-cavalry-armour-piercing-weapon.md)、[軽騎兵：綿入れ鎧](../upgrades/light-cavalry-quilted-hauberk.md)、[軽騎兵：鎖の馬鎧](../upgrades/light-cavalry-mail-barding.md)、[軽騎兵：板金の馬鎧](../upgrades/light-cavalry-plate-barding.md)、[軽歩兵：鉄の穂先](../upgrades/light-infantry-iron-tipped-weapon.md)、[軽歩兵：鋼の穂先](../upgrades/light-infantry-steel-tipped-weapon.md)、[軽歩兵：徹甲の穂先](../upgrades/light-infantry-armour-piercing-weapon.md)、[軽歩兵：革鎧](../upgrades/light-infantry-leather-armour.md)、[軽歩兵：硬化革鎧](../upgrades/light-infantry-hardened-leather-armour.md)、[軽歩兵：環鎧](../upgrades/light-infantry-ringmail-armour.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- 固有の命令はありません。
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 実際にいちばん多く使う兵種から強化しましょう。
- 建てるにはギルド会館が必要です。
