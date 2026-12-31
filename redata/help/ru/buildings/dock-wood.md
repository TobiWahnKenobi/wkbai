---
title: Верфь
order: 10
translation-of: 5dec0b20ba9e
---

# Верфь

<!-- gen:icon -->
![Верфь](game:interface/icons/buildings/dock.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Dock Wood
```

<!-- facts:static -->
| | |
|---|---|
| Цена | 200 дерева |
| Время постройки | 20 с |
| Прочность (состояние здания) | 600 |
| Цена починки | 200 дерева |
<!-- /facts:static -->
<!-- /gen:facts -->

## Роль <!-- #role -->

Верфь строит корабли: когги для перевозки войск и грузов и военные суда (корсары, брандеры, каракки, галеасы). Отсюда же прокладывают линии снабжения по морю и по суше.

## Что делает <!-- #what-it-does -->

- **Строит корабли** (см. список ниже и раздел [«Корабли»](../mechanics/naval.md)).
- **Чинит корабли:** повреждённое судно чинят у верфи ([«Чинить (у верфи)»](../commands/docking.md)).
- **Линии снабжения:** когги возят грузы между верфями, повозки — по суше ([линии снабжения](../mechanics/naval.md#supply-routes)).
- **Только без генералов ИИ:** верфь предлагается, только если в партии нет ИИ ([верфи](../mechanics/naval.md#docks-only-without-ai-generals)).

## Оборона <!-- #defence -->

- **Прочность:** 600.
- **Что наносит урон:** солдаты здесь почти бессильны (0,1 за удар). Всю работу делают осадные орудия, сапёры и огонь ([осада](../mechanics/siege.md#structural-damage)).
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
- **Обучает:** [Когг](../units/cog.md), [Брандер](../units/fire-boat.md), [Корсар](../units/arrow-boat.md), [Галеас](../units/bombard-boat.md), [Каракка](../units/mangonel-boat.md)
<!-- /gen:leads -->

## Приказы <!-- #commands -->

<!-- gen:commands -->
- [Проложить морскую линию снабжения](../commands/set-up-oversea-supply-route.md)
- [Проложить сухопутную линию снабжения](../commands/set-up-overland-supply-route.md)
- [Убрать линию снабжения](../commands/clear-supply-route.md)
<!-- /gen:commands -->

## Советы <!-- #tips -->

- Верфь нужна только на картах с водой.
- С приказом [«Проложить морскую линию снабжения»](../commands/set-up-oversea-supply-route.md) когги возят грузы домой издалека.
