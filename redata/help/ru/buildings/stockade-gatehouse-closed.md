---
title: Ворота частокола
order: 10
translation-of: ae471a0b742f
---

# Ворота частокола

<!-- gen:icon -->
![Ворота частокола](game:interface/icons/buildings/Stockade_gatehouse.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Stockade Gatehouse Closed
```

<!-- facts:static -->
| | |
|---|---|
| Цена | 600 дерева |
| Время постройки | 20 с |
| Прочность (состояние здания) | 50 |
<!-- /facts:static -->
<!-- /gen:facts -->

## Роль <!-- #role -->

Это ворота в деревянном частоколе. Через открытые проходят ваши войска; закройте их, чтобы не впустить врага.

## Что делает <!-- #what-it-does -->

- **Дверь в стене.** Через открытые ворота ([«Открыть (ворота частокола)»](../commands/open-stockade-gatehouse.md)) ваши войска проходят свободно; закрытые ([«Закрыть (ворота частокола)»](../commands/close-stockade-gatehouse.md)) преграждают путь, как стена.
- **Ворота не стреляют** и не вмещают гарнизон. Чтобы прикрыть их, перестройте соседние участки стены в башни.

## Оборона <!-- #defence -->

- **Прочность:** 50. Меньше, чем у ограды вокруг: нападающие первым делом бьют по воротам.
- **Что наносит урон:** солдаты здесь почти бессильны (0,1 за удар). Всю работу делают осадные орудия, сапёры и огонь ([осада](../mechanics/siege.md#structural-damage)).
- **Починка:** крестьяне [чинят](../commands/repair.md) повреждения, а цена списывается по ходу работы ([прочность и починка](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Кто строит <!-- #built-by -->

<!-- gen:trained -->
- **Кто строит:** [Крестьянин](../units/peasant.md)
<!-- /gen:trained -->

## Что нужно <!-- #needs -->

<!-- gen:needs -->
- Ничего, кроме цены.
<!-- /gen:needs -->

## Что даёт <!-- #leads-to -->

<!-- gen:leads -->
- Ничего нового: никого не обучает и ничего не исследует.
<!-- /gen:leads -->

## Приказы <!-- #commands -->

<!-- gen:commands -->
- [Открыть (ворота частокола)](../commands/open-stockade-gatehouse.md)
- [Закрыть (ворота частокола)](../commands/close-stockade-gatehouse.md)
<!-- /gen:commands -->

## Советы <!-- #tips -->

- Ими управляют приказы [«Открыть (ворота частокола)»](../commands/open-stockade-gatehouse.md) и [«Закрыть (ворота частокола)»](../commands/close-stockade-gatehouse.md).
