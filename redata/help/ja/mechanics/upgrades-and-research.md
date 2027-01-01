---
title: 訓練と研究
order: 65
translation-of: c2d4a624e5a9
---

# 訓練と研究 <!-- #training-and-research -->

## ユニットの訓練 <!-- #training-units -->

建物を選択し、コマンドパネルにあるユニットのボタンをクリックします（[コマンドパネル](../ui/hud/command-panel.md)）。

- **費用はクリックしたときに支払います。** クリックするたびに、同じユニットが一体ずつ列に加わります。列のユニットを取り消すと（列のアイコンをクリック）、費用は全額戻ります。
- **ボタンの状態：**
  - 明るい：今すぐ訓練できます。
  - 灰色：資源が足りないか、人口上限に達しています。条件が整いしだい訓練できます。
  - 半透明：必要な建物や研究がないか（何が足りないかはツールチップに表示）、[属性](alignment.md)のために使えません。
  - 警告付き：訓練すると、軍が食料供給を超えます（[食料と維持費](population-and-food.md)）。それでも訓練はできます。
- **訓練時間：** ユニットは、耐久力が最大になるまで建物の中で育ちます。一定の速さで増えるため、大きなユニットほど時間がかかります。進み具合は建物の進行バーに表示されます。
- **人口上限**に達している間は、列が止まります（[人口](population-and-food.md#the-population-limit)）。
- **集合地点：** 建物を選択して、地面（または木、農場、鉱床、訓練用の人形）を右クリックします。新しいユニットはそこへ歩いていき、仕事の対象ならその仕事を始めます。

## 研究 <!-- #research -->

ユニットの代わりに**研究**（アップグレードとも呼ばれます）ができる建物もあります。研究はプレイヤーごとに一度買えばよく、後から訓練したものも含め、自分のユニットすべてに効きます。

- ボタンをクリックすると、すぐに費用を支払い、建物のバーが毎秒一段ずつ伸びていきます。いっぱいになると完了し、銅鑼が鳴ります。
- 研究が終わる前に建物が破壊されたら、別の建物でやり直せます。
- 研究の効果は、ボタンのツールチップに表示されます。すべての研究は[アップグレード](../upgrades/index.md)のページにあります。

## 鎧と武器 <!-- #armour-and-weapons -->

[鍛冶屋](../buildings/blacksmith.md)では、兵種ごとに鎧と武器を三段階で強化できます。段階ごとに、その兵種の攻撃または防御力に倍率がかかります。

| 段階 | 倍率 | 使えるようになる条件 |
|---|---|---|
| 1 | ×1.15 | 鍛冶屋そのもの |
| 2 | ×1.3 | [修道院](../buildings/monastery.md)、[聖なる森](../buildings/temple.md)、[製材所](../buildings/sawmill.md)のいずれか |
| 3 | ×1.45 | [大学](../buildings/university.md) |

四つの兵種は、別々に研究します。

| 兵種 | 鎧 | 武器 |
|---|---|---|
| 重歩兵 | [鱗鎧](../upgrades/heavy-infantry-scalemail.md)、[鎖かたびら](../upgrades/heavy-infantry-chainmail.md)、[板金鎧](../upgrades/heavy-infantry-plate-armour.md) | [ダマスカス鋼](../upgrades/heavy-infantry-damascene-blade.md)、[模様鍛接鋼](../upgrades/heavy-infantry-pattern-welded-blade.md)、[焼き戻し鋼](../upgrades/heavy-infantry-tempered-steel-blade.md) |
| 軽歩兵 | [革鎧](../upgrades/light-infantry-leather-armour.md)、[硬化革鎧](../upgrades/light-infantry-hardened-leather-armour.md)、[環鎧](../upgrades/light-infantry-ringmail-armour.md) | [鉄の穂先](../upgrades/light-infantry-iron-tipped-weapon.md)、[鋼の穂先](../upgrades/light-infantry-steel-tipped-weapon.md)、[徹甲の穂先](../upgrades/light-infantry-armour-piercing-weapon.md) |
| 重騎兵 | [革の馬鎧](../upgrades/heavy-cavalry-leather-barding.md)、[鎖の馬鎧](../upgrades/heavy-cavalry-mail-barding.md)、[板金の馬鎧](../upgrades/heavy-cavalry-plate-barding.md) | [蹄鉄](../upgrades/horse-shoe.md)、[あぶみ](../upgrades/stirrup.md)、[軍馬](../upgrades/warhorse.md) |
| 軽騎兵 | [綿入れ鎧](../upgrades/light-cavalry-quilted-hauberk.md)、[鎖の馬鎧](../upgrades/light-cavalry-mail-barding.md)、[板金の馬鎧](../upgrades/light-cavalry-plate-barding.md) | [鉄の穂先](../upgrades/light-cavalry-iron-tipped-weapon.md)、[鋼の穂先](../upgrades/light-cavalry-steel-tipped-weapon.md)、[徹甲の穂先](../upgrades/light-cavalry-armour-piercing-weapon.md) |

倍率はダメージの計算に入ります（[戦闘](combat.md#hand-to-hand-damage)）。武器を強化すると、防御力を引く前の攻撃が上がります。鎧を強化すると、差し引かれる防御力が上がります。

## 経済の研究 <!-- #economy-research -->

| 研究 | 場所 | 効果 |
|---|---|---|
| [重い犂](../upgrades/heavy-plough.md)、[馬具](../upgrades/horse-harness.md)、[輪作](../upgrades/crop-rotation.md) | [ギルド会館](../buildings/guildhall-stone.md) | 農民一人あたりの食料供給が6、10、15（[食料](population-and-food.md#the-food-support)） |
| [改良型風車](../upgrades/advanced-windmill.md)、[改良型製材所](../upgrades/advanced-sawmill.md) | [大学](../buildings/university.md) | 風車や製材所の効果が×2から×2.5に |
| [視界共有](../upgrades/reconnaissance.md) | [交易所](../buildings/trading-post.md) | 自分のユニットが見ているものが同盟相手にも見える（[戦場の霧](fog-of-war.md#allies)） |

![鎧と武器の研究が並ぶ鍛冶屋のコマンドパネル](shot:mech-research-blacksmith)
