---
title: Обучение и исследования
order: 65
translation-of: c2d4a624e5a9
---

# Обучение и исследования <!-- #training-and-research -->

## Обучение войск <!-- #training-units -->

Выделите здание и щёлкните на панели команд кнопку нужного воина ([панель команд](../ui/hud/command-panel.md)).

- **Цена списывается сразу по щелчку.** Каждый щелчок ставит в очередь ещё одного воина. Если отменить воина в очереди (щёлкните его значок), вся цена вернётся.
- **Вид кнопки:**
  - яркая: можно обучать прямо сейчас;
  - серая: пока не хватает ресурсов или достигнут предел населения; обучение начнётся, как только станет возможно;
  - призрачная: не хватает здания или исследования (какого, скажет подсказка) либо этого не допускает ваша [сторона](alignment.md);
  - с предупреждением: с этим воином армия будет есть больше, чем позволяет снабжение едой ([еда и содержание](population-and-food.md)). Обучить его всё равно можно.
- **Время обучения.** Воин растёт внутри здания, пока не наберёт полное здоровье, и прибавляет всегда поровну, поэтому крупный обучается дольше мелкого. Это видно по полосе здания.
- **Предел населения** останавливает очередь, пока вы его не освободите ([население](population-and-food.md#the-population-limit)).
- **Точка сбора.** Выделите здание и щёлкните правой кнопкой по земле (или по дереву, ферме, руднику, учебному чучелу): новые воины пойдут туда и, если там есть работа, сразу за неё возьмутся.

## Исследования <!-- #research -->

Некоторые здания вместо войск предлагают **исследования** (их называют и улучшениями). Каждое игрок покупает один раз, и оно действует на все его войска, в том числе на тех, кого он обучит потом.

- Щёлкните кнопку исследования: цена списывается сразу, а полоса здания заполняется, по шагу в секунду, до самого конца. О завершении сообщает удар гонга.
- Если здание разрушат раньше, чем исследование закончится, его можно начать заново в другом месте.
- Что даёт исследование, написано в подсказке к его кнопке. Все они перечислены на страницах раздела [улучшения](../upgrades/index.md).

## Доспехи и оружие <!-- #armour-and-weapons -->

[Кузница](../buildings/blacksmith.md) улучшает доспехи и оружие каждого рода войск в три ступени. Каждая ступень умножает атаку или броню этого рода войск:

| Ступень | Множитель | Что её открывает |
|---|---|---|
| 1 | ×1,15 | сама кузница |
| 2 | ×1,3 | [монастырь](../buildings/monastery.md), [Священная роща](../buildings/temple.md) или [лесопилка](../buildings/sawmill.md) |
| 3 | ×1,45 | [университет](../buildings/university.md) |

Для четырёх родов войск исследования отдельные:

| Род войск | Доспехи | Оружие |
|---|---|---|
| Тяжёлая пехота | [Чешуйчатый доспех](../upgrades/heavy-infantry-scalemail.md), [кольчуга](../upgrades/heavy-infantry-chainmail.md), [латы](../upgrades/heavy-infantry-plate-armour.md) | [Дамасская сталь](../upgrades/heavy-infantry-damascene-blade.md), [узорчатая сталь](../upgrades/heavy-infantry-pattern-welded-blade.md), [закалённая сталь](../upgrades/heavy-infantry-tempered-steel-blade.md) |
| Лёгкая пехота | [Кожаный доспех](../upgrades/light-infantry-leather-armour.md), [дублёная кожа](../upgrades/light-infantry-hardened-leather-armour.md), [кольчатый доспех](../upgrades/light-infantry-ringmail-armour.md) | [Железные наконечники](../upgrades/light-infantry-iron-tipped-weapon.md), [стальные наконечники](../upgrades/light-infantry-steel-tipped-weapon.md), [бронебойное оружие](../upgrades/light-infantry-armour-piercing-weapon.md) |
| Тяжёлая конница | [Кожаный конский доспех](../upgrades/heavy-cavalry-leather-barding.md), [кольчужный конский доспех](../upgrades/heavy-cavalry-mail-barding.md), [латный конский доспех](../upgrades/heavy-cavalry-plate-barding.md) | [Подковы](../upgrades/horse-shoe.md), [стремена](../upgrades/stirrup.md), [боевые кони](../upgrades/warhorse.md) |
| Лёгкая конница | [Стёганка](../upgrades/light-cavalry-quilted-hauberk.md), [кольчужный конский доспех](../upgrades/light-cavalry-mail-barding.md), [латный конский доспех](../upgrades/light-cavalry-plate-barding.md) | [Железные наконечники](../upgrades/light-cavalry-iron-tipped-weapon.md), [стальные наконечники](../upgrades/light-cavalry-steel-tipped-weapon.md), [бронебойное оружие](../upgrades/light-cavalry-armour-piercing-weapon.md) |

Множители участвуют в расчёте урона ([бой](combat.md#hand-to-hand-damage)): лучшее оружие повышает атаку до вычета брони, а лучший доспех — саму броню, которая вычитается.

## Исследования для хозяйства <!-- #economy-research -->

| Исследование | Где | Что даёт |
|---|---|---|
| [Тяжёлый плуг](../upgrades/heavy-plough.md), [Конская упряжь](../upgrades/horse-harness.md), [Севооборот](../upgrades/crop-rotation.md) | [Дом гильдий](../buildings/guildhall-stone.md) | снабжение едой от одного земледельца 6, 10, 15 ([еда](population-and-food.md#the-food-support)) |
| [Улучшенная мельница](../upgrades/advanced-windmill.md), [Улучшенная лесопилка](../upgrades/advanced-sawmill.md) | [Университет](../buildings/university.md) | прибавка от мельницы или лесопилки ×2,5 вместо ×2 |
| [Общий обзор](../upgrades/reconnaissance.md) | [Торговый пост](../buildings/trading-post.md) | союзники видят то, что видят ваши войска ([туман войны](fog-of-war.md#allies)) |

![Панель команд кузницы с исследованиями доспехов и оружия](shot:mech-research-blacksmith)
