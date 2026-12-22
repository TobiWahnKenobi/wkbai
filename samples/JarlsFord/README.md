# Jarl's Ford: a sample branching campaign

wkbai's sample of campaign.json version 2 and mission.json (timeline step 17.11; the RE
repo's docs/engine/campaign-json.md and docs/engine/mission-json.md). It is a mod of
format 3: copy this folder into wkbai's mods folder, and the campaign screen lists
"Jarl's Ford" beside Kingmaker.

- Four nodes on the original's 4 Peaks map (the levels are read from the game's own
  data; nothing of the game is in this folder).
- The ford: a text intro and a cinematic level (ford-intro.mission.json: the camera
  circles the ford, then the level ends). Its mission ends with a choice: spare the jarl
  (outcome "spared": the flag "mercy" becomes 1, the hall comes next) or burn his hall
  (outcome "razed": the pursuit comes next). Each outcome has its own outro text.
- The hall reads the flag: with mercy, the jarl's men bring gold and food.
- The crown, the end of both branches, reads the flag again for its last words.

All text is written in the JSON files themselves; nothing needs Language.txt.
