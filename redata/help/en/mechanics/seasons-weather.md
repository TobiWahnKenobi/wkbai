---
title: Seasons and weather
ids: [mechanics/seasons-weather, mechanic/weather-fog#fog, mechanic/fog-kinds#the-kinds-of-fog, mechanic/morning-fog#the-kinds-of-fog, mechanic/sea-fog#the-kinds-of-fog, mechanic/weather-sight#sight-in-bad-weather, mechanic/seasons-weather, mechanic/seasons, mechanic/weather, mechanic/temperature, mechanic/cold, mechanic/snow, mechanic/rain, mechanic/floods, mechanic/ice, mechanic/ice-holes#breaking-the-ice, mechanic/breaking-ice#breaking-the-ice, mechanic/lightning, mechanic/wildfires, mechanic/winter, mechanic/wind#wind, mechanic/wind-chill#wind, mechanic/rain-on-fires#rain-and-snow-on-burning-buildings, mechanic/building-fires-weather#rain-and-snow-on-burning-buildings]
order: 140
---

# Seasons and weather

> **wkbai.** Seasons, temperature and weather are wkbai's own; the original game has none of them. They are off unless the lobby's *Seasons & Weather* tab turns them on ([the weather tab](../ui/frontend/skirmish/weather.md)). With them off, a game plays exactly as the original. The campaign never has them. The seasons' lengths, temperatures and weather below are the **classic** ones; a map's [climate](climate.md) changes them.

## The year

- **Season length:** set in the lobby (30 minutes by default). With day and night on too, a season lasts at least one day.
- **Start season:** spring, summer, autumn or winter.
- **Severity per season:** gentle, normal, harsh, or random (chosen again each year; the default).
- **Temperature** follows the season (classic: about 12 °C in mid-spring, 24 °C in summer, 11 °C in autumn, −3 °C in winter), swings over the day, and is pulled by the weather. Severity widens it: a harsh winter averages about −9 °C, a harsh summer's heatwave reaches 40 °C. The HUD shows it in °C, °F or K as chosen.

## Weather

Each season has its own mix (classic; a [climate](climate.md) has its own): spring clear, cloudy and rainy in equal parts, with some storms and fog; summer mostly clear, with thunderstorms, heatwaves and droughts; autumn cloud, rain and fog, often heavy rain; winter mostly snow, with cloud, fog and some blizzards. Harsh seasons bring the rough weather (heavy rain, thunderstorms, blizzards, heatwaves, droughts and gales) more often, gentle ones less.

- **Rain or snow** depends on the temperature: snow below about 0.5 °C, rain above 2.5 °C, sleet between. With a climate the weather itself turns with the temperature, also in the middle of a spell: rain above about 2 °C, **Sleet** between 0 and 2 °C, **Snow** at 0 °C and below; heavy rain turns to sleet or a blizzard the same way, and showers fall as snow below 0 °C. What is falling holds on for half a degree more, so rain doesn't flicker into sleet and back.
- **How often it changes** (the lobby's *Weather changes*): frequent (1 to 4 minutes), normal (3 to 10), seldom (8 to 20), random (a share of the season; the default), or custom, with your own times and the kinds of weather allowed. A season with none of the allowed kinds stays clear. A climate has a pace of its own: the maritime subarctic changes every minute or two, a desert keeps its weather for long spells ([how fast the weather changes](climate.md#how-fast-the-weather-changes)), and the weather runs in fronts: clear, cloud, rain, showers, clear again ([weather in fronts](climate.md#weather-in-fronts)).
- **The ground** reacts: it gets wet in rain and dries in sun and heat; snow settles below 1 °C and melts above; water freezes below 0 °C; the trees follow the seasons, broadleaf trees bare in winter and firs under snow; rivers and lakes rise in rain (up to 1.5 m in heavy rain) and sink in heat and drought.

The [climates](climate.md#showers-sleet-and-gales) have three more weathers, which the top bar names **Showers**, **Sleet** and **Gale**. Classic never has them.

- **Showers** (with sunny intervals): a shower comes every minute or two, with sun and broken cloud between. It wets the ground and puts fires out while it rains, and raises the rivers less than rain does (about 0.3 m against 0.5 m). The wind is fresh and squally (about 8 m/s).
- **Sleet:** rain and snow together, near 0 °C. Half of it falls as rain and wets the ground, half as snow, which settles below 1 °C. Units feel the cold more, as in snow and on wet ground. It raises the rivers as much as showers do; the wind is a raw breeze (about 7 m/s).
- **Gale:** a dry storm of wind under torn, racing cloud: about 19 m/s, the strongest wind of any weather (a blizzard's is 17). No rain and no lightning, but a bitter [wind chill](#wind); boats run fast before it and the sea's waves run high. It counts as rough weather: harsh seasons bring it more often.

## Effects on play

- **Slow going.** Wet and snowy ground slows everyone on foot and on horseback, down to 0.55 of their speed in deep snow. Boats aren't slowed.
- **Cold.** Below about 2 °C (felt colder in a blizzard, in snow, on wet ground or in the [wind](#wind)) units grow cold, faster while marching. Once they are frozen through, they lose hit points: slowly at −8 °C, faster when colder (about two minutes to death at −12 °C).
- **Heat.** Above 30 °C (33 °C in a drought) units suffer the same way, losing hit points above about 34 °C.
- **Shelter** from cold and heat: within 45 m of your own or an ally's finished Manor, Keep, Castle, Palace or Village, or inside a building. Carts, siege engines, boats and elementals don't feel the weather.
- **Sight** is shorter in fog, rain and snow, by day and by night ([below](#sight-in-bad-weather)).

### Sight in bad weather

Bad weather shortens every player's sight ranges, the AI's included, and the lit part of the fog of war with them. By day, once the weather has fully come in, a unit sees about this much of its usual range:

| Weather | Sight by day |
|---|---|
| Clear, cloudy, heatwave, drought, gale | full |
| Rain, a shower | 0.9 |
| Thunderstorm, sleet | 0.8 |
| Heavy rain, snow | 0.75 |
| Fog | 0.6 (0.85 to 0.25 with the [kinds of fog](#the-kinds-of-fog)) |
| Blizzard | 0.5 |

- **At night** the darkness comes on top, down to 0.3 at the least, or 0.25 in a fog with the [kinds of fog](#the-kinds-of-fog) on ([night sight](day-night.md#night-sight)).
- **Near buildings and fires** nothing is lost: what stands within 20 m of a finished building, or within 40 m of a burning one, is seen at the full range.
- **Missile range** stays as it is, but an archer shoots only at what it sees.

### Fog

- **Sight** falls to about 0.6 by day (the table above). This is its main effect: an army can come much closer before it is seen.
- **The wind** all but drops, to about 1 m/s, when the lobby lets it follow the weather: boats get little help or hindrance from it, and there is hardly any wind chill.
- **Wildfires** spread about half as fast in the damp air, and slower still without wind. Fog doesn't put them out.
- **Temperature:** about 1 °C cooler in the classic seasons, and days and nights differ less.
- **It doesn't** slow, hurt or freeze anyone. (The Bishop's freezing fog does: [Inflict Fimblewinter](../commands/inflict-fimblewinter.md).)
- **How it comes:** it thickens and clears over about half a minute and is always equally dense (unless the lobby has the [kinds of fog](#the-kinds-of-fog) on). It is thickest on the low ground and thins out with height. It is most common in autumn and winter, and with a climate by the sea, in forests and in the mountains.

### The kinds of fog

The lobby's [Kinds of fog](../ui/frontend/skirmish/weather.md#kinds-of-fog) switch, off at first, makes the fog weather vary and adds three fogs that lie only in some places:

- **The fog weather** is a different fog each time: from mist, which leaves about 0.85 of a unit's sight by day, to dense fog, which leaves only 0.25. Autumn's is the densest, summer's the thinnest, and a climate has its own. It comes less often than with the switch off, as the other fogs come besides it.
- **Morning fog** lies in the valleys, in hollows and near water after a clear or cloudy, calm night. It gathers from about three hours before sunrise, is thickest at sunrise and is gone about three hours after. Autumn has the most of it. It needs day and night on.
- **Sea fog** comes in over the coast with a light wind off the open sea, up to about 350 m inland, mostly in spring and summer. The midday sun thins it and drives it back to the shore; a strong wind or rain ends it.
- **Cloud on the hills** covers the hilltops of a map with high ones, in rain, snow and damp weather. The heavier the rain, the lower it hangs.

**Sight** is shorter for a unit in such a fog, and towards whatever stands in one: by day to 0.6 or 0.65 in a fog of middling strength, to 0.4 in a strong one and to 0.25 in the thickest, which is also the least there is with night, rain and snow added. The thicker of the two counts: the fog around the one who looks or the fog around the one looked at. A bank that only lies between them doesn't matter. So a scout on a clear hill sees far over open land, but not down into a foggy valley, and an army in the fog is seen late and sees little itself. What stands near finished buildings and fires is seen at the full range, as at night. The AI's sight is cut in the same way.

These three fogs change nothing but sight: the wind, the temperature and wildfires go by the weather. The [weather line](../ui/hud/top-bar.md#weather-line) names them, for example "Clear, morning fog", when they lie somewhere on the map, not only where you look.

The [distance fog](../options/graphics/view-fog.md) and the [weather haze](../options/graphics/shadows-light.md#weather-haze-air-fog) of the graphics options are only drawn: they change nothing in what a unit sees.

### Fields in winter

- **Fields lie fallow.** Farmers work but bring in nothing all winter.
- **Food support** per farmer is cut: to a half in a gentle winter, a quarter in a normal one, nothing in a harsh one ([food support](population-and-food.md#the-food-support)). Your army then eats from your store.
- **Farmers can winter indoors**, and give a small bonus to wood and gold while they do ([peasants at night and in winter](peasant-lodging.md#winter)).

### Thunderstorms

A bolt strikes every 5 to 20 seconds (less often when gentle, more when harsh). It comes down anywhere on the map, over the open sea a third more often than over land. Whatever stands near enough takes it: a tree, a house or tower, a wall piece or a unit, the taller the further its reach, so a tower draws it from further than a man and a wood more than a lone tree; otherwise it hits the ground or the sea. A building struck loses 6% of its strength and catches fire; a unit struck loses 400 hit points, and those within 12 m are hurt; a tree struck is charred and sets the land at its foot alight, a fire that spreads as any other ([wildfires](#wildfires)); in the storm's rain it burns out sooner and spreads little. The storm's rain then fights the fire ([below](#rain-and-snow-on-burning-buildings)).

Each strike is seen as a jagged bolt coming out of the storm cloud's base down to where it strikes. Most bolts fork, with a few thinner branches reaching down and out into the air; one in four comes down as a single channel. A strike flickers with one to three strokes down the same channel. Its blue-white flash lights the land, the buildings, the haze, the rain and the water, much more at night than by day, and the cloud lights up from inside, up into its tower. Between the strikes the storm clouds around flash from inside without a bolt, every 3 to 11 seconds; about a third of these flashes are followed by a distant rumble. They are only for the eye and ear and strike nothing. Its thunder follows at the speed of sound ([Ambience](../options/ambience.md#thunder)).

### Floods

Heavy rain raises the rivers and lakes. Low land near water (within 50 m and less than 4 m above it) can flood:
- buildings standing in the flood slowly lose strength, more the deeper the water (up to 2 m);
- units in more than 1 m of flood water drown, 5% of their hit points a second.

With [river currents](water-and-currents.md) on, the flood water also carries units away and hurts them in shallower water.

On the shipped maps towns stand above the floods; they matter mostly on shores and on custom maps. A [climate](climate.md#snowmelt-and-forests) adds snowmelt in spring, the river oasis's annual flood, and forests that hold the floods down.

### Ice

In a hard frost rivers and lakes freeze. Once the ice is thick, land units can walk across water of any depth and boats are held fast. When it thaws, anyone still on deep water falls through and drowns quickly.

### Breaking the ice

> **wkbai.** On by default in a skirmish with the seasons; the lobby has no switch for it.

Artillery shots that land on the ice, or hit a unit standing on it, break a hole into it. Its radius, from the middle to the edge: a [Trebuchet](../units/trebuchet.md)'s ball 5.5 m (about 11 m across), a [Bombard](../units/bombard.md)'s 4 m, a [Mangonel](../units/mangonel.md)'s 3.5 m (also a Mangonel Boat's or a ship's), a [Rocket Launcher](../units/rocket-launcher.md)'s rocket 2.5 m. Arrows, bullets, javelins and fire balls break nothing, nor does a shot that hits more than 4 m above the ice (a unit on a tower).

- **Falling in:** every unit over deep water in the hole (deeper than 1.5 m) falls in and loses a tenth of its health at once, then 6 % a second while it stays in the icy water (the undead 12 %). War machines lose 25 % a second and sink. In shallow water inside a hole units just wade.
- **Swimming out:** a unit that can swim swims at half its speed to the nearest ice or shore it can stand on. Units that can't swim drown where they are, and the huge creatures can't swim out. Members of a formation are hurt but stay with their formation. The Archangel Michael and Abaddon walk the bed unharmed.
- **Drowned:** a unit that dies in the hole counts as the shooter's kill, if their players are enemies, and as drowned in the statistics.
- **Holes on the map:** walkers go round them, and a boat in a hole is free to move.
- **Freezing over:** while it freezes, a hole closes from its edges, faster the harder the frost: a Bombard's hole in about a minute and a half at -10 °C, about 13 minutes at -1 °C. Above 0 °C it stays open; when the ice thaws away, its holes go with it. A shot into a hole that is freezing over breaks the new ice again.
- **Drawn** as broken ice: the edge runs along the ice's plates, the plates round it are sunk and tilted with open cracks between them, and floes drift in the dark water ([ice quality](../options/graphics/sky-weather.md#ice-quality)). Once a hole has closed, its new ice is drawn darker and thinner for a while. Saved games keep the holes.

### Wildfires

In a heatwave or drought fires can start on dry land, from burning buildings and from flaming arrows, Greek fire and fire trebuchets coming down. Fire spreads over grass, fields and forest floor, not over rock, sand, snow, roads or water. Units within 4.5 m of the flames lose 4% of their hit points a second; buildings beside them may catch fire. Burnt trees stay charred; their wood is still there. In any weather, a tree struck by [lightning](#thunderstorms) starts a fire too, and burns at once.

Fire leaps from tree to tree only to trees that haven't burned yet, for about the first minute of a tree's fire, and not in the rain. Trees caught together flare up one after another, within about 6 seconds. The ground under a burning tree stays dangerous for about 80 seconds, less in the rain, even after the grass round it is burnt out. A burnt wood doesn't burn again, so it stops the next fire like a firebreak. Up to 100 patches of ground burn at once. Wildfires burn low over open grass and tall under trees. They leave the ground blackened; it fades over about 15 minutes, and snow hides it.

In the [wind](#wind) wildfires are worse: they break out more often, spread faster and further, mostly downwind, burn hotter and out sooner, and set buildings alight more often. In a strong wind they throw embers ahead of the fire.

### Rain and snow on burning buildings

- **Rain puts burning buildings out.** The fire dies down by itself in the rain: a fully burning building is out after about 2.5 minutes of rain, or about a minute of heavy rain. A thunderstorm's rain is in between. Its flames grow smaller as it dies down.
- **Snow on a roof slows a fire.** A building with snow on its roof burns at most half as fiercely with a full cover, and catches fire from its neighbours less often (a house about 1 time in 20 instead of 1 in 5). The fire melts the snow on its own roof, and falling snow covers it again.

## Wind

With the lobby's [Wind](../ui/frontend/skirmish/wind.md) on (on at first), a wind blows over the map, the same for every player. It works with or without the seasons, but most of its effects need them.

- **Its direction** is set in the lobby, or chosen at random, mostly from the west. It veers slowly, up to 35 degrees either way, faster in storms, unless the lobby holds it steady.
- **Its strength** follows the weather, or is fixed in the lobby. About: fog 1 m/s, heatwave 3, clear 3.5, snow 5, cloudy 5.5, rain 7, sleet 7, drought 7.5, showers 8, heavy rain 10, thunderstorm 14, blizzard 17, gale 19. It swings slowly up and down around that, and gusts.
- **With a climate** ([the map's climate](climate.md)) the wind prevails from where the latitude has it: from the north-east up to 25° N (the trade winds), from the west-south-west between 35° and 63° N (the westerlies), and from the east-north-east beyond 73° N (the polar easterlies), turning gradually in between. South of the equator: from the south-east, the west-north-west and the east-south-east. The monsoon's wet season blows from the south-west (north-west south of the equator). With the lobby's random direction, each spell of weather brings its own wind: mostly the prevailing one, now and then from anywhere, and in some climates a second favourite (the easterlies of Britain and Iceland). Rain comes mostly on the prevailing wind; clear, foggy and hot spells come more often from elsewhere. A wind often holds into the next spell while the weather stays wet or dry. A wind from the far side brings its air: an oceanic winter's easterly is a few degrees colder than its westerly; a direction chosen in the lobby is kept, though a passing front still turns it for a while (below).
- **Windiness:** with a climate and the strength by the weather, the climate makes it windier or calmer: from 0.6 times in the rainforest to 1.8 times in a maritime subarctic winter, and up to a quarter more by the sea ([the table](climate.md#how-fast-the-weather-changes)).
- **Fronts** turn it ([weather in fronts](climate.md#weather-in-fronts)). When the rain clears behind a cold front, the wind veers 30 to 60 degrees (clockwise in the north, the other way in the south) and blows up to half as hard again in squalls. When rain comes in ahead of a warm front, it backs 20 to 40 degrees and freshens a little, more steadily. A thunderstorm turns it up to 30 degrees either way and gusts it hard; a gale veers it 15 to 35 degrees. The turn eases back over about four minutes, the gusts over about two.
- **Wildfires** spread with it (above).
- **Wind chill:** the wind makes the cold bite harder, about 1.5 °C colder at 5 m/s, 3 °C at 11 m/s and almost 5 °C at 17 m/s. Units in the open freeze sooner, most of all in a blizzard. In the heat a wind cools them a little. The AI Generals feel the same.
- **Boats** sail faster before the wind and slower into it, also without the seasons ([ships](naval.md#sailing-and-the-wind)).
- **The look:** clouds, rain and snow, smoke and flames, the sea's waves, banners, trees and grass all move with it. The waves grow with the wind's strength and the open water upwind (a lake's stay small), lengthen in a strong wind and run the way it blows; they build up over seconds and a storm's sea dies down slowly. The surf breaks on the shores they run onto. The [wind gauge](../ui/hud/top-bar.md#wind-gauge) shows it.

With **Effects on the game** off in the lobby, the wind is only seen. The sea's tides are on the same tab: [Ebb and tide](tides.md).


### The undead

The Undead Legion and the Gibbering Horde feel no cold or heat, but mud drags at them much more than at the living (down to a quarter of their speed), and water drowns them twice as fast.

![A town in a harsh winter: snow on the roofs, fields fallow, the river frozen](shot:mech-weather-winter)

![Rain over a flooding river, the top bar showing the temperature and weather](shot:mech-weather-flood)

> **wkbai.** The AI Generals know the weather: they shelter from the cold, keep food back for winter, send peasants to put out lightning fires, pull units out of floods and off thawing ice.
