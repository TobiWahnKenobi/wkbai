"""Cuts wkbai's animal and fire sounds from CC0 field recordings off Freesound (see
redata/Warrior Kings Game Set/Sounds/Ambient/CREDITS.md for each file's source and author).

The recordings themselves are not in the repository: download them (a Freesound login is needed)
into one folder, keeping Freesound's file names, then

    pip install numpy scipy soundfile
    python tools/sounds/cut_recordings.py <folder>

Every sound comes out mono (OpenAL places only mono sounds in the world) at 44.1 kHz, its noise
floor faded under, faded in and out (no clicks).
"""
import os
import sys
import numpy as np
import soundfile as sf
from scipy import signal

SR = 44100
OUT = os.path.join(os.path.dirname(__file__), "..", "..", "redata", "Warrior Kings Game Set", "Sounds", "Ambient")

SOURCES = {
    "gulls": "510917__lydmakeren__seagulls_short.wav",
    "gull": "263786__steaq__seagull-single-call.ogg",
    "wolf": "500646__betchkal__cooper-creek-20160313_014852-solitary-wolf-howl-very-clear.wav",
    "sheep": "210511__yuval__sheep-bleat-outdoors.wav",
    "skylark": "635912__kinoton__skylarks-over-windy-dunes.wav",
    "fire": "770108__vrymaa__fire-chimney-stove.wav",
    "owl": "454842__thegoosington__hoot.wav",
    "woodpecker": "102972__djangoaltona__fx-woodpecker.wav",
    "cicadas": "320113__laughatlantic__cicadas.wav",
    "duck": "607225__d4xx__screaming-duck.wav",
    "quack": "791152__mari0411__quack.mp3",
    "ente": "579416__noetzli__ente-duck.wav",
    "rapids": "565737__laughatlantic__wilkies-pools-waterfalls.mp3",
    "fall_big": "699478__smjosephrn__medium-waterfall-distant.m4a",
    "fall_hill": "696495__soroar42__hill-waterfall.wav",
    "fall_mid": "437014__samuelgremaud__waterfall-2.wav",
    "fall_heavy": "588495__dankri2__waterfall.wav",
    "waves": "412308__straget__big-waves-hit-land.wav",
    "storm_beach": "717147__ghosttropic__short-sand-beach-waves-4.wav",
    "gentle_waves": "342155__nathanaellentz__waves-on-the-rocks.wav",
    "lake_waves": "614299__theflyfishingfilmmaker__gentle-waves-on-a-lake.wav",
    "calm_ocean": "578524__samsterbirdies__calm-ocean-waves.flac",
    "sand_bar": "459813__plantmonkey__waves-on-a-sand-bar.wav",
    "ocean_close": "710860__napierfreesound__ocean-close-up.wav",
    "rough_waves": "395391__sinforia__waves.wav",
    "rain_trees": "242956__acollier123__rain-fall-through-trees.wav",
    "rain_shower": "222637__tec_studio__passing-rain-shower-kauai.wav",
    "rain_heavy": "241196__presidentevil4zombie__heavy-rain-long.wav",
    "thunder_welsh": "194364__dave-welsh__thunder-clap-owb-ky-441x16.wav",
    "thunder_tail": "476738__elmoustachio__thunder-long-tail.wav",
    "thunder_johor": "652325__applecorey__thunder-johor-bahru-triple-layer.wav",
    "thunder_diarch": "128307__diarchangeli__thunder.wav",
    "thunder_aidref": "195259__aidref__thunder.wav",
    "thunder_blast": "399656__bajko__sfx_thunder-blast.wav",
    "thunder_emulius": "744722__emulius__thunder-07.wav",
    "thunder_strike": "652690__ayadrevis__thunder-strike.ogg",
    "house_fire": "196619__7778__roaring-house-fire-wall-fall-in.wav",
    "frogs": "645706__meliaroger__ambrurl_br-serrinha-do-alambari-night-frogs-chorus-with-close-crickets_melia-roger_ortf-schoeps.wav",
}


def load(folder, key, start=None, stop=None, stereo=False):
    path = os.path.join(folder, SOURCES[key])
    if path.endswith(".m4a"):  # (libsndfile reads no AAC: ffmpeg decodes it to a wav beside the script's output)
        import subprocess, tempfile
        wav = os.path.join(tempfile.mkdtemp(), "decoded.wav")
        subprocess.run(["ffmpeg", "-v", "error", "-y", "-i", path, wav], check=True)
        path = wav
    info = sf.info(path)
    a = int(start * info.samplerate) if start is not None else 0
    b = int(stop * info.samplerate) if stop is not None else None
    x, sr = sf.read(path, start=a, stop=b, always_2d=True)
    x = (x if x.shape[1] == 2 else np.repeat(x[:, :1], 2, axis=1)) if stereo else x.mean(axis=1)
    if sr != SR:
        g = np.gcd(sr, SR)
        x = signal.resample_poly(x, SR // g, sr // g, axis=0)
    return x


def filt(x, kind, f, order=4):
    return signal.sosfilt(signal.butter(order, f, kind, fs=SR, output="sos"), x, axis=0)


def cut(x, a, b, fade=0.08):
    y = x[int(a * SR):int(b * SR)].copy()
    k = min(int(fade * SR), len(y) // 3)
    y[:k] *= np.linspace(0, 1, k)
    y[-k:] *= np.linspace(1, 0, k)
    return y


def save(name, x, peak=0.89):
    x = x / (np.abs(x).max() + 1e-12) * peak
    os.makedirs(OUT, exist_ok=True)
    sf.write(os.path.join(OUT, name), x.astype(np.float32), SR, subtype="PCM_16")
    rms = 20 * np.log10(np.sqrt(np.mean(x ** 2)) + 1e-12)
    print(f"{name:24s} {len(x) / SR:5.1f} s  rms {rms:6.1f} dBFS")


def soften_rain(x, rings=(), dips=()):
    """Rain with less of the hard surfaces' sound (drops splatting on stone or concrete), gently:
    the ringing tones notched out (narrow), and only the sharpest splats above 2 kHz softened a
    little. No broad cuts: they made it dull and unnatural. Zero-phase, so the bands add back up."""
    for f0 in rings:
        b, a = signal.iirnotch(f0, 15.0, fs=SR)
        x = signal.filtfilt(b, a, x, axis=0)
    for lo_f, hi_f, amount in dips:  # (a broad ringing: its band lowered)
        x = x - amount * signal.sosfiltfilt(signal.butter(2, [lo_f, hi_f], "bandpass", fs=SR, output="sos"), x, axis=0)
    hi = signal.sosfiltfilt(signal.butter(4, 2000, "highpass", fs=SR, output="sos"), x, axis=0)
    lo = x - hi
    env = np.abs(hi)
    fast = signal.sosfiltfilt(signal.butter(1, 150, "lowpass", fs=SR, output="sos"), env, axis=0)
    slow = signal.sosfiltfilt(signal.butter(1, 6, "lowpass", fs=SR, output="sos"), env, axis=0)
    g = np.clip(3.0 * np.maximum(slow, 0.0) / np.maximum(fast, 1e-9), 0.0, 1.0) ** 0.5  # (only peaks 3x over their surroundings)
    g = signal.sosfiltfilt(signal.butter(1, 200, "lowpass", fs=SR, output="sos"), g, axis=0)
    return lo + hi * g


def save_level(name, x, rms_db, ceiling=0.95):
    """Saved at a loudness (rms in dBFS), not a peak: the files a bed cross-fades between match.
    Peaks above the ceiling are rounded off softly."""
    x = x * 10 ** (rms_db / 20) / (np.sqrt(np.mean(x ** 2)) + 1e-12)
    over = np.abs(x) > ceiling * 0.8
    x[over] = np.sign(x[over]) * (ceiling * 0.8 + ceiling * 0.2 * np.tanh((np.abs(x[over]) - ceiling * 0.8) / (ceiling * 0.2)))
    save(name, x, peak=np.abs(x).max())


def events(x, threshold_db, pad=0.15, gap=0.35, shortest=0.3):
    """The loud stretches of a recording (each call): (start, end) in seconds."""
    hop = int(0.02 * SR)
    level = np.array([np.sqrt(np.mean(x[i:i + hop] ** 2)) for i in range(0, len(x), hop)])
    on = 20 * np.log10(level + 1e-12) > threshold_db
    spans, i = [], 0
    while i < len(on):
        if on[i]:
            j = i
            while j < len(on) and (on[j] or on[j:j + int(gap / 0.02)].any()):
                j += 1
            a, b = i * 0.02 - pad, j * 0.02 + pad
            if b - a >= shortest + 2 * pad:
                spans.append((max(a, 0.0), min(b, len(x) / SR)))
            i = j
        else:
            i += 1
    return spans


def gate_floor(x, threshold_db, reduce_db=18.0):
    """The recording's hiss between calls pushed down (a soft gate), so it doesn't hiss in game."""
    env = np.abs(signal.hilbert(x))
    env = filt(env, "lowpass", 8, 2)
    open_ = np.clip((20 * np.log10(np.abs(env) + 1e-12) - threshold_db) / 6.0 + 0.5, 0, 1)
    open_ = filt(open_, "lowpass", 15, 2).clip(0, 1)
    floor = 10 ** (-reduce_db / 20)
    return x * (floor + (1 - floor) * open_)


def seamless(x, a, b, cross=2.0):
    """x[a:b] as a seamless loop: its end crossfaded (equal power) into its start."""
    y = x[int(a * SR):int(b * SR)]
    c = int(cross * SR)
    t = np.linspace(0, np.pi / 2, c)
    if y.ndim == 2:
        t = t[:, None]
    head, tail = y[:c], y[-c:]
    body = y[c:-c] if len(y) > 2 * c else y[c:c]
    return np.concatenate([tail * np.cos(t) + head * np.sin(t), body])


def main(folder):
    # gulls: the flock calling (14 s), split in two; and one call on its own
    g = filt(load(folder, "gulls"), "highpass", 250, 2)
    save("gulls_1.wav", cut(g, 0.2, 8.4, 0.2))
    save("gulls_2.wav", cut(g, 7.8, 14.4, 0.3))
    save("gull_call.wav", cut(filt(load(folder, "gull"), "highpass", 250, 2), 0.0, 10.0, 0.01))

    # wolves: the three howls of a lone wolf at night (heard far off: the floor gated down)
    w = filt(load(folder, "wolf"), "highpass", 120, 2)
    w = gate_floor(w, -48)
    spans = events(w, -40, pad=0.4, gap=1.5, shortest=3.0)
    for i, (a, b) in enumerate(spans[:3]):
        save(f"wolf_{i + 1}.wav", cut(w, a, b, 0.3))

    # sheep: single bleats
    s = filt(load(folder, "sheep"), "highpass", 150, 2)
    s = gate_floor(s, -55)
    spans = events(s, -45, pad=0.12, gap=0.3, shortest=0.4)
    for i, (a, b) in enumerate(spans[:6]):
        save(f"sheep_{i + 1}.wav", cut(s, a, b, 0.05))

    # skylarks: their song high over a field (the wind under it filtered off), its level evened
    # out (they come and go in the recording), a seamless 34 s loop
    k = filt(filt(load(folder, "skylark"), "highpass", 2200, 6), "lowpass", 9000, 2)
    env = filt(np.abs(k), "lowpass", 0.3, 2)
    env = np.maximum(env, np.percentile(env, 60) * 0.25)
    k = k / env * np.median(env)
    k = np.tanh(k / (np.percentile(np.abs(k), 99.9) + 1e-12)) * 0.9
    save("skylarks.wav", seamless(k, 1.0, 37.0), peak=0.8)

    # fire: crackling and popping, close to the flames; four cuts to layer over the original's roars
    f = filt(load(folder, "fire"), "highpass", 90, 2)
    for i, a in enumerate([1.5, 8.0, 14.0, 20.0]):
        save(f"fire_crackle_{i + 1}.wav", cut(f, a, a + 4.5, 0.25))

    # owl: a tawny owl's hoots at night (the recording's hiss filtered and gated off): each hoot,
    # the short call, and the whole exchange (hoot, call, hoot)
    o = filt(filt(load(folder, "owl"), "highpass", 450, 4), "lowpass", 2800, 4)
    o = gate_floor(o, -40, 24.0)
    for i, (a, b) in enumerate([(2.45, 4.1), (8.05, 8.75), (8.85, 10.9), (2.45, 10.9)]):
        save(f"owl_{i + 1}.wav", cut(o, a, b, 0.06))

    # woodpecker: its drum rolls on a trunk, each on its own (the wood round it kept, lowered)
    d = filt(load(folder, "woodpecker"), "highpass", 300, 4)
    d = gate_floor(d, -42, 12.0)
    spans = events(d, -38, pad=0.15, gap=0.3, shortest=0.8)
    for i, (a, b) in enumerate(spans[:6]):
        save(f"woodpecker_{i + 1}.wav", cut(d, a, b, 0.08))

    # cicadas: a hot summer's day in Provence, a seamless 36 s loop
    c = filt(load(folder, "cicadas"), "highpass", 1200, 4)
    save("cicadas.wav", seamless(c, 1.0, 39.0, 2.0), peak=0.8)

    # ducks: a duck quacking, cut between its quacks into groups of one to three (the recording
    # rises to a scream: its loudest quacks left out)
    q = filt(load(folder, "duck"), "highpass", 300, 4)
    for i, (a, b) in enumerate([(0.0, 1.4), (1.4, 2.95), (2.95, 4.55), (0.0, 2.2), (2.2, 2.95), (3.75, 4.55)]):
        save(f"duck_{i + 1}.wav", cut(q, a, b, 0.03))
    save("duck_7.wav", cut(filt(load(folder, "quack"), "highpass", 300, 4), 0.0, 1.0, 0.02))  # (another duck, one quack)
    e = gate_floor(filt(load(folder, "ente"), "highpass", 250, 4), -40, 12.0)  # (a small duck, quick quacks)
    save("duck_8.wav", cut(e, 0.0, 2.65, 0.03))
    save("duck_9.wav", cut(e, 0.35, 1.25, 0.03))

    # rapids: water tumbling over rocks between pools (a gentle fall), a seamless 25 s loop
    r = filt(load(folder, "rapids"), "highpass", 90, 2)
    save("rapids.wav", seamless(r, 1.0, 28.0, 2.0), peak=0.85)

    # waterfalls: the heaviest, close (a Swedish fall in full flood), a big fall's deep roar heard
    # from a little way off (Mesa Falls), two smaller
    # falls close by (a hill's, one in the south of France); their level evened out (no swell at the loop's seam), seamless loops
    def even(x):
        env = filt(np.abs(x), "lowpass", 0.5, 2)
        return x / np.maximum(env, 1e-6) * np.median(env)
    save("waterfall_big.wav", seamless(even(filt(load(folder, "fall_big"), "highpass", 30, 2)), 0.3, 15.4, 2.5), peak=0.9)
    save("waterfall_hill.wav", seamless(even(filt(load(folder, "fall_hill"), "highpass", 40, 2)), 0.2, 8.7, 1.5), peak=0.9)
    save("waterfall_heavy.wav", seamless(even(filt(load(folder, "fall_heavy", 5.0, 55.0), "highpass", 30, 2)), 1.0, 48.0, 3.0), peak=0.9)
    save("waterfall_mid.wav", seamless(even(filt(load(folder, "fall_mid"), "highpass", 40, 2)), 1.0, 33.5, 2.5), peak=0.9)

    # the sea: big Baltic waves breaking on the shore. The surf loop from the roughest minute, and
    # the four biggest waves on their own (each from its swell to its foam), layered with ours
    w = filt(load(folder, "waves"), "highpass", 35, 2)
    save("surf_waves.wav", seamless(w, 195.0, 257.0, 3.0), peak=0.9)
    level = filt(np.abs(w), "lowpass", 1.0, 2)
    peaks, _ = signal.find_peaks(level, distance=int(5.0 * SR))
    peaks = [p for p in peaks if 4.0 * SR < p < len(w) - 6.0 * SR]
    for i, p in enumerate(sorted(sorted(peaks, key=lambda p: -level[p])[:4])):
        save(f"wave_crash_{5 + i}.wav", cut(w, p / SR - 2.5, p / SR + 4.5, 0.4))

    # a stormy beach heard from further back: the continuous roar under the surf in a gale
    b = filt(load(folder, "storm_beach"), "highpass", 30, 2)
    save("surf_storm.wav", seamless(b, 1.0, 34.5, 3.0), peak=0.9)

    # slow gentle waves washing on rocks: a calm sea's or a lake's shore (the boat engine heard in
    # the recording's low end filtered off), its swells evened a little, a seamless loop
    g = filt(load(folder, "gentle_waves"), "highpass", 200, 4)
    env = filt(np.abs(g), "lowpass", 0.15, 2)
    g = g / np.maximum(env, 1e-6) * np.median(env) * 0.5 + g * 0.5 / np.median(env) * np.median(env)
    save_level("waves_gentle.wav", seamless(g, 0.5, 34.5, 3.0), -36.0)  # (the original's lapping: -37.5 dBFS)

    # more shores, by kind and weather, each at the loudness of its bed (they cross-fade): a lake's
    # gentle waves; a calm sea's slow swells; moderate waves on a sand bar and close up at the
    # water's edge; rough waves for the surf
    save_level("lake_waves.wav", seamless(filt(load(folder, "lake_waves", 20.0, 68.0), "highpass", 120, 4), 0.0, 48.0, 3.0), -36.0)
    save_level("sea_calm.wav", seamless(filt(load(folder, "calm_ocean", 10.0, 58.0), "highpass", 60, 2), 0.0, 48.0, 3.0), -36.0)
    save_level("sea_sandbar.wav", seamless(filt(load(folder, "sand_bar", 2.0, 58.0), "highpass", 60, 2), 0.0, 56.0, 3.0), -20.8)  # (the original's waves)
    save_level("sea_close.wav", seamless(filt(load(folder, "ocean_close", 2.0, 50.0), "highpass", 60, 2), 0.0, 48.0, 3.0), -20.8)
    save_level("surf_rough.wav", seamless(filt(load(folder, "rough_waves", 0.0, 56.0), "highpass", 70, 2), 0.0, 56.0, 3.0), -18.7)

    # rain, heard all round the listener (stereo; a mono recording made stereo from two stretches
    # of itself that don't overlap), matched to the levels the game's rain was tuned for (light -17,
    # heavy -16.5 dBFS). Light: rain dripping through trees, a field's rain; heavy: a downpour's
    # steady middle (Kauai), a long heavy rain after its first seconds' bang
    def pair(x, a, b, shift):
        return np.stack([x[int(a * SR):int(b * SR)], x[int((a + shift) * SR):int((b + shift) * SR)]], axis=1)
    # (the field recording, Opticreep's, left out: mostly drops splatting on a hard surface)
    t = soften_rain(filt(load(folder, "rain_trees", stereo=True), "highpass", 150, 4), rings=(7820, 8320))
    save_level("rain_trees.wav", seamless(t, 2.0, 76.0, 3.0), -19.0)  # (its drips peaky)
    k = soften_rain(filt(load(folder, "rain_shower", 28.0, 100.0), "highpass", 120, 4))
    # (its two sides from stretches that don't overlap: overlapping ones were heard as an echo,
    # the same drops again on the other side seconds later)
    save_level("rain_shower.wav", seamless(pair(k, 0.0, 34.0, 36.0), 0.0, 34.0, 3.0), -16.5)
    d = soften_rain(filt(load(folder, "rain_heavy", 6.0, 45.5, stereo=True), "highpass", 90, 4), rings=(1704, 2750))
    save_level("rain_downpour.wav", seamless(d, 0.0, 39.5, 3.0), -16.5)

    # thunder by distance (each strike plays one): near, a sharp loud strike; middle, a rolling
    # peal; far, only a low rumble. Each from its first sound (its quiet lead-in cut) to its tail
    def thunder(key, a, b, fade_out=1.5):
        x = filt(load(folder, key), "highpass", 25, 2)
        y = cut(x, a, b, 0.02)
        k = int(fade_out * SR)
        y[-k:] *= np.linspace(1, 0, k) ** 2
        return y
    for i, (key, a, b) in enumerate([("thunder_welsh", 13.2, 34.0), ("thunder_aidref", 1.4, 22.0),
                                     ("thunder_blast", 0.0, 16.0), ("thunder_johor", 24.4, 36.0)]):
        save(f"thunder_near_{i + 1}.wav", thunder(key, a, b))
    for i, (key, a, b) in enumerate([("thunder_tail", 0.8, 30.0), ("thunder_diarch", 0.0, 25.0),
                                     ("thunder_emulius", 0.5, 8.6)]):
        save(f"thunder_mid_{i + 1}.wav", thunder(key, a, b, 1.0))
    for i, (key, a, b) in enumerate([("thunder_strike", 0.3, 22.0), ("thunder_johor", 18.0, 23.8)]):
        save(f"thunder_far_{i + 1}.wav", thunder(key, a, b, 1.5))

    # a big fire's roar (a house burning; the wall falling in at 15 s left out): two loops, for
    # the wildfires' big fronts
    h = filt(load(folder, "house_fire"), "highpass", 35, 2)
    save("fire_roar_1.wav", seamless(h, 0.5, 14.3, 2.0), peak=0.9)
    save("fire_roar_2.wav", seamless(h, 19.5, 30.0, 2.0), peak=0.9)

    # frogs: a night chorus at the water (the recording's close crickets turned down, our own
    # crickets play apart), a seamless 40 s loop from a steady stretch
    r = load(folder, "frogs", 8.0, 56.0)
    r = filt(filt(r, "highpass", 180, 2), "lowpass", 7000, 2)
    crickets = signal.sosfiltfilt(signal.butter(4, [2600, 6500], "bandpass", fs=SR, output="sos"), r)  # (zero phase)
    r = r - 0.75 * crickets
    save("frogs.wav", seamless(r, 2.0, 46.0, 3.0), peak=0.85)


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    main(sys.argv[1])
