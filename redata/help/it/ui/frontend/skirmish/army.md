---
title: Army Enlistment tab
order: 40
translation-of: 16b046b5b48f
---

# Army Enlistment tab <!-- #army-enlistment-tab -->

In [Valhalla mode](settings.md#standard-mode-and-valhalla-mode) you don't build an army, you enlist one before the game. This tab appears when Valhalla mode is chosen. Spend your Resource Points on companies; at the start they muster around your Manor. Start stays grey until every human player has enlisted an army.

![The Army Enlistment tab with a few companies enlisted](shot:frontend-skirmish-army)

## Alignment <!-- #alignment -->

The six buttons at the top left: **Pagan**, **Pagan Renaissance**, **Renaissance**, **Imperial Renaissance**, **Imperial** and **Random Alignment**. Each alignment has its own companies. Changing it removes the companies the new alignment can't have from your army.

**Random Alignment** picks one of the five at the start of the game, and companies of it at random while the points last. You then don't enlist anything yourself.

## Weapon platforms <!-- #weapon-platforms -->

The buttons below the alignments filter the list of companies: **All**, **HI** (heavy infantry), **LI** (light infantry), **HC** (heavy cavalry), **LC** (light cavalry) and **Misc** (the companies that are none of these).

## Resource points left <!-- #resource-points-left -->

The points you have left of the Resource Points set on the [Settings tab](settings.md#resource-points). It turns red if the army costs more than you have.

## Companies <!-- #companies -->

The companies of your alignment and the chosen platform, each with its cost in points. One you can't afford any more is grey. Click one to see its details; a double click enlists it.

## Chosen units <!-- #chosen-units -->

The companies in your army so far, with their costs. A double click on one disbands it.

## Enlist <!-- #enlist -->

Adds the selected company to your army. A company can be enlisted more than once. Grey when you can't afford it.

## Disband <!-- #disband -->

Removes the selected company from your army and gives its points back.

## The company's details <!-- #the-companys-details -->

The panel on the right shows the selected company's picture, name, unit type, cost and description.

## Saving and loading armies <!-- #saving-and-loading-armies -->

The bottom panel keeps armies for another game:

- **Filename:** the name to save the army under (up to 40 characters).
- **Save Army:** saves your alignment and companies under that name.
- **The list of saved armies:** click one to select it; a double click loads it.
- **Load Army:** replaces your army with the selected one. Companies that no longer exist are left out.

Saved armies are kept in your user folder (`%APPDATA%\wkbai\saved\Armies`).

## In multiplayer <!-- #in-multiplayer -->

A guest opens the same panel with the **Army Enlistment** button in the [guest's lobby](../multiplayer/guest.md#army-enlistment); the host sees each guest's points in the positions list. The AI Generals choose their own armies.

> wkbai: the tab follows the original's Army Enlistment, with its alignments, filters and buttons.
