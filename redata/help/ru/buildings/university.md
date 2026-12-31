---
title: Университет
order: 10
translation-of: 0d1e66fdfd24
---

# Университет

<!-- gen:icon -->
![Университет](game:interface/icons/buildings/university.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: University
```

<!-- facts:static -->
| | |
|---|---|
| Цена | 1000 дерева, 400 золота |
| Время постройки | 200 с |
| Прочность (состояние здания) | 500 |
| Цена починки | 1000 дерева, 400 золота |
<!-- /facts:static -->
<!-- /gen:facts -->

## Роль <!-- #role -->

Университет — научный центр Возрождения: бомбарды, ракетное дело, шпионаж, штык и улучшенные мельница и лесопилка. Он дорог (1000 дерева, 400 золота), а на чистых путях его кнопки нет.

## Что делает <!-- #what-it-does -->

- **Исследования:** «Бомбарда», «Ракетное дело», «Шпионаж», «Штык», «Улучшенная мельница» и «Улучшенная лесопилка» (см. список ниже).
- **Дворец Возрождения:** когда университет построен, ваш замок становится дворцом Возрождения.

## Оборона <!-- #defence -->

- **Прочность:** 500.
- **Что наносит урон:** солдаты здесь почти бессильны (0,1 за удар). Всю работу делают осадные орудия, сапёры и огонь ([осада](../mechanics/siege.md#structural-damage)).
- **Огонь:** каждая попавшая горящая стрела вызывает пожар с вероятностью 5 %. Если его не тушить, он разгорается, пока здание не сгорит дотла, и может перекинуться на здания в пределах 25 м. Прикажите крестьянам [«Потушить огонь»](../commands/extinguish.md).
- **Починка:** крестьяне [чинят](../commands/repair.md) повреждения, а цена списывается по ходу работы ([прочность и починка](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Кто строит <!-- #built-by -->

<!-- gen:trained -->
- **Кто строит:** [Крестьянин](../units/peasant.md)
<!-- /gen:trained -->

## Что нужно <!-- #needs -->

<!-- gen:needs -->
- постройка: [Обсерватория](observatory.md)
- Не на чистых путях: кнопка исчезнет после постройки здания «[Статуя Архангела](michael-statue.md)» или «[Плетёный человек](wickerman.md)».
<!-- /gen:needs -->

## Что даёт <!-- #leads-to -->

<!-- gen:leads -->
- **Здесь исследуют:** [Улучшенная мельница](../upgrades/advanced-windmill.md), [Улучшенная лесопилка](../upgrades/advanced-sawmill.md), [Бомбарда (исследование)](../upgrades/gunpowder.md), [Ракетное дело](../upgrades/rocketry.md), [Шпионаж](../upgrades/espionage.md), [Штык](../upgrades/upgrade-to-bayonet.md)
- **Постройка открывает:** [Мушкетёр](../units/gunner.md), [Севооборот](../upgrades/crop-rotation.md), [Тяжёлая конница: латный конский доспех](../upgrades/heavy-cavalry-plate-barding.md), [Тяжёлая пехота: латы](../upgrades/heavy-infantry-plate-armour.md), [Тяжёлая пехота: закалённая сталь](../upgrades/heavy-infantry-tempered-steel-blade.md), [Лёгкая конница: бронебойное оружие](../upgrades/light-cavalry-armour-piercing-weapon.md), [Лёгкая конница: латный конский доспех](../upgrades/light-cavalry-plate-barding.md), [Лёгкая пехота: бронебойное оружие](../upgrades/light-infantry-armour-piercing-weapon.md), [Лёгкая пехота: кольчатый доспех](../upgrades/light-infantry-ringmail-armour.md), [Штык](../upgrades/upgrade-to-bayonet.md)
<!-- /gen:leads -->

## Приказы <!-- #commands -->

<!-- gen:commands -->
- Своих нет.
<!-- /gen:commands -->

## Советы <!-- #tips -->

- Университет сразу открывает [мушкетёров](../units/gunner.md). Для бомбард и галеасов нужно исследование [«Бомбарда»](../upgrades/gunpowder.md).
- К тому же он превращает ваш замок во дворец Возрождения.
