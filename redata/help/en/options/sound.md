---
title: Sound
ids: [ui/frontend/options/sound, option/music#music, option/musicEnabled#music, option/musicVolume#music-volume, option/soundDevice#output, option/effectsVolume#effects-volume, option/sound3D#3d-sound, option/soundHRTF#headphone-3d-sound-hrtf, option/soundReverb#reverb]
order: 40
---

# Sound

Music, the sound effects, and how the world's sounds are placed around you.

![The Sound page](shot:options-sound)

## Music

The **Music** switch at the top of the page: **On** (the default) plays music in the menus and in the game; **Off** plays none, and stops the music playing when you press OK. Turned on again, the last music starts over.

## Music volume

How loud the music is, 0 to 100 %, default 100 %. Applied when you press OK.

## Effects volume

How loud the units, buildings, battle and interface are (the wind, thunder and waterfalls have their own volume: see [Ambience](ambience.md)), 0 to 100 %, default 100 %. Applied when you press OK.

## Output

Where the sound plays: **System default** (the default) or one of the outputs your computer has (speakers, headphones, a headset, a screen with speakers). Applied when you press OK, without a restart and without the music or the sounds stopping.

On **System default** the game follows your system: plug in headphones, or pick another output in Windows, macOS or Linux, and the sound moves there within a moment. With an output chosen, the game keeps to it; when it is unplugged, the sound moves to the system's default, and back to the chosen one once it is plugged in again (it shows as *not connected* in the list meanwhile).

## 3D Sound

On by default, as in the original. On: the world's sounds come from where they happen, left or right of the camera. Off: they all play from the middle, without direction, though still quieter the further away they are.

## Headphone 3D sound (HRTF)

Off by default. On: sounds are shaped the way your ears hear them, so that with headphones they seem to come from in front, behind, above or below. Through speakers it sounds dull; leave it off then.

## Reverb

Off by default. On: the world's sounds echo softly as over an open plain, and distant sounds lose their high notes. The music and the interface's sounds are not changed.

> wkbai: Music, the volumes and 3D Sound are the original's settings. Output, Headphone 3D sound and Reverb are wkbai's own, from its sound library (OpenAL Soft).
