---
title: 駐留
order: 10
translation-of: cbd8273e3b58
---

# 駐留

<!-- gen:icon -->
![駐留](game:interface/icons/sic_garrison.tga)
<!-- /gen:icon -->

## 役割 <!-- #role -->

ユニットを自分の建物に入れます。中は安全で、弓兵と銃兵はそこから射撃します。ボタンはありません。建物を右クリックします。空きがあれば、カーソルが入る印に変わります。

## 仕組み <!-- #how-it-works -->

- **対象：** 空きのある自分の建物です。[砦](../buildings/fort-wood.md)は10、[聖なる砦](../buildings/fort-stone.md)は20、[教会](../buildings/church-stone.md)は20、塔（[監視塔](../buildings/watch-tower.md)、[胸壁の塔](../buildings/technological-tower-stone.md)、[強化塔](../buildings/unaligned-tower-stone.md)、[城塁の塔](../buildings/celestial-tower.md)）は5まで入れます。中にいる数は建物に表示されます。
- **荘園、天守、城、宮殿：** 右クリックで入れるのは「王の駒」の試合の王だけです。入った建物が新しい居城になります（[王の駒](../mechanics/victory-conditions.md#king-piece)）。
- **射撃：** 砦、塔、荘園、天守、城、宮殿が撃つとき、中の弓兵は矢を一本、銃兵は弾を一発ずつ加えます。投槍兵と近接部隊は何も加えませんが、[クロスボウ](../upgrades/crossbow.md)を研究すると、中の全員が矢を放ちます。
- **満員：** 着いたときに建物が満員なら、ユニットは外で待ちます。
- **危険：** 攻撃を受けて建物の強度が十分の一を下回ると、中の全員が10～20m先へ逃げ出します。自分で建物を取り壊すと、中のユニットも一緒に失われます。
- **持ち主が変わると：** 砦、聖なる砦、監視塔の持ち主が変わると、中のユニットも一緒に寝返ります。
- **隊形：** 解散し、全員が中に入ります。
- **外に出す：** [駐留解除](ungarrison.md)か[近接兵の駐留解除](ungarrison-hand-to-hand-units.md)を使います。

## 使えるユニットと建物 <!-- #offered-by -->

<!-- gen:trained -->
- **使えるユニットと建物：** [うめく群れ](../units/gibbering-horde.md)、[アルトス大公](../units/celestial-hero.md)、[アルトス王](../units/hero-technological.md)、[アルトス男爵](../units/artos.md)、[アンデッド軍団](../units/undead-legion.md)、[ウォーライダー](../units/heavy-horseman-upgrade.md)、[サキュバス](../units/succubus.md)、[バトルライダー](../units/heavy-horseman.md)、[ヴァンダヴァー蛮族](../units/vandavar.md)、[傭兵](../units/mercenary.md)、[司教](../units/bishop.md)、[司祭](../units/priest.md)、[商人](../units/merchant.md)、[大ドルイド](../units/arch-druid.md)、[太陽の女狩人](../units/pagan-archer-upgrade.md)、[太陽の戦士](../units/pagan-pikeman.md)、[女大祭司](../units/high-priestess.md)、[密偵](../units/spy.md)、[将軍アルトス](../units/hero-pagan.md)、[工兵](../units/sapper.md)、[帝国パイク兵](../units/man-at-arms.md)、[帝国弓兵](../units/celestial-archer.md)、[帝国騎士](../units/celestial-knight.md)、[弓兵](../units/archer.md)、[従騎士](../units/mounted-spearman.md)、[投槍兵](../units/javelineer.md)、[斥候](../units/scout.md)、[暁の女戦士](../units/pagan-spearwoman.md)、[暁の女狩人](../units/pagan-archer.md)、[槍兵](../units/spearman.md)、[民兵](../units/militia.md)、[異端審問官](../units/inquisitor.md)、[竜騎兵](../units/mounted-hand-gunner.md)、[聖戦士](../units/monastic-knight.md)、[蛮族](../units/barbarian.md)、[農民](../units/peasant.md)、[重装兵](../units/pikeman.md)、[銃兵](../units/gunner.md)、[銃剣兵](../units/gunner-bayonet.md)、[騎乗の女狩人](../units/pagan-mounted-bowoman.md)、[騎士](../units/knight.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- なし。そのユニットや建物があればいつでも使えます。
<!-- /gen:needs -->

## ヒント <!-- #tips -->

- 兵が駐留する建物は射撃が強くなりますが、射撃を増やすのは弓兵と銃兵だけです。塔には弓兵や銃兵を入れ、槍兵と騎兵は外に置きましょう。
