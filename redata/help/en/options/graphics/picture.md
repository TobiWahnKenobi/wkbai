---
title: Picture
ids: [ui/frontend/options/picture, option/exposure#exposure, option/brightness#brightness, option/contrast#contrast, option/saturation#saturation, option/hdrLook#hdr-look, option/vibrance#vibrance, option/filmicContrast#filmic-contrast, option/eyeAdaptation#eye-adaptation, option/lookTemperature#colour-temperature-and-tint, option/lookTint#colour-temperature-and-tint, option/lookShadows#shadows-midtones-and-highlights, option/lookMidtones#shadows-midtones-and-highlights, option/lookHighlights#shadows-midtones-and-highlights, option/vignette#vignette, option/filmGrain#film-grain, option/lightShaftStrength#light-shafts, option/resetPicture#reset-picture, option/hdrPipeline#hdr-pipeline, option/linearLighting#linear-lighting, option/hdrOutput#hdr-output-hdr10, option/paperWhite#hdr-paper-white-and-hdr-peak, option/hdrPeak#hdr-paper-white-and-hdr-peak]
order: 70
---

# Picture

The colours of the 3D scene, as on a television. The interface (menus, panels, text) isn't changed by them. **Cost:** none, but for the HDR look's and the HDR pipeline's small ones.

![Graphics > Picture](shot:options-picture)

## Exposure

How much light the picture takes in, as with a camera: 0.25 to 4, default 1. Values below 1 darken the scene, values above 1 brighten it.

## Brightness

Lifts or lowers every colour by the same amount: -0.5 to 0.5, default 0.

## Contrast

Spreads the colours apart from the middle grey, or draws them together: 0.25 to 2, default 1.

## Saturation

How strong the colours are: 0 (black and white) to 2 (twice as strong), default 1.

## HDR look

On (the default): the picture looks as on an HDR screen, also on an ordinary one. Bright colours keep their colour as they near white instead of washing out, the highlights fade to white softly, and the noon sky keeps its blue down to the horizon instead of a grey band. By day the picture gets a little more contrast (Filmic contrast) and colour (Vibrance), and its brightness follows what you look at (Eye adaptation). Dawn, dusk and the night look as before. Off: the colours as before. **Cost:** very small.

## Vibrance

With the HDR look on: raises weak colours more than strong ones, 0 to 1, default 0.35.

## Filmic contrast

With the HDR look on: the contrast of the picture in bright daylight, 0 (none) to 2, default 1. Under cloud and in the rain it is less, at night none, so dim scenes aren't crushed to black; when much of the view is near white (a cloudy sky, the sun) it eases off too.

## Eye adaptation

With the HDR look on (on at first): as the eye does, the picture brightens a little when you look at something dark (a forest) and darkens when you look at something bright, over a second or two, by day only. It holds back when much of the view is near white, so the sky doesn't burn out.

## Colour temperature and tint

The white balance, as on a camera, with the picture's brightness kept. **Colour temperature (cool - warm):** -1 bluer to 1 warmer (more red and yellow), default 0. **Tint (green - magenta):** -1 greener to 1 more magenta, default 0.

## Shadows, midtones and highlights

Each -1 to 1, default 0. **Shadows:** above 0 the darkest parts are lifted, below 0 they are deepened. **Midtones:** the middle of the picture brighter or darker, the black and the white kept. **Highlights:** the brightest parts brighter or dimmer.

## Vignette

The corners of the picture darker, as through an old lens: 0 (none, the default) to 1.

## Film grain

A fine grain moving over the picture, most in its middle tones, as on film: 0 (none, the default) to 1.

## Light shafts

How bright the shafts of sunlight between the cloud shadows are, with [Clouds](sky-weather.md#clouds) at Light shafts or Volumetric: 0 (none) to 4, default 1.

## Reset picture

Puts the picture's tuning back to its defaults: Exposure, Brightness, Contrast, Saturation, Vibrance, Filmic contrast, Colour temperature and tint, Shadows, midtones and highlights, Vignette, Film grain and Light shafts, and the [Bloom threshold and intensity](effects.md#bloom-threshold). The switches (HDR look, Eye adaptation, HDR pipeline, Linear lighting, HDR output) stay as they are; the page's [Default](../index.md#default) button puts those back too. Cancel undoes it, as any change.

## HDR pipeline

Off (the default). On: the 3D scene is drawn with the light above white kept, and the picture's curve (the HDR look) is applied once at the end, after the bloom, the light shafts and the see-through things, instead of in each part of the scene. The picture looks nearly the same; it is the base for Linear lighting and the HDR output. Takes effect after a restart. **Cost:** small (the picture takes more memory).

## Linear lighting

With the HDR pipeline on; off at first. Models, the ground, the grass, the water, smoke and waterfalls, the sky and the clouds add up their light in linear light, as real light adds up, and only then turn it into the screen's colours: lit sides and shadows, the sun and the sky's light mix more naturally. The light of windows and fires is as strong as without it. The picture's curve then always runs; with the HDR look off, as with Original, only the vibrance, the filmic contrast and the eye adaptation are left out.

## HDR output (HDR10)

Off (the default). On: the picture goes to the screen as HDR10, and the sun on water, fires and the sky's brightest parts shine brighter than the white of the interface, up to the screen's peak. It needs the [Direct3D 12 renderer](../system.md#renderer) and a screen Windows runs in HDR (Windows' display settings: **Use HDR**); otherwise it stays off, and the [log](../../troubleshooting.md#the-log) says why. It draws the scene as the HDR pipeline does; for Linear lighting, turn the HDR pipeline on too. Takes effect after a restart.

## HDR paper white and HDR peak

With the HDR output on. **HDR paper white (nits):** how bright white is, the interface's and the scene's ordinary white: 80 to 500, default 200. Raise it in a bright room. **HDR peak (nits, 0: the screen's):** the brightest the highlights may get, up to 4000; 0 (the default) takes the peak the screen reports, 1000 if it reports none.

> wkbai: the original has no picture controls; these are wkbai's own. With the HDR look off and the rest at their defaults the colours are unchanged.
