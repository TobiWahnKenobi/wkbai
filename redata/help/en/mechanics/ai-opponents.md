---
title: AI opponents
ids: [mechanics/ai-opponents, mechanic/ai, mechanic/ai-generals, mechanic/ai-difficulty, mechanic/ai-tiers, mechanic/ministries#the-ministry-ai, mechanic/lua-ai, mechanic/ai-at-sea#the-ai-at-sea, mechanic/naval-ai#the-ai-at-sea, mechanic/colonies#the-ai-at-sea]
order: 180
---

# AI opponents

Computer players are **AI Generals**: named lords, each with a portrait, a story and a personality. You pick them in the lobby, or let the game pick at random ([the skirmish lobby](help:ui/frontend/skirmish)).

## Tiers

Each General has a tier, which mainly sets how large an army and town it may have:

| Tier | Population limit |
|---|---|
| **Conscript** | half the human player's |
| **Veteran** | three quarters of the human player's |
| **Elite** | the full limit |

## Personality

A General's personality is a set of stats, each from 0 to 100. The [AI General Editor](help:ui/frontend/generaleditor) makes Generals of your own with them:

- **War:** economic or military, raiding or siege, its preferred path (Pagan, Renaissance or Imperial), infantry or cavalry, heavy or light troops, leadership, fervour.
- **Diplomacy:** fawning, neutral or arrogant in its messages, how often it talks and makes offers, greed, treachery, pride, friendliness, chattiness ([diplomacy](diplomacy.md)).

## How the AI plays

The AI of *Warrior Kings: Battles* is mostly game-set script, the "Kingmaker" AI, which wkbai runs as it is:

- it lays out towns and villages, sends peasants to work and builds along its chosen path;
- it trains the best unit it can for each role, falling back to cheaper ones when it lacks the building, the research or the money;
- it musters armies to defend, raid and besiege, garrisons towers and calls up militia when attacked;
- it uses priests' powers, spies and diplomacy as its personality says.

## wkbai's AI choices

> **wkbai.** Besides the original scripts, wkbai offers more ways for an AI General to play:

| Choice | Where | What runs |
|---|---|---|
| **The Kingmaker scripts** (default) | | the original's scripts, with wkbai's war layer: it defends its palace, towns and peasants, sends attack waves sized to the population limit, strikes back and retreats when outmatched |
| **A Lua AI** | the players tab's AI button, for the selected AI position ([players](help:ui/frontend/skirmish/players/luaai)) | a Lua script plays that General (the bundled *Advanced*, or one from a mod); the war layer is off for it |
| **Ministries** | the same button, for the selected AI position; also with a Lua AI | the General becomes a government of departments under a strategist, on top of the scripts ([below](#the-ministry-ai)) |

- **Aggressive AI** (lobby setting, on by default): the Kingmaker AI builds its barracks and stables first (with the [ministry AI](#the-ministry-ai), one Barracks and then farms before the Stables), keeps a minimum of peasants, focuses its attacks on its nearest enemy, and shares farmers between its settlements. Off, the AI plays as the original's scripts alone, which is much more passive.
- **Free peasants for the AI** (lobby setting, on by default): every AI gets the price of a peasant, 50 food, every 30 seconds for the first 20 minutes. Turn it off for an AI that starts on the same terms as you ([settings](help:ui/frontend/skirmish/settings/aiFreePeasants)).
- **Weather and night:** wkbai's AIs shelter from the cold, store food for winter, fight fires and may wait for the night to attack ([seasons and weather](seasons-weather.md)).
- **At sea:** every AI uses ships where the map has water between it and its enemies ([below](#the-ai-at-sea)).
- **Archers and kiting:** an AI soldier gives up a chase it isn't gaining on, and AI armies leave out enemies their soldiers can't reach, so you can no longer lead them round in circles or pin them against water. An AI's own archers that fire as they fall back still count as free to defend its home.
- **Players who leave** a multiplayer game can be taken over by an AI General ([multiplayer](multiplayer.md)).

## The ministry AI

> **wkbai.** Chosen per AI position with the players tab's AI button ([players](help:ui/frontend/skirmish/players/luaai)).

The General becomes a government of departments (economy, labour, builders, research, war, intelligence, diplomacy, and at sea an admiralty) under a strategist, on top of the Kingmaker scripts. The departments act only on what the General's own units and buildings have seen.

- **What it sees:** your units while they are within sight range of one of its own units or buildings (an ally's don't count), and your buildings once it has seen them. An army it hasn't seen doesn't alarm it, its raiders and archers don't go for units hidden from them, and its spies need to have found your palace first. Two things it does know without looking: where each player starts, as the lobby shows it, and what [the AI at sea](#the-ai-at-sea) uses to choose its landings and targets, which is the same for every AI and not limited by sight.
- **What it remembers:** it remembers your units after they leave its sight, but trusts a sighting less the older it is: a marching army's fades within a minute or two, a building's lasts for many minutes. It reckons with where an army was heading, so one marching towards its buildings worries it more than one marching away. When its picture of an army near its home has faded, it sends one fast soldier to look again. It forgets a unit it saw die, one that is gone when it sees the place again, and any it hasn't seen for three minutes. It uses militia as lookouts only when it has nobody else and an enemy is close.

- **War:** its war department sends its Generals on missions: raze a town, kill peasants, tie the enemy down. It goes for an enemy palace only with at least 20 soldiers free; smaller armies raze other buildings and raid instead. It defends its own towns and peasants first and calls up militia when attacked, only as many as its soldiers fall short. When enemies come at its palace, its defenders first gather there (within about 80 m), calling back stragglers, and strike back only once those gathered are strong enough, rather than running in one by one. It counts Monks and Hordes among its fighters, for defence and attack alike. It trains soldiers before more buildings, and posts a scout as a watch on the way into its land. An enemy army landing anywhere on its home island makes its guard bigger, and brings its missions home when the landing is stronger than what is at home. How soon it calls its missions home (for a threat at home, an army coming, a landing) follows its personality: a military General holds on longer, an economic one comes home sooner. In a game of two, the opening raises no more than 60 peasants until its home guard stands, so its soldiers come sooner; with three or more players it doesn't hold them back. How near the nearest enemy starts changes the opening too: between 400 and 600 m, in a game of two without nights, it stops at 25 peasants instead of 60; under 400 m it builds an early [Tavern](../buildings/tavern-wood.md) (and the Shop it needs) from minute 2, for [Mercenaries](../units/mercenary.md), who cost gold but no food. **A rush at home:** when six or more enemies come within 250 m of its palace and outmatch its defence by half again, all its peasants but five take up arms as militia, and keep fighting until a minute after the last of them was seen; while five or more of its soldiers are free, the war layer leaves them fighting instead of sending them back to work. When the danger is over, militia with no enemy near them become peasants again and go back to the fields. **At the palace door:** when the enemy there is stronger than all its soldiers, the peasants working close by run away instead of working on among the enemy. After a raid that damaged several buildings, up to five peasants at a time repair them.
- **Campaigns against the palace:** from about minute 25, once it knows where an enemy palace stands, it raises a field army of at least 30 against it, larger against a strong guard. Its General is given a list: the soldiers still needed, one or two Sappers and two or three Battering Rams, and a Mangonel for a General who likes sieges. The General sets aside a share of what comes in for that list alone, which nothing else may spend, and buys from it. While the army gathers, the Sappers build the Rams (or a Trebuchet, where researched) at the meeting point, and the army marches with them when the list is done, or after about 8 minutes. Meanwhile only raids and decoys go out to keep you busy, and its spies wait to set their fires until it marches.
- **Character:** how much it builds up before it strikes and how much it uses guile come from the General's personality and alignment. A builder raises a bigger campaign and holds back small attacks before the first one; a cunning General sends a decoy as the campaign marches.
- **Economy:** with Aggressive AI on, it lays out up to ten farms after its first Barracks, before it builds its Stables. Later it builds more farms as soon as it has 250 wood to spare, and an idle peasant of its own goes to an unworked farm of its own within about 200 m before it goes to cut wood. Once its Manor has become a Keep, it builds a [Windmill](../buildings/windmill.md) by a store that many farms deliver to and a [Sawmill](../buildings/sawmill.md) by one that many woodcutters deliver to, on the workers' side so their way home passes it, with a Guildhall first when the mill needs one. It saves the wood for them.
- **Every unit its alignment has:** once its line soldiers stand, it also trains supports (priests, monks, druids, succubi), engines, monsters and spies. It trains no more supports than its plan asks for: an Imperial computer player keeps 2 or 3 Monks for each Monastery, not dozens. Its Sappers build Rocket Launchers and Trebuchets. Its units use their powers: Possess, Desecrate, the curses and storms, the summons, Trigger Explosives. Supports and spies go with its attacks on palaces and towns, the engines first. It builds the buildings and researches the research these units need ahead of its usual plan, so it fields them sooner, and in games of four it is stronger. Its supports keep behind the fighting line and step back when a soldier comes near, its engines shoot towers and forts first, and its spies work alone: they scout the barracks, then set fire to the least guarded buildings.
- **The top tier:** it saves food, wood and gold for the next building of its plan and for the top researches (Undead Legion, Summon Abaddon, the Sacrifice for the Archangel, Crusade, the Bombard Upgrade, Gunpowder, Rocketry), mines more gold while it saves, and builds the Observatory and Arcanum the Undead Legion needs. So in long games it brings out its strongest units sooner.
- **Raids:** its raiders go for the enemy's monks first, since they heal the wounded, then for the peasants. Its archers step back from soldiers who come too close before they shoot again.
- **Winter:** with the seasons and farmers wintering indoors, late in autumn it works out how many farmers it needs to keep 1.5 times the food it eats, and sends the rest to cut wood until spring ([peasants in winter](peasant-lodging.md#winter)).
- **Its colonies:** it keeps back the gold a colony's Manor or its Castle needs, and mines for it ([the AI at sea](#the-ai-at-sea)).
- **Night attacks:** with peasant lodging, when the peasants have gone indoors for the night (its own and so its enemies'), it sends no raids on peasants but attacks sooner and with a smaller lead.
- **Building:** it keeps its building sites about 275 m clear of an enemy's palace, and lays no village on land its peasants can't walk to.
- **Diplomacy:** it remembers. What it loses to a player leaves a grudge (twice as deep from a player it trusted), and tribute from a player leaves gratitude; both fade over some minutes. A deep grudge leads to war and draws its attacks; trust brings peace offers and alliances, and offers to it are accepted when it trusts you enough. A treacherous General may break an alliance with one it doesn't trust ([diplomacy](diplomacy.md)).

## The AI at sea

> **wkbai.** The original's AI never uses ships.

Every AI (the Kingmaker scripts, Aggressive AI, a Lua AI and the ministry AI) reads the map. Where water lies between it and its enemies, and the sea is the shorter way or the only one, it builds a [Dock](../buildings/dock-wood.md), trains [Cogs](../units/cog.md) and war boats, ferries its armies over, lands them at a safe shore, regroups and attacks. Its war boats fight enemy ships, go for enemy docks and shoot at the coast.

- **Colonies:** an AI may settle other islands for their resources. It either builds a Manor of its own on the island, where it is allowed to and the island holds enough to repay it, or opens a supply route by sea: the island village's cart to a dock, a Cog to the home dock, a cart to the Manor ([supply lines](../commands/set-up-oversea-supply-route.md)).
- **Settlers at sea:** they board a Cog that has stopped near them, and the Cog sails close in to the shore for those still waiting; if it can't, they walk to the shore by it. War boats sail with the settlers' Cog, and after settlers have been lost at an island, none go there again without two war boats.
- **A Castle sooner:** where an island is worth a Manor but the AI may not build one yet, it puts up the building that opens the Keep, then the one that opens the Castle, as the game's rules allow; the Castle's waits until there is gold for it.
- **Saved games** keep every AI's ships, ferries and colonies (and the ministry AI's missions at sea), so a loaded game goes on with them.
- **Island maps:** "3 Isles" and "Four Islands" still don't take AI Generals in the lobby, as in the original.

![The lobby's player list with three AI Generals of different tiers](shot:mech-ai-lobby)
