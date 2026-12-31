---
title: 港
order: 10
translation-of: 05553ae4e9d5
---

# 港

<!-- gen:icon -->
![港](game:interface/icons/buildings/dock.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Dock Wood
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材200 |
| 建設時間 | 20秒 |
| 強度（建物の頑丈さ） | 600 |
| 修理費用 | 木材200 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

港では船を造れます。部隊と資源を運ぶコグ船と、軍船（コルセア船、火船、キャラック船、ガレアス船）です。海や陸の補給線も設定できます。

## 効果 <!-- #what-it-does -->

- **造船：** 下の一覧を参照（[船](../mechanics/naval.md)）。
- **船の修理：** 傷ついた船は港で直せます（[修理（港で）](../commands/docking.md)）。
- **補給線：** 港と港の間はコグ船が、陸上は荷車が資源を運びます（[補給線](../mechanics/naval.md#supply-routes)）。
- **AI将軍がいない試合のみ：** AIが参加していないときだけ建てられます（[港](../mechanics/naval.md#docks-only-without-ai-generals)）。

## 防御 <!-- #defence -->

- **強度：** 600。
- **弱点：** 兵士の攻撃はほとんど効きません（一撃につき0.1）。有効なのは攻城兵器、工兵、火です（[攻城戦](../mechanics/siege.md#structural-damage)）。
- **修理：** 農民が[修理](../commands/repair.md)します。費用は修理が進むにつれて少しずつ支払います（[強度と修理](../mechanics/buildings-and-construction.md#strength-damage-and-repair)）。

## 建設するユニット <!-- #built-by -->

<!-- gen:trained -->
- **建設するユニット：** [農民](../units/peasant.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[村](village-wood.md)
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **訓練できるもの：** [コグ船](../units/cog.md)、[火船](../units/fire-boat.md)、[コルセア船](../units/arrow-boat.md)、[ガレアス船](../units/bombard-boat.md)、[キャラック船](../units/mangonel-boat.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [海の補給線を設定](../commands/set-up-oversea-supply-route.md)
- [陸の補給線を設定](../commands/set-up-overland-supply-route.md)
- [補給線を解除](../commands/clear-supply-route.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 必要になるのは、水辺のあるマップだけです。
- [海の補給線を設定](../commands/set-up-oversea-supply-route.md)すると、コグ船が遠くから資源を運んできます。
