---
title: 農民
order: 10
translation-of: cd5a37419540
---

# 農民

<!-- gen:icon -->
![農民](game:interface/icons/characters/unaligned_peasant.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Peasant
```

<!-- facts:static -->
| | |
|---|---|
| 費用 | 食料50 |
| 耐久力 | 80 |
| 防御力 | 5（正面1、側面0、背面0） |
| 近接攻撃 | 5、2秒ごと |
| 速度 | 4 |
| 視界 | 7 (35m) |
<!-- /facts:static -->
<!-- /gen:facts -->

## 役割 <!-- #role -->

農民は、町の働き手です。食料、木材、石材、金を集めて一度に10ずつ資源の置き場へ運び、すべての建物を建て、傷んだものを修理します。1人につき食料50と安く、食料の維持費もかかりません。ただし耐久力は80、防御力は正面1でほかは0、一撃は5なので、どの兵士が相手でもすぐに倒されます。

![木を伐り、畑を耕す農民](shot:gamedata-peasants-at-work)

## 能力 <!-- #abilities -->

- **[民兵に徴集](../commands/convert-to-militia.md)：** 農民が最寄りの荘園か村へ歩いていき、[民兵](militia.md)になります。費用はかかりません。
- **[火を消す](../commands/extinguish.md)：** 燃えている自分の建物を消火します。1棟につき2人までです。70m以内で最も近い火を選び、消したあとは建物の修理に移ります。
- **[修理（ユニット）](../commands/repair-character.md)：** 攻城兵器、荷車、船を直します。木材1につき耐久力3ずつです。
- **[ウィッカーマンの生贄](../commands/wickerman-sacrifice.md)：** 生贄が必要な異教の儀式で、農民が踊りながら死んでいきます。1人につき儀式が10進みます。
- **逃走：** 攻撃命令を受けていない農民は、傷つくと攻撃してきた相手から15m逃げます。
- **術の危険：** 敵の[サキュバス](succubus.md)は農民に憑依し、異端者に変えます。異端者が説教を始めると、近くの農民は仕事をやめます。[司祭](priest.md)に「[異端者を火刑に](../commands/burn-heretic.md)」を命じれば終わります。

## 有利な相手 <!-- #strong-against -->

- なし。農民は身を守るためにしか戦いません。

## 不利な相手 <!-- #weak-against -->

- **すべての敵：** 特に危険なのは軽騎兵と襲撃部隊です。[ヴァンダヴァー蛮族](vandavar.md)は四撃で農民を倒し、荷を運んでいる農民なら荷まで奪います。
- [大天使](michael.md)、[アバドン](abaddon.md)、[ベヒモス](behemoth.md)を見ると、農民は逃げ出します。

## 訓練・建設する場所 <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **訓練する建物：** [ルネサンス城](../buildings/castle-tech.md)、[ルネサンス天守](../buildings/keep-tech.md)、[ルネサンス宮殿](../buildings/palace-tech.md)、[帝国城](../buildings/castle-celestial.md)、[帝国天守](../buildings/keep-celestial.md)、[帝国宮殿](../buildings/palace-celestial.md)、[村](../buildings/village-wood.md)、[異教城](../buildings/castle-pagan.md)、[異教天守](../buildings/keep-pagan.md)、[異教宮殿](../buildings/palace-pagan.md)、[荘園](../buildings/manor.md)
- **由来：** [農民に戻す](../commands/convert-to-peasant.md)
<!-- /gen:trained -->

## 条件 <!-- #needs -->

<!-- gen:needs -->
- 訓練する建物と費用のほかに条件はありません。
<!-- /gen:needs -->

## その先 <!-- #leads-to -->

<!-- gen:leads -->
- **建設できるもの：** [荘園](../buildings/manor.md)、[倉庫](../buildings/warehouse-stone.md)、[村](../buildings/village-wood.md)、[普通の農場](../buildings/standard-farm.md)、[商店](../buildings/shop-stone.md)、[銀行](../buildings/bank.md)、[兵舎](../buildings/barracks-stone.md)、[訓練用の人形](../buildings/training-dummy.md)、[厩舎](../buildings/stables.md)、[武器庫](../buildings/armoury-stone.md)、[港](../buildings/dock-wood.md)、[交易所](../buildings/trading-post.md)、[酒場](../buildings/tavern-wood.md)、[戦士の館](../buildings/hall-of-warriors.md)、[鍛冶屋](../buildings/blacksmith.md)、[メイポール](../buildings/maypole.md)、[ギルド会館](../buildings/guildhall-stone.md)、[教会](../buildings/church-stone.md)、[聖なる森](../buildings/temple.md)、[風車](../buildings/windmill.md)、[製材所](../buildings/sawmill.md)、[修道院](../buildings/monastery.md)、[月の神殿](../buildings/black-mass.md)、[天文台](../buildings/observatory.md)、[大聖堂](../buildings/cathedral-stone.md)、[ウィッカーマン](../buildings/wickerman.md)、[秘術院](../buildings/arcanum.md)、[大学](../buildings/university.md)、[写字室](../buildings/scriptorium.md)、[大天使像](../buildings/michael-statue.md)、[監視塔](../buildings/watch-tower.md)、[砦](../buildings/fort-wood.md)、[聖なる砦](../buildings/fort-stone.md)、[木柵の門](../buildings/stockade-gatehouse-closed.md)、[強化城門](../buildings/unaligned-gatehouse-closed.md)、[胸壁の門](../buildings/technological-gatehouse-closed.md)、[城塁の門](../buildings/celestial-gatehouse-closed.md)、[木柵](../buildings/stockade.md)、[強化城壁](../buildings/unaligned-wall.md)、[胸壁](../buildings/technological-wall.md)、[城塁](../buildings/celestial-wall.md)
- **変化・召喚するもの：** [民兵](militia.md)
<!-- /gen:leads -->

## 命令 <!-- #commands -->

<!-- gen:commands -->
- [占領](../commands/capture.md)
- [停止](../commands/halt.md)
- [火を消す](../commands/extinguish.md)
- [闇の門に入る](../commands/enter-dark-portal.md)
- [尋問](../commands/interrogate.md)
- [攻撃](../commands/attack.md)
- [修理（ユニット）](../commands/repair-character.md)
- [建設を完了](../commands/finish-building.md)
- [荷車を引き取る](../commands/take-cart.md)
- [民兵に徴集](../commands/convert-to-militia.md)
- [資材を集める](../commands/chop-tree.md)
- [石を採掘](../commands/mine.md)
- [金を採掘](../commands/mine-gold.md)
- [畑を耕す](../commands/farm.md)
- [商店で取引](../commands/shop.md)
- [資源袋を拾う（農民）](../commands/peasant-pick-up-sack.md)
- [資源を届ける（建物へ）](../commands/deliver-resources-to-deliverable-building.md)
- [駐留](../commands/garrison.md)
- [船に乗る](../commands/board-vessel.md)
- [ウィッカーマンの生贄](../commands/wickerman-sacrifice.md)
- [建設](../commands/build.md)
- [修理](../commands/repair.md)
- [城壁を完成](../commands/finish-wall.md)
- [弾薬を補充](../commands/resupply.md)
- [次に選ぶユニットを護衛](../commands/guard.md)
- [移動](../commands/move.md)
<!-- /gen:commands -->

## ヒント <!-- #tips -->

- 序盤は荘園と村で農民を訓練し続けましょう。働き手が多いほど、あとであらゆる資源が増えます。
- 襲撃部隊が来たら、[荘園の鐘を鳴らして](../commands/ring-bell.md)農民を避難させるか、[民兵に徴集](../commands/convert-to-militia.md)で武装させましょう。武器のない農民は必ず負けます。
- 町の建物はすべて農民が建てます。攻城兵器と罠は[工兵](sapper.md)が作ります。
- 異教徒が相手なら、畑の近くに司祭を置き、憑依された農民を見破らせましょう。
