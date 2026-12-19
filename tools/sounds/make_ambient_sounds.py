"""Makes wkbai's own ambient sounds (CC0, see redata/Warrior Kings Game Set/Sounds/Ambient/CREDITS.md).

Synthesised from noise, no recordings: the thunder's crack and boom and its low rumble (layered
over the original game's thunder recordings, which have nothing below 80 Hz and above 1 kHz), and
the waterfalls' roar and lighter fall (seamless loops: the noise is made periodic in the
frequency domain, so the end runs into the start without a seam).

    pip install numpy scipy soundfile
    python tools/sounds/make_ambient_sounds.py

The same seeds give the same files.
"""
import os
import numpy as np
import soundfile as sf
from scipy import signal

SR = 44100
OUT = os.path.join(os.path.dirname(__file__), "..", "..", "redata", "Warrior Kings Game Set", "Sounds", "Ambient")


def save(name, x, peak=0.89):
    x = x / (np.abs(x).max() + 1e-12) * peak
    os.makedirs(OUT, exist_ok=True)
    path = os.path.join(OUT, name)
    sf.write(path, x.astype(np.float32), SR, subtype="PCM_16")
    rms = 20 * np.log10(np.sqrt(np.mean(x ** 2)) + 1e-12)
    print(f"{name:28s} {len(x) / SR:5.1f} s  rms {rms:6.1f} dBFS")


def sos(kind, f, order=4):
    return signal.butter(order, f, kind, fs=SR, output="sos")


def filt(x, kind, f, order=4):
    return signal.sosfilt(sos(kind, f, order), x)


def brown(rng, n):
    x = np.cumsum(rng.standard_normal(n))
    return filt(x, "highpass", 18, 2)


def soft_clip(x, drive):
    # density and punch: the peaks squashed, the body raised
    return np.tanh(x / (np.abs(x).max() + 1e-12) * drive)


def outdoor_tail(rng, x, seconds, mix, cutoff):
    # the echo off hills and forest: noise decaying, darker than the source
    n = int(seconds * SR)
    t = np.arange(n) / SR
    ir = rng.standard_normal(n) * np.exp(-t / (seconds / 5.0))
    ir = filt(ir, "lowpass", cutoff, 2)
    ir[: int(0.03 * SR)] *= np.linspace(0, 1, int(0.03 * SR))  # (no direct sound twice)
    wet = signal.fftconvolve(x, ir)[: len(x)]
    wet /= np.abs(wet).max() + 1e-12
    return x / (np.abs(x).max() + 1e-12) + mix * wet


# ---- thunder ---------------------------------------------------------------------------------

def thunder_crack(seed):
    """A near strike: a ragged tearing crash (not one snap), then the boom swelling under it.

    A single sharp bang decaying in 0.1 s sounds like a whip; a real near strike is several
    return strokes in a fraction of a second, each a dense crackle, and the air's boom
    builds over a few tenths of a second and rolls for seconds."""
    rng = np.random.default_rng(seed)
    n = int(6.0 * SR)
    t = np.arange(n) / SR
    x = np.zeros(n)
    # the tear: dense crackle (noise gated by crowded random impulses), 3-4 return strokes
    t0 = 0.02
    strokes = [t0] + sorted(t0 + rng.uniform(0.04, 0.35, rng.integers(2, 4)))
    tear = np.zeros(n)
    for k, ts in enumerate(strokes):
        dur = rng.uniform(0.25, 0.5)
        m = (t >= ts) & (t < ts + dur * 4)
        tt = t[m] - ts
        env = np.clip(tt / 0.008, 0, 1) * np.exp(-tt / dur)
        gate = np.abs(filt(rng.standard_normal(m.sum()), "lowpass", 90, 2))  # crackle density
        gate = gate / (gate.max() + 1e-12)
        gate = 0.35 + 0.65 * gate ** 1.5
        tear[m] += rng.standard_normal(m.sum()) * env * gate * (1.0 if k == 0 else rng.uniform(0.5, 0.85))
    tear = filt(filt(tear, "highpass", 120, 2), "lowpass", 3800, 2)
    x += 1.0 * tear / (np.abs(tear).max() + 1e-12)
    # body of the crash: mid noise under the tear, slower
    env = np.where(t >= t0, np.exp(-(t - t0) / 0.9), 0.0) * np.clip((t - t0) / 0.03, 0, 1)
    body = filt(filt(rng.standard_normal(n), "lowpass", 900), "highpass", 60, 2) * env
    x += 0.7 * body / (np.abs(body).max() + 1e-12)
    # the boom: swells over ~0.25 s, then rolls for seconds; a falling sub tone in it
    tb = t0 + 0.05
    swell = np.clip((t - tb) / 0.25, 0, 1) ** 1.5
    env = swell * np.where(t >= tb, np.exp(-np.maximum(t - tb - 0.25, 0) / 1.6), 0.0)
    low = filt(brown(rng, n), "lowpass", 220) * env
    x += 1.3 * low / (np.abs(low).max() + 1e-12)
    f = 60.0 * np.exp(-t / 1.2) + 30.0
    ph = 2 * np.pi * np.cumsum(f) / SR
    env = np.clip((t - tb) / 0.12, 0, 1) * np.where(t >= tb, np.exp(-np.maximum(t - tb, 0) / 0.9), 0.0)
    x += 0.8 * np.sin(ph) * env
    x = outdoor_tail(rng, x, 4.0, 0.5, 1200)
    x = soft_clip(x, 1.8)
    x *= np.clip((t[-1] - t) / 0.6, 0, 1)  # (no click at the end)
    return x


def thunder_low(seed, seconds=11.0):
    """The low rumble rolling on after a strike: swells of deep noise."""
    rng = np.random.default_rng(seed)
    n = int(seconds * SR)
    t = np.arange(n) / SR
    x = filt(filt(brown(rng, n), "lowpass", 120), "highpass", 30, 2)
    env = np.zeros(n)
    for k in range(rng.integers(5, 8)):
        c = rng.uniform(0.2, seconds * 0.65) if k else 0.25
        w = rng.uniform(0.35, 1.4)
        a = rng.uniform(0.5, 1.0) * np.exp(-c / (seconds * 0.4))
        env += a * np.exp(-0.5 * ((t - c) / w) ** 2)
    env *= np.clip(t / 0.03, 0, 1) * np.clip((t[-1] - t) / 1.0, 0, 1)
    x = x * env
    return soft_clip(x, 1.6)


# ---- waterfalls ------------------------------------------------------------------------------

def periodic_noise(rng, n, shape):
    """Noise with the spectrum |shape(f)|, exactly periodic in n samples (a seamless loop)."""
    f = np.fft.rfftfreq(n, 1 / SR)
    mag = shape(np.maximum(f, 1.0))
    mag[0] = 0.0
    ph = rng.uniform(0, 2 * np.pi, len(f))
    return np.fft.irfft(mag * np.exp(1j * ph), n)


def periodic_mod(rng, n, lo, hi):
    """A slow random wobble between -1 and 1, periodic in n samples."""
    m = periodic_noise(rng, n, lambda f: ((f >= lo) & (f <= hi)).astype(float))
    return m / (np.abs(m).max() + 1e-12)


def churn(rng, x, n, bands, depth, lo, hi):
    """Each band of x swelling on its own: the water's churning."""
    out = np.zeros(n)
    edges = np.geomspace(bands[0], bands[1], 9)
    X = np.fft.rfft(x)
    f = np.fft.rfftfreq(n, 1 / SR)
    for a, b in zip(np.r_[0.0, edges], np.r_[edges, SR / 2]):
        part = np.fft.irfft(np.where((f >= a) & (f < b), X, 0), n)
        out += part * (1.0 + depth * periodic_mod(rng, n, lo, hi))
    return out


def droplets(rng, n, rate, f_lo, f_hi):
    """Splashes and drops: short ringing blips, wrapped round so the loop stays seamless."""
    out = np.zeros(n)
    count = int(rate * n / SR)
    for _ in range(count):
        i = rng.integers(0, n)
        ln = int(rng.uniform(0.008, 0.03) * SR)
        tt = np.arange(ln) / SR
        fr = rng.uniform(f_lo, f_hi) * (1 + 0.6 * tt / tt[-1])  # (a bubble's rising pitch)
        blip = np.sin(2 * np.pi * np.cumsum(fr) / SR) * np.exp(-tt / (ln / SR / 4)) * rng.uniform(0.2, 1.0)
        idx = (i + np.arange(ln)) % n
        out[idx] += blip
    return out


def waterfall_roar(seed, seconds=14.0):
    """A big fall: a deep, dense, steady roar, every band churning a little."""
    rng = np.random.default_rng(seed)
    n = int(seconds * SR)

    def shape(f):
        pink = 1.0 / np.sqrt(f)
        body = 1.0 + 2.2 * np.exp(-0.5 * (np.log(f / 180.0) / 1.1) ** 2)  # the thunder of it
        top = 1.0 / np.sqrt(1.0 + (f / 5000.0) ** 3)                          # spray, not hiss
        sub = f ** 2 / (f ** 2 + 28.0 ** 2)
        return pink * body * top * sub

    x = periodic_noise(rng, n, shape)
    x = churn(rng, x, n, (60, 4000), 0.28, 0.4, 5.0)
    spray = periodic_noise(rng, n, lambda f: np.exp(-0.5 * (np.log(f / 3500.0) / 0.5) ** 2))
    spray *= 1.0 + 0.6 * periodic_mod(rng, n, 2.0, 12.0)
    x = x / np.abs(x).max() + 0.12 * spray / np.abs(spray).max()
    return soft_clip(x, 1.8)


def waterfall_light(seed, seconds=12.0):
    """A small fall or a thin one in a drought: brighter, splashing, little bass."""
    rng = np.random.default_rng(seed)
    n = int(seconds * SR)

    def shape(f):
        body = np.exp(-0.5 * (np.log(f / 1600.0) / 0.9) ** 2)
        low = f ** 2 / (f ** 2 + 220.0 ** 2)
        return body * low + 0.15 / np.sqrt(f) * low

    x = periodic_noise(rng, n, shape)
    x = churn(rng, x, n, (300, 6000), 0.45, 1.0, 9.0)
    d = droplets(rng, n, 90, 700, 3500)
    x = x / np.abs(x).max() + 0.35 * d / (np.abs(d).max() + 1e-12)
    return soft_clip(x, 1.5)


if __name__ == "__main__":
    for i in range(3):
        save(f"thunder_crack_{i + 1}.wav", thunder_crack(100 + i))
        save(f"thunder_low_{i + 1}.wav", thunder_low(200 + i))
    save("waterfall_roar.wav", waterfall_roar(300), peak=0.95)
    save("waterfall_light.wav", waterfall_light(400), peak=0.95)
