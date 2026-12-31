---
title: Крестьянин
order: 10
translation-of: cd5a37419540
---

# Крестьянин

<!-- gen:icon -->
![Крестьянин](game:interface/icons/characters/unaligned_peasant.tga)
<!-- /gen:icon -->

<!-- gen:facts -->
```facts
blueprint: Peasant
```

<!-- facts:static -->
| | |
|---|---|
| Цена | 50 еды |
| Здоровье | 80 |
| Броня | 5 (спереди 1, с боков 0, сзади 0) |
| Ближний бой | 5 каждые 2 с |
| Скорость | 4 |
| Обзор | 7 (35 м) |
<!-- /facts:static -->
<!-- /gen:facts -->

## Роль <!-- #role -->

Крестьянин — работник вашего города. Крестьяне добывают еду, дерево, камень и золото и носят их в хранилище (по 10 за раз), возводят все здания и чинят повреждённое. Они дёшевы, по 50 еды, и не требуют еды на содержание, но у них 80 здоровья, броня 1 спереди и никакой с других сторон и удар на 5, так что любой солдат убивает их быстро.

![Крестьяне рубят лес и работают на ферме](shot:gamedata-peasants-at-work)

## Умения <!-- #abilities -->

- **[Призвать крестьянина в ополчение](../commands/convert-to-militia.md):** крестьянин идёт в ближайшее поместье или деревню и бесплатно становится [ополченцем](militia.md).
- **[Потушить огонь](../commands/extinguish.md):** крестьяне тушат ваши горящие здания, не больше двух на каждое. Крестьянин выбирает ближайший пожар не дальше 70 м, а потом чинит это здание.
- **[Чинить (технику)](../commands/repair-character.md):** чинит ваши осадные орудия, повозки и корабли, по 3 здоровья за 1 дерево.
- **[Жертва Плетёного человека](../commands/wickerman-sacrifice.md):** когда языческому обряду нужны жертвы, крестьянин с танцем идёт на смерть; каждый добавляет обряду 10.
- **Паника:** раненый крестьянин, если ему не приказали атаковать, отбегает на 15 м от нападающего.
- **Опасность колдовства:** вражеский [суккуб](succubus.md) может вселиться в крестьянина и сделать его еретиком, и от его проповедей крестьяне поблизости бросают работу. Прекратить это может [священник](priest.md) приказом [«Сжечь еретика»](../commands/burn-heretic.md).

## Хорошо против <!-- #strong-against -->

- Никого. Крестьянин дерётся, только защищаясь.

## Плохо против <!-- #weak-against -->

- **Все.** Хуже всего лёгкая конница и налётчики: [вандаварский варвар](vandavar.md) убивает крестьянина четырьмя ударами, и ноша убитого достаётся ему.
- Крестьяне бегут, едва завидев [Архангела](michael.md), [Абаддона](abaddon.md) или [Бегемота](behemoth.md).

## Где обучают / кто строит <!-- #trained-at--built-by -->

<!-- gen:trained -->
- **Где обучают:** [Дворец Возрождения](../buildings/palace-tech.md), [Деревня](../buildings/village-wood.md), [Донжон Возрождения](../buildings/keep-tech.md), [Замок Возрождения](../buildings/castle-tech.md), [Имперский дворец](../buildings/palace-celestial.md), [Имперский донжон](../buildings/keep-celestial.md), [Имперский замок](../buildings/castle-celestial.md), [Поместье](../buildings/manor.md), [Языческий дворец](../buildings/palace-pagan.md), [Языческий донжон](../buildings/keep-pagan.md), [Языческий замок](../buildings/castle-pagan.md)
- **Из чего получается:** [Вернуть в крестьяне](../commands/convert-to-peasant.md)
<!-- /gen:trained -->

## Что нужно <!-- #needs -->

<!-- gen:needs -->
- Ничего, кроме здания, где его обучают, и цены.
<!-- /gen:needs -->

## Что даёт <!-- #leads-to -->

<!-- gen:leads -->
- **Строит:** [Поместье](../buildings/manor.md), [Склад](../buildings/warehouse-stone.md), [Деревня](../buildings/village-wood.md), [Обычная ферма](../buildings/standard-farm.md), [Лавка](../buildings/shop-stone.md), [Банк](../buildings/bank.md), [Казарма](../buildings/barracks-stone.md), [Учебное чучело](../buildings/training-dummy.md), [Конюшня](../buildings/stables.md), [Оружейная](../buildings/armoury-stone.md), [Верфь](../buildings/dock-wood.md), [Торговый пост](../buildings/trading-post.md), [Таверна](../buildings/tavern-wood.md), [Зал воинов](../buildings/hall-of-warriors.md), [Кузница](../buildings/blacksmith.md), [Майское дерево](../buildings/maypole.md), [Дом гильдий](../buildings/guildhall-stone.md), [Церковь](../buildings/church-stone.md), [Священная роща](../buildings/temple.md), [Мельница](../buildings/windmill.md), [Лесопилка](../buildings/sawmill.md), [Монастырь](../buildings/monastery.md), [Храм Луны](../buildings/black-mass.md), [Обсерватория](../buildings/observatory.md), [Собор](../buildings/cathedral-stone.md), [Плетёный человек](../buildings/wickerman.md), [Арканум](../buildings/arcanum.md), [Университет](../buildings/university.md), [Скрипторий](../buildings/scriptorium.md), [Статуя Архангела](../buildings/michael-statue.md), [Сторожевая башня](../buildings/watch-tower.md), [Форт](../buildings/fort-wood.md), [Святая крепость](../buildings/fort-stone.md), [Ворота частокола](../buildings/stockade-gatehouse-closed.md), [Укреплённые ворота](../buildings/unaligned-gatehouse-closed.md), [Ворота зубчатой стены](../buildings/technological-gatehouse-closed.md), [Ворота вала](../buildings/celestial-gatehouse-closed.md), [Частокол](../buildings/stockade.md), [Укреплённая стена](../buildings/unaligned-wall.md), [Зубчатая стена](../buildings/technological-wall.md), [Крепостной вал](../buildings/celestial-wall.md)
- **Во что превращается или кого призывает:** [Ополченец](militia.md)
<!-- /gen:leads -->

## Приказы <!-- #commands -->

<!-- gen:commands -->
- [Захватить](../commands/capture.md)
- [Стоять](../commands/halt.md)
- [Потушить огонь](../commands/extinguish.md)
- [Войти в Тёмный портал](../commands/enter-dark-portal.md)
- [Допросить](../commands/interrogate.md)
- [Атаковать](../commands/attack.md)
- [Чинить (технику)](../commands/repair-character.md)
- [Достроить](../commands/finish-building.md)
- [Взять повозку](../commands/take-cart.md)
- [Призвать крестьянина в ополчение](../commands/convert-to-militia.md)
- [Собирать материалы](../commands/chop-tree.md)
- [Добывать камень](../commands/mine.md)
- [Добывать золото](../commands/mine-gold.md)
- [Работать на ферме](../commands/farm.md)
- [Торговать в лавке](../commands/shop.md)
- [Подобрать мешок с ресурсами (крестьянин)](../commands/peasant-pick-up-sack.md)
- [Доставить ресурсы (в здание)](../commands/deliver-resources-to-deliverable-building.md)
- [Занять гарнизоном](../commands/garrison.md)
- [Подняться на борт](../commands/board-vessel.md)
- [Жертва Плетёного человека](../commands/wickerman-sacrifice.md)
- [Строить](../commands/build.md)
- [Чинить](../commands/repair.md)
- [Достроить стену](../commands/finish-wall.md)
- [Пополнить боеприпасы](../commands/resupply.md)
- [Охранять выбранного](../commands/guard.md)
- [Идти](../commands/move.md)
<!-- /gen:commands -->

## Советы <!-- #tips -->

- В начале игры непрерывно обучайте крестьян в поместье и деревнях: чем больше работников, тем больше всего будет потом.
- Когда нападут налётчики, [ударьте в колокол поместья](../commands/ring-bell.md), чтобы крестьяне укрылись, или вооружите их приказом [«Призвать крестьянина в ополчение»](../commands/convert-to-militia.md): безоружные крестьяне проигрывают любой бой.
- Крестьянин строит все городские здания, а осадные орудия и ловушки строит [сапёр](sapper.md).
- Против язычников держите у полей священника: он разоблачит одержимых крестьян.
