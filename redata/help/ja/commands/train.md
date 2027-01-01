---
title: 稽古
order: 10
translation-of: bbdd3bd2ea30
---

# 稽古

<!-- gen:icon -->
![稽古](game:interface/icons/sic_train.tga)
<!-- /gen:icon -->

## 役割 <!-- #role -->

兵士を[訓練用の人形](../buildings/training-dummy.md)で稽古させます。戦わなくても経験を積め、最大値の半分まで上がります。

## 仕組み <!-- #how-it-works -->

- **目標：** 空きのある、自分か同盟者の人形を右クリックします。ボタンを使うと、350m以内で空きのある最も近い人形へ向かいます。
- **定員：** 人形1つにつき、一度に四人。
- **得られる経験：** 人形へのひと打ちごとに経験0.0025。ユニットの最大値の半分で稽古は終わります（[経験](../mechanics/experience.md)）。序盤のふつうの兵士は150回で0.375、ほかのほとんどは200回で0.5、最も優れた兵士は230回で0.575です。終わった者が出ると、音で知らせます。
- **交代：** 兵士が稽古を終えると、20m以内で待機中の、まだ稽古の必要な自分の兵士が代わりに入ります。終えた兵士は人形から離れます。
- **隊形**は解けます。空きに入れなかった者は人形の近くへ行き、空きのある最も近い人形で稽古します。
- **制限：** ボタンは、訓練用の人形を持っている間だけ表示されます。カーソルは、まだ稽古を終えておらず、稽古中でもないユニットにだけ出ます。

## 使えるユニットと建物 <!-- #offered-by -->

<!-- gen:trained -->
- **使えるユニットと建物：** [アルトス大公](../units/celestial-hero.md)、[アルトス王](../units/hero-technological.md)、[アルトス男爵](../units/artos.md)、[アンデッド軍団](../units/undead-legion.md)、[ウォーライダー](../units/heavy-horseman-upgrade.md)、[バトルライダー](../units/heavy-horseman.md)、[ヴァンダヴァー蛮族](../units/vandavar.md)、[傭兵](../units/mercenary.md)、[太陽の女狩人](../units/pagan-archer-upgrade.md)、[太陽の戦士](../units/pagan-pikeman.md)、[将軍アルトス](../units/hero-pagan.md)、[帝国パイク兵](../units/man-at-arms.md)、[帝国弓兵](../units/celestial-archer.md)、[帝国騎士](../units/celestial-knight.md)、[弓兵](../units/archer.md)、[従騎士](../units/mounted-spearman.md)、[投槍兵](../units/javelineer.md)、[斥候](../units/scout.md)、[暁の女戦士](../units/pagan-spearwoman.md)、[暁の女狩人](../units/pagan-archer.md)、[槍兵](../units/spearman.md)、[竜騎兵](../units/mounted-hand-gunner.md)、[聖戦士](../units/monastic-knight.md)、[蛮族](../units/barbarian.md)、[重装兵](../units/pikeman.md)、[銃兵](../units/gunner.md)、[銃剣兵](../units/gunner-bayonet.md)、[騎乗の女狩人](../units/pagan-mounted-bowoman.md)、[騎士](../units/knight.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 建設：[訓練用の人形](../buildings/training-dummy.md)
<!-- /gen:needs -->

## ヒント <!-- #tips -->

- 兵舎の集合地点を人形に合わせておくと、新しい兵士がすぐに稽古を始めます。
