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
    "frogs": "645706__meliaroger__ambrurl_br-serrinha-do-alambari-night-frogs-chorus-with-close-crickets_melia-roger_ortf-schoeps.wav",
}


def load(folder, key, start=None, stop=None):
    info = sf.info(os.path.join(folder, SOURCES[key]))
    a = int(start * info.samplerate) if start is not None else 0
    b = int(stop * info.samplerate) if stop is not None else None
    x, sr = sf.read(os.path.join(folder, SOURCES[key]), start=a, stop=b, always_2d=True)
    x = x.mean(axis=1)
    if sr != SR:
        g = np.gcd(sr, SR)
        x = signal.resample_poly(x, SR // g, sr // g)
    return x


def filt(x, kind, f, order=4):
    return signal.sosfilt(signal.butter(order, f, kind, fs=SR, output="sos"), x)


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
