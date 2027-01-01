---
title: 自由攻撃
order: 10
translation-of: 59730dc58a64
---

# 自由攻撃

<!-- gen:icon -->
![自由攻撃](game:interface/icons/SIC_Aggressive.tga)
<!-- /gen:icon -->

## 役割 <!-- #role -->

選択した兵士が、撃ってきた敵に向かっていくようにします。ほとんどの兵士は最初はこの設定ではなく、[陣地固守](passivity.md)になっています。[蛮族](../units/barbarian.md)、[うめく群れ](../units/gibbering-horde.md)、[ヴァンダヴァー蛮族](../units/vandavar.md)は最初から自由攻撃です。このボタンはユニットが陣地固守の間に表示され、押すと「陣地固守」ボタンに替わります。

## 仕組み <!-- #how-it-works -->

- **効果：** 矢、弾丸、投石、吐きかける攻撃を受けた近接ユニットが、撃ってきた相手に突撃します。
- **通りかかる敵：** 隊形にも軍にも入っていない待機中の近接ユニットは、自由攻撃にしておくと、視界内（10～30m）でたどり着ける最も近い敵兵に向かいます。これはwkbaiのルールです。オリジナル版では、数メートル以内の敵にしか反応しません。
- **ボタンのヒント：** 現在の設定を示します。赤い拳のボタンでは「自由攻撃：オフ（クリックでオン）」、「陣地固守」ボタンでは「オン（クリックでオフ）」です。
- **仲間も加わる：** 20m以内にいる自由攻撃の味方兵士のうち、隊形やグループに入っていない者も突撃に加わります。突撃は、撃ってきた相手から20m以内の敵兵も狙います。
- **隊形の中では：** 攻撃を受けたことが隊形に伝わり、隊形全体で撃ってきた相手に対処します。
- **近接戦：** 近接攻撃を受けたユニットは、設定に関係なく反撃します。この設定が決めるのは、飛び道具で撃たれたときの行動だけです。

## 使えるユニットと建物 <!-- #offered-by -->

<!-- gen:trained -->
- **使えるユニットと建物：** [アルトス大公](../units/celestial-hero.md)、[アルトス王](../units/hero-technological.md)、[アルトス男爵](../units/artos.md)、[アンデッド軍団](../units/undead-legion.md)、[ウォーライダー](../units/heavy-horseman-upgrade.md)、[バトルライダー](../units/heavy-horseman.md)、[ベヒモス](../units/behemoth.md)、[傭兵](../units/mercenary.md)、[太陽の戦士](../units/pagan-pikeman.md)、[将軍アルトス](../units/hero-pagan.md)、[帝国パイク兵](../units/man-at-arms.md)、[帝国戦象](../units/war-elephant.md)、[帝国騎士](../units/celestial-knight.md)、[従騎士](../units/mounted-spearman.md)、[暁の女戦士](../units/pagan-spearwoman.md)、[槍兵](../units/spearman.md)、[民兵](../units/militia.md)、[聖戦士](../units/monastic-knight.md)、[重装兵](../units/pikeman.md)、[銃剣兵](../units/gunner-bayonet.md)、[騎士](../units/knight.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- なし。そのユニットや建物があればいつでも使えます。
<!-- /gen:needs -->

## ヒント <!-- #tips -->

- 命令がなくても反応してほしい守備の軍に向いています。
- 持ちこたえるべき戦列ではオフのままにしましょう。敵の弓兵に歩兵が誘い出されるおそれがあります。
