---
title: Священная роща
order: 10
translation-of: ec5e3af41171
---

# Священная роща

<!-- gen:icon -->
![Священная роща](game:interface/icons/buildings/temple.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Temple
```

<!-- facts:static -->
| | |
|---|---|
| Цена | 250 дерева, 50 золота |
| Время постройки | 50 с |
| Прочность (состояние здания) | 500 |
| Цена починки | 250 дерева, 50 золота |
<!-- /facts:static -->
<!-- /gen:facts -->

## Роль <!-- #role -->

Священная роща обучает верховных жриц. Здесь проводят языческие праздники ([Белтейн](../upgrades/festival-of-beltane.md), [Самайн](../upgrades/festival-of-samhain.md)) и исследуют [«Благословение Богини»](../upgrades/sacrifice-for-fertility.md). Роща превращает ваше поместье в языческий донжон и открывает всадников битвы, конных охотниц и вандаварских варваров.

## Что делает <!-- #what-it-does -->

- **Обучает** верховных жриц; здесь проводят праздники и исследуют [«Благословение Богини»](../upgrades/sacrifice-for-fertility.md) (300 с).
- **Жертвоприношения:** пока здесь идёт жертвоприношение, выделите крестьян и щёлкните по постройке правой кнопкой ([«Жертва Плетёного человека»](../commands/wickerman-sacrifice.md)). Каждый сожжённый крестьянин сокращает срок на 10 с.
- **Языческий донжон:** когда роща готова, ваше поместье становится языческим донжоном.

## Оборона <!-- #defence -->

- **Прочность:** 500.
- **Что наносит урон:** солдаты здесь почти бессильны (0,1 за удар). Всю работу делают осадные орудия, сапёры и огонь ([осада](../mechanics/siege.md#structural-damage)).
- **Огонь:** каждая попавшая горящая стрела вызывает пожар с вероятностью 2,5 %. Если его не тушить, он разгорается, пока здание не сгорит дотла, и может перекинуться на здания в пределах 25 м. Прикажите крестьянам [«Потушить огонь»](../commands/extinguish.md).
- **Починка:** крестьяне [чинят](../commands/repair.md) повреждения, а цена списывается по ходу работы ([прочность и починка](../mechanics/buildings-and-construction.md#strength-damage-and-repair)).

## Кто строит <!-- #built-by -->

<!-- gen:trained -->
- **Кто строит:** [Крестьянин](../units/peasant.md)
<!-- /gen:trained -->

## Что нужно <!-- #needs -->

<!-- gen:needs -->
- постройка: [Майское дерево](maypole.md)
- Только для язычников или нейтральной стороны: кнопка исчезнет после постройки здания «[Церковь](church-stone.md)» (путь Империи).
<!-- /gen:needs -->

## Что даёт <!-- #leads-to -->

<!-- gen:leads -->
- **Обучает:** [Верховная жрица](../units/high-priestess.md)
- **Здесь исследуют:** [Праздник Белтейн](../upgrades/festival-of-beltane.md), [Праздник Самайн](../upgrades/festival-of-samhain.md), [Благословение Богини](../upgrades/sacrifice-for-fertility.md)
- **Постройка открывает:** [Храм Луны](black-mass.md), [Хендж](henge.md), [Всадник битвы](../units/heavy-horseman.md), [Конная охотница](../units/pagan-mounted-bowoman.md), [Вандаварский варвар](../units/vandavar.md), [Форт (исследование)](../upgrades/fort-wood.md), [Тяжёлая конница: кольчужный конский доспех](../upgrades/heavy-cavalry-mail-barding.md), [Тяжёлая пехота: кольчуга](../upgrades/heavy-infantry-chainmail.md), [Тяжёлая пехота: узорчатая сталь](../upgrades/heavy-infantry-pattern-welded-blade.md), [Лёгкая конница: кольчужный конский доспех](../upgrades/light-cavalry-mail-barding.md), [Лёгкая конница: стальные наконечники](../upgrades/light-cavalry-steel-tipped-weapon.md), [Лёгкая пехота: дублёная кожа](../upgrades/light-infantry-hardened-leather-armour.md)
<!-- /gen:leads -->

## Приказы <!-- #commands -->

<!-- gen:commands -->
- [Найти: верховные жрицы](../commands/high-priestess-locator.md)
<!-- /gen:commands -->

## Советы <!-- #tips -->

- Праздники повышают урожай ваших ферм.
