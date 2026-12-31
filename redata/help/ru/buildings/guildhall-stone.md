---
title: Дом гильдий
order: 10
translation-of: f769ea00f5da
---

# Дом гильдий

<!-- gen:icon -->
![Дом гильдий](game:interface/icons/buildings/guildhallstone.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Guildhall Stone
```

<!-- facts:static -->
| | |
|---|---|
| Цена | 200 дерева |
| Время постройки | 20 с |
| Прочность (состояние здания) | 600 |
| Цена починки | 300 дерева |
<!-- /facts:static -->
<!-- /gen:facts -->

## Роль <!-- #role -->

Дом гильдий — городская школа ремёсел. Здесь исследуют улучшения для ферм, деревянный форт, горящие стрелы и перестройку стен. Он открывает кузницу, склад, мельницу и лесопилку.

## Что делает <!-- #what-it-does -->

- **Исследования:** земледелие (каждый фермер даёт больше снабжения едой), форт, горящие стрелы и три улучшения стен (см. список ниже).
- **Открывает** кузницу, склад, мельницу и лесопилку.

## Оборона <!-- #defence -->

- **Прочность:** 600.
- **Что наносит урон:** солдаты здесь почти бессильны (0,1 за удар). Всю работу делают осадные орудия, сапёры и огонь ([осада](../mechanics/siege.md#structural-damage)).
- **Огонь:** каждая попавшая горящая стрела вызывает пожар с вероятностью 2,5 %. Если его не тушить, он разгорается, пока здание не сгорит дотла, и может перекинуться на здания в пределах 25 м. Прикажите крестьянам [«Потушить огонь»](../commands/extinguish.md).
- **Починка:** крестьяне [чинят](../commands/repair.md) повреждения, а цена списывается по ходу работы ([прочность и починка](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Кто строит <!-- #built-by -->

<!-- gen:trained -->
- **Кто строит:** [Крестьянин](../units/peasant.md)
<!-- /gen:trained -->

## Что нужно <!-- #needs -->

<!-- gen:needs -->
- постройка: [Деревня](village-wood.md)
<!-- /gen:needs -->

## Что даёт <!-- #leads-to -->

<!-- gen:leads -->
- **Здесь исследуют:** [Конская упряжь](../upgrades/horse-harness.md), [Тяжёлый плуг](../upgrades/heavy-plough.md), [Севооборот](../upgrades/crop-rotation.md), [Форт (исследование)](../upgrades/fort-wood.md), [Горящие стрелы](../upgrades/flaming-arrow.md), [Перестроить в укреплённую стену](../upgrades/stockade-to-unaligned-wall.md), [Перестроить в зубчатую стену](../upgrades/unaligned-wall-to-technological-wall.md), [Перестроить в крепостной вал](../upgrades/technological-wall-to-celestial-wall.md)
- **Постройка открывает:** [Кузница](blacksmith.md), [Лесопилка](sawmill.md), [Склад](warehouse-stone.md), [Мельница](windmill.md), [Перестроить в укреплённую стену](../upgrades/stockade-to-unaligned-wall.md)
<!-- /gen:leads -->

## Приказы <!-- #commands -->

<!-- gen:commands -->
- Своих нет.
<!-- /gen:commands -->

## Советы <!-- #tips -->

- Стройте его рано: он нужен почти для всех поздних хозяйственных построек.
- Стены исследуют по порядку: [«Перестроить в укреплённую стену»](../upgrades/stockade-to-unaligned-wall.md), затем [«Перестроить в зубчатую стену»](../upgrades/unaligned-wall-to-technological-wall.md), затем [«Перестроить в крепостной вал»](../upgrades/technological-wall-to-celestial-wall.md).
