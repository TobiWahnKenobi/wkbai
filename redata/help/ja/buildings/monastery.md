---
title: 修道院
order: 10
translation-of: f0f6bccd711d
---

# 修道院

<!-- gen:icon -->
![修道院](game:interface/icons/buildings/monastery.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Monastery
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 木材300、金50 |
| 建設時間 | 60秒 |
| 強度（建物の頑丈さ） | 500 |
| 修理費用 | 木材300、金50 |
| 視界 | 10 |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

修道院では修道士を訓練し、[騎士道](../upgrades/chivalry.md)（重装兵と騎士）を研究できます。聖堂会館に建て替えることもできます。完成すると、荘園が帝国天守になります。

## 効果 <!-- #what-it-does -->

- **専属の修道士：** 修道院には修道士が一人ついていて、50m以内にいる自軍と同盟者の負傷者を治療します。敵が50m以内に近づくと、鐘が鳴って中に隠れ、敵が去ると出てきます。修道院を選択すると、50mの範囲が表示されます。
- **訓練と研究：** 修道士の訓練と、[騎士道](../upgrades/chivalry.md)の研究。
- **帝国天守：** 完成すると、荘園が帝国天守になります。
- **聖堂会館：** [聖堂会館](../upgrades/upgrade-holy-chapter.md)を研究すると、[聖堂会館](holy-chapter.md)に建て替わります。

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
- 建設：[教会](church-stone.md)
- 帝国または中立の陣営のみ。[メイポール](maypole.md)を建てる（異教の道）とボタンは消えます。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **訓練できるもの：** [修道士](../units/monk.md)
- **ここで研究できるもの：** [騎士道](../upgrades/chivalry.md)、[聖堂会館](../upgrades/upgrade-holy-chapter.md)
- **建設すると解放されるもの：** [修道士](../units/monk.md)、[大聖堂](cathedral-stone.md)、[砦（研究）](../upgrades/fort-wood.md)、[重騎兵：鎖の馬鎧](../upgrades/heavy-cavalry-mail-barding.md)、[重歩兵：鎖かたびら](../upgrades/heavy-infantry-chainmail.md)、[重歩兵：模様鍛接鋼](../upgrades/heavy-infantry-pattern-welded-blade.md)、[軽騎兵：鎖の馬鎧](../upgrades/light-cavalry-mail-barding.md)、[軽騎兵：鋼の穂先](../upgrades/light-cavalry-steel-tipped-weapon.md)、[軽歩兵：硬化革鎧](../upgrades/light-infantry-hardened-leather-armour.md)、[胸壁へのアップグレード](../upgrades/unaligned-wall-to-technological-wall.md)
- **完成すると変化・召喚するもの：** [修道士](../units/monk.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- 固有の命令はありません。
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 重装兵と騎士が欲しいなら、早めに騎士道を研究しましょう。
- 軍が引き揚げてくる場所に建てましょう。近くの負傷兵が治療を受けられます。
- 大聖堂を建てられるようになります。
