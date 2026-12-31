---
title: 光标
order: 110
translation-of: 8c542a385e99
---

# 光标 <!-- #cursors -->

选中了东西时，鼠标指针会显示在该处**右键点击会做什么**。农民的指针移到树上会变成斧头，士兵的指针移到敌人身上会变成剑。什么都没选中，或那里无事可做时，就是普通的箭头。

光标与右键点击始终一致：光标显示什么，右键点击就下达什么命令。

## 常见光标 <!-- #the-common-cursors -->

图片是游戏自带的；文件在你安装目录的 `Interface\` 中。

| 光标 | 文件 | 命令 | 何时出现 |
|---|---|---|---|
| ![](game:Interface/C_DEFAULT.TGA) | C_Default | – | 这里无事可做 |
| ![](game:Interface/C_Move.tga) | C_Move | 移动 | 在开阔地面上 |
| ![](game:Interface/c_attack_normal.tga) | c_attack_… | 攻击 | 在敌人身上：见[下文](#attack-cursors) |
| ![](game:Interface/c_chop_wood.tga) | c_chop_wood | 伐木 | 农民指向仍有木材的树，且那里的伐木者不足 5 人 |
| ![](game:Interface/c_minerock.tga) | c_minerock | 开采（石料或黄金） | 农民指向石矿或金矿 |
| ![](game:Interface/C_Food.tga) | C_Food | 耕种 | 农民指向你的无人耕种的农场 |
| ![](game:Interface/C_Deliver.tga) | C_Deliver | 运送资源 | 携带货物者指向接收该货物的建筑 |
| ![](game:Interface/c_repair.tga) | c_repair | 完成建造、修理 | 建造者指向未完工或受损、且没有着火的建筑 |
| ![](game:Interface/c_entre.tga) | c_entre | 驻守、进入 | 指向还有空位的建筑或马车 |
| ![](game:Interface/C_Defend.tga) | C_Defend | 护卫 | 指向你自己或盟友的任何单位或建筑 |
| ![](game:Interface/C_Train.tga) | C_Train | 操练 | 尚未练成的士兵指向还有空位的训练假人 |
| ![](game:Interface/c_heal.tga) | c_heal | 治疗、补给 | 治疗者指向受伤的单位或编队 |
| ![](game:Interface/c_shop.tga) | c_shop | 在商店交易、将货物换成黄金 | 店主或商人指向商店或市场 |
| ![](game:Interface/c_board.tga) | c_board | 上船 | 指向还有空位的船 |
| ![](game:Interface/c_follow.tga) | c_follow | 跟随 | 指向单位（按住 **F**） |
| ![](game:Interface/c_join_formation.tga) | c_join_formation | 加入编队 | 士兵指向编队 |
| ![](game:Interface/c_arson.tga) | c_arson | 纵火 | 指向敌方建筑 |

**在你自己的东西上，默认是护卫。** 指向已有人耕种的农场，或已有五名士兵的训练假人，或由练到一半的士兵指向训练假人时，光标都是护卫：这是正常的，其他命令在那里不适用。

游戏数据集中的每条命令都可以有自己的光标：法术、神迹、占领建筑、炸开城门、教士和德鲁伊的工作。模组的命令也会带来自己的光标。

## 攻击光标 <!-- #attack-cursors -->

指向敌方单位时，战斗单位会显示三种剑之一：

- **绿色：** 这场对决对你的单位有利（依据游戏数据集中各单位类型相互克制的数值）；
- **红色：** 对敌人有利；
- **普通：** 双方差别不大，或目标是建筑。

## 投射物与攻城器械 <!-- #missiles-and-siege-engines -->

弓箭手、火枪手和攻城器械会显示：

- **箭**，表示可以射击；
- **燃烧的箭**，表示正用火攻击建筑；
- **“太近”**，表示在攻城器械的最小射程以内；
- **“超出射程”**，表示目标太远。

## 不止一条命令 <!-- #more-than-one-order -->

同一处往往适用好几条命令：士兵指向盟友的建筑，既可以护卫，也可以驻守。光标显示第一条适用的命令，顺序与游戏数据集中列出的相同，移动总在最后。

- **E** 换到那里适用的下一条命令（[光标处的下一个命令](../../controls/keys.md#selection-and-orders)）；到了最后一条，再从头开始。这个选择保持到你下次左键点击。
- 按住 **F**：在适用之处使用跟随命令；按住 **G**：护卫。

## 巡逻光标 <!-- #patrol-cursors -->

按住 **R**（且选中了东西）时，光标变为巡逻光标；按住 **Shift+R** 则变为路径点光标。此时右键点击即开始巡逻。见[命令](../../controls/orders.md#patrol)。

> wkbai：光标的选取方式与原版相同：只看带有光标的命令，不包括法术和神迹，移动排在最后。编队只提供其成员都有的命令，外加编队自己的攻击命令。
