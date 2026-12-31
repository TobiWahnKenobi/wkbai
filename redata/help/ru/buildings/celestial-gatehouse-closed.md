---
title: Ворота вала
order: 10
translation-of: aa5c5ff63a69
---

# Ворота вала

<!-- gen:facts -->
```facts
blueprint: Celestial Gatehouse Closed
```

<!-- facts:static -->
| | |
|---|---|
| Цена | 600 дерева |
| Время постройки | 20 с |
| Прочность (состояние здания) | 900 |
| Обзор | 19 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Роль <!-- #role -->

Это ворота в крепостном валу, их прочность 900. Они открываются для ваших войск, а закрытые преграждают путь.

## Что делает <!-- #what-it-does -->

- **Дверь в стене.** Через открытые ворота ([«Открыть»](../commands/open-celestial-gatehouse.md)) ваши войска проходят свободно; закрытые ([«Закрыть»](../commands/close-celestial-gatehouse.md)) преграждают путь, как стена.
- **Ворота не стреляют** и не вмещают гарнизон. Чтобы прикрыть их, перестройте соседние участки стены в башни.

## Оборона <!-- #defence -->

- **Прочность:** 900.
- **Что наносит урон:** солдаты здесь почти бессильны (0,1 за удар). Всю работу делают осадные орудия, сапёры и огонь ([осада](../mechanics/siege.md#structural-damage)).
- **Починка:** крестьяне [чинят](../commands/repair.md) повреждения, а цена списывается по ходу работы ([прочность и починка](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Кто строит <!-- #built-by -->

<!-- gen:trained -->
- **Кто строит:** [Крестьянин](../units/peasant.md)
- **Из чего получается:** [Перестроить в крепостной вал](../upgrades/technological-wall-to-celestial-wall.md)
<!-- /gen:trained -->

## Что нужно <!-- #needs -->

<!-- gen:needs -->
- [Перестроить в крепостной вал](../upgrades/technological-wall-to-celestial-wall.md)
<!-- /gen:needs -->

## Что даёт <!-- #leads-to -->

<!-- gen:leads -->
- Ничего нового: никого не обучает и ничего не исследует.
<!-- /gen:leads -->

## Приказы <!-- #commands -->

<!-- gen:commands -->
- [Открыть (ворота вала)](../commands/open-celestial-gatehouse.md)
- [Закрыть (ворота вала)](../commands/close-celestial-gatehouse.md)
<!-- /gen:commands -->

## Советы <!-- #tips -->

- Когда враг близко, держите ворота закрытыми.
- Участки по обе стороны перестройте в башни вала.
