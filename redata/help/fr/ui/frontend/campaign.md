---
title: Campaign
order: 40
translation-of: 8d86f06629a9
---

# Campaign <!-- #campaign -->

The Kingmaker campaign is a war of conquest over 22 provinces. Each campaign is kept under a name of its own (a profile): which provinces you have taken, and the resources, population and advances you carry from one province to the next. This screen starts a new campaign or carries on with one; the provinces themselves are on the [campaign map](campaign-map.md).

![The Campaign screen](shot:frontend-campaign)

## The campaign <!-- #the-campaign -->

With a mod that brings campaigns of its own ([making campaigns and missions](../../mechanics/campaigns-and-missions.md)), a button on the left, under the starting resources, shows the chosen campaign, `< Kingmaker >` at first; a click goes on to the next one. The title then names the campaign, the list shows only the games started in that campaign, and the starting resources are shown only for a campaign that has them. Without such a mod there is only Kingmaker, and no button.

## Starting resources <!-- #starting-resources -->

The panel on the left sets how a **new** campaign begins:

- **Starting Food, Starting Materials, Starting Gold:** 0 to 10,000 each (500, 500 and 200 at first), in steps of 100, 100 and 50.
- **Pagan Advance, Imperial Advance, Renaissance Advance:** 0 to 3 each: how far along each research path you start.

Hold the **-** or **+** button to step faster. These values are used only when you press New Campaign; a loaded campaign keeps its own.

## Your campaigns <!-- #your-campaigns -->

The campaigns you have started. Click one to select it; a double click loads it.

## Enter Campaign Name <!-- #enter-campaign-name -->

The name for a new campaign, up to 40 characters.

## New Campaign <!-- #new-campaign -->

Starts a campaign under the typed name with the starting resources on the left, plays the campaign's intro if it has one, and opens its map. Enter in the name field does the same. If a campaign of that name exists, you are asked whether to overwrite it.

## Load Campaign <!-- #load-campaign -->

Opens the selected campaign's map. A double click on it does the same.

## Delete <!-- #delete -->

Deletes the selected campaign after asking. It can't be undone.

## Back <!-- #back -->

Returns to the [main menu](main.md).

## Conseils <!-- #tips -->

- The population limit of a new campaign is the one set in the skirmish lobby's [Settings tab](skirmish/settings.md#population-limit).
- Your campaigns are kept in your user folder (`%APPDATA%\wkbai\saved\Campaigns`).

> wkbai: campaigns are kept in wkbai's own files, not in the original's profile files, so the original's campaigns can't be carried over. A campaign's file is written whole or not at all, so a crash or a power cut while it is saved keeps the campaign as it was.
