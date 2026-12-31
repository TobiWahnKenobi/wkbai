---
title: 聖なる森
order: 10
translation-of: ec5e3af41171
---

# 聖なる森

<!-- gen:icon -->
![聖なる森](game:interface/icons/buildings/temple.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Temple
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材250、金50 |
| 建設時間 | 50秒 |
| 強度（建物の頑丈さ） | 500 |
| 修理費用 | 木材250、金50 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

聖なる森では女大祭司を訓練し、異教の祭り（[ベルテインの祭り](../upgrades/festival-of-beltane.md)と[サウィンの祭り](../upgrades/festival-of-samhain.md)）や[女神の祝福](../upgrades/sacrifice-for-fertility.md)の儀式を行えます。完成すると荘園が異教天守になり、バトルライダー、騎乗の女狩人、ヴァンダヴァー蛮族の襲撃隊が解放されます。

## 効果 <!-- #what-it-does -->

- **訓練と儀式：** 女大祭司の訓練、祭り、[女神の祝福](../upgrades/sacrifice-for-fertility.md)（300秒）。
- **生け贄：** 儀式の進行中に農民を選択し、聖なる森を右クリックします（[ウィッカーマンの生贄](../commands/wickerman-sacrifice.md)）。農民を一人火に捧げるごとに、残り時間が10秒縮まります。
- **異教天守：** 完成すると、荘園が異教天守になります。

## 防御 <!-- #defence -->

- **強度：** 500。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **火災：** 火矢が当たるたびに、2.5%の確率で燃え始めます。放っておくと火は大きくなり、やがて建物が焼け落ちます。25m以内の建物に燃え移ることもあります。農民に[火を消す](../commands/extinguish.md)よう命じましょう。
- **修理：** 農民が[修理](../commands/repair.md)します。費用は修理が進むにつれて少しずつ支払います（[強度と修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **建設するユニット：** [農民](../units/peasant.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[メイポール](maypole.md)
- 異教または中立の陣営のみ。[教会](church-stone.md)を建てる（帝国の道）とボタンは消えます。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **訓練できるもの：** [女大祭司](../units/high-priestess.md)
- **ここで研究できるもの：** [ベルテインの祭り](../upgrades/festival-of-beltane.md)、[サウィンの祭り](../upgrades/festival-of-samhain.md)、[女神の祝福](../upgrades/sacrifice-for-fertility.md)
- **建設すると解放されるもの：** [月の神殿](black-mass.md)、[環状列石](henge.md)、[バトルライダー](../units/heavy-horseman.md)、[騎乗の女狩人](../units/pagan-mounted-bowoman.md)、[ヴァンダヴァー蛮族](../units/vandavar.md)、[砦（研究）](../upgrades/fort-wood.md)、[重騎兵：鎖の馬鎧](../upgrades/heavy-cavalry-mail-barding.md)、[重歩兵：鎖かたびら](../upgrades/heavy-infantry-chainmail.md)、[重歩兵：模様鍛接鋼](../upgrades/heavy-infantry-pattern-welded-blade.md)、[軽騎兵：鎖の馬鎧](../upgrades/light-cavalry-mail-barding.md)、[軽騎兵：鋼の穂先](../upgrades/light-cavalry-steel-tipped-weapon.md)、[軽歩兵：硬化革鎧](../upgrades/light-infantry-hardened-leather-armour.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [女大祭司を探す](../commands/high-priestess-locator.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 祭りを行うと、農場の収穫が増えます。
