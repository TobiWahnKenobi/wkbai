---
title: Кузница
order: 10
translation-of: f6dd90177e1f
---

# Кузница

<!-- gen:icon -->
![Кузница](game:interface/icons/buildings/Blacksmith.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Blacksmith
```

<!-- facts:static -->
| | |
|---|---|
| Цена | 200 дерева, 50 золота |
| Время постройки | 60 с |
| Прочность (состояние здания) | 500 |
| Цена починки | 300 дерева, 100 золота |
<!-- /facts:static -->
<!-- /gen:facts -->

## Роль <!-- #role -->

В кузнице исследуют лучшее оружие и доспехи для всех родов войск: тяжёлой и лёгкой пехоты, тяжёлой и лёгкой конницы. В каждой ветви три ступени: для второй нужна вторая ступень поместья (донжон), для третьей — третья (замок).

## Что делает <!-- #what-it-does -->

- **Исследования:** по три ступени оружия и доспехов для тяжёлой и лёгкой пехоты, тяжёлой и лёгкой конницы (см. список ниже). Старшие ступени ждут донжона и замка.
- **И для башен:** оружие лёгкой пехоты делает опаснее и стрелы вашего поместья, фортов, сторожевых и стенных башен.

## Оборона <!-- #defence -->

- **Прочность:** 500.
- **Что наносит урон:** солдаты здесь почти бессильны (0,1 за удар). Всю работу делают осадные орудия, сапёры и огонь ([осада](../mechanics/siege.md#structural-damage)).
- **Огонь:** каждая попавшая горящая стрела вызывает пожар с вероятностью 10 %. Если его не тушить, он разгорается, пока здание не сгорит дотла, и может перекинуться на здания в пределах 25 м. Прикажите крестьянам [«Потушить огонь»](../commands/extinguish.md).
- **Починка:** крестьяне [чинят](../commands/repair.md) повреждения, а цена списывается по ходу работы ([прочность и починка](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Кто строит <!-- #built-by -->

<!-- gen:trained -->
- **Кто строит:** [Крестьянин](../units/peasant.md)
<!-- /gen:trained -->

## Что нужно <!-- #needs -->

<!-- gen:needs -->
- постройка: [Дом гильдий](guildhall-stone.md)
<!-- /gen:needs -->

## Что даёт <!-- #leads-to -->

<!-- gen:leads -->
- **Здесь исследуют:** [Тяжёлая конница: подковы](../upgrades/horse-shoe.md), [Тяжёлая конница: стремена](../upgrades/stirrup.md), [Тяжёлая конница: боевые кони](../upgrades/warhorse.md), [Тяжёлая конница: кожаный конский доспех](../upgrades/heavy-cavalry-leather-barding.md), [Тяжёлая конница: кольчужный конский доспех](../upgrades/heavy-cavalry-mail-barding.md), [Тяжёлая конница: латный конский доспех](../upgrades/heavy-cavalry-plate-barding.md), [Тяжёлая пехота: кольчуга](../upgrades/heavy-infantry-chainmail.md), [Тяжёлая пехота: чешуйчатый доспех](../upgrades/heavy-infantry-scalemail.md), [Тяжёлая пехота: латы](../upgrades/heavy-infantry-plate-armour.md), [Тяжёлая пехота: дамасская сталь](../upgrades/heavy-infantry-damascene-blade.md), [Тяжёлая пехота: узорчатая сталь](../upgrades/heavy-infantry-pattern-welded-blade.md), [Тяжёлая пехота: закалённая сталь](../upgrades/heavy-infantry-tempered-steel-blade.md), [Лёгкая конница: железные наконечники](../upgrades/light-cavalry-iron-tipped-weapon.md), [Лёгкая конница: стальные наконечники](../upgrades/light-cavalry-steel-tipped-weapon.md), [Лёгкая конница: бронебойное оружие](../upgrades/light-cavalry-armour-piercing-weapon.md), [Лёгкая конница: стёганка](../upgrades/light-cavalry-quilted-hauberk.md), [Лёгкая конница: кольчужный конский доспех](../upgrades/light-cavalry-mail-barding.md), [Лёгкая конница: латный конский доспех](../upgrades/light-cavalry-plate-barding.md), [Лёгкая пехота: железные наконечники](../upgrades/light-infantry-iron-tipped-weapon.md), [Лёгкая пехота: стальные наконечники](../upgrades/light-infantry-steel-tipped-weapon.md), [Лёгкая пехота: бронебойное оружие](../upgrades/light-infantry-armour-piercing-weapon.md), [Лёгкая пехота: кожаный доспех](../upgrades/light-infantry-leather-armour.md), [Лёгкая пехота: дублёная кожа](../upgrades/light-infantry-hardened-leather-armour.md), [Лёгкая пехота: кольчатый доспех](../upgrades/light-infantry-ringmail-armour.md)
<!-- /gen:leads -->

## Приказы <!-- #commands -->

<!-- gen:commands -->
- Своих нет.
<!-- /gen:commands -->

## Советы <!-- #tips -->

- Улучшайте те войска, которыми действительно воюете больше всего.
- Для постройки нужен дом гильдий.
