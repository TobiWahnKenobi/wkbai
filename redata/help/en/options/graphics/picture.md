---
title: Picture
ids: [ui/frontend/options/picture, option/exposure#exposure, option/brightness#brightness, option/contrast#contrast, option/saturation#saturation, option/hdrLook#hdr-look, option/vibrance#vibrance, option/filmicContrast#filmic-contrast, option/eyeAdaptation#eye-adaptation]
order: 70
---

# Picture

The colours of the 3D scene, as on a television. The interface (menus, panels, text) isn't changed by them. **Cost:** none, but for the HDR look's very small one.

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

> wkbai: the original has no picture controls; these are wkbai's own. With the HDR look off and the rest at their defaults the colours are unchanged.
