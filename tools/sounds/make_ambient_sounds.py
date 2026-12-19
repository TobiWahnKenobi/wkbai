"""Makes wkbai's own ambient sounds (CC0, see redata/Warrior Kings Game Set/Sounds/Ambient/CREDITS.md).

Synthesised from noise, no recordings: the thunder's crack and boom and its low rumble (layered
over the original game's thunder recordings, which have nothing below 80 Hz and above 1 kHz), and
the waterfalls' roar and lighter fall, heavy surf and wave crashes, rain (light, heavy), crickets,
a summer meadow's insects, cicadas and blown sand (the loops seamless: the noise is made periodic
in the frequency domain, so the end runs into the start without a seam).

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


def audible_bass(x, amount, drive=4.0):
    """Bass heard on any speaker: deep sound below ~80 Hz is barely reproduced by laptops,
    headphones or small speakers, so saturate it and add the harmonics it makes (90-400 Hz):
    the ear hears the deep fundamental from them (the "missing fundamental")."""
    xn = x / (np.abs(x).max() + 1e-12)
    h = filt(filt(np.tanh(xn * drive), "highpass", 90, 2), "lowpass", 400, 2)
    return xn + amount * h / (np.abs(h).max() + 1e-12)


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
    tear = soft_clip(tear, 2.5)  # (its peaks tamed on their own, so they don't set the level)
    x += 0.75 * tear
    # body of the crash: mid noise under the tear, slower
    env = np.where(t >= t0, np.exp(-(t - t0) / 0.9), 0.0) * np.clip((t - t0) / 0.03, 0, 1)
    body = filt(filt(rng.standard_normal(n), "lowpass", 900), "highpass", 60, 2) * env
    x += 0.6 * body / (np.abs(body).max() + 1e-12)
    # the boom: swells over ~0.25 s, then rolls for seconds; a falling deep tone in it. Weighted
    # to 50-150 Hz (heard), not below 50 (felt only on big speakers), with its harmonics added
    tb = t0 + 0.05
    swell = np.clip((t - tb) / 0.25, 0, 1) ** 1.5
    env = swell * np.where(t >= tb, np.exp(-np.maximum(t - tb - 0.25, 0) / 1.8), 0.0)
    low = filt(filt(brown(rng, n), "lowpass", 180), "highpass", 40, 2)
    low = low * (1 + 0.5 * periodic_mod(rng, n, 2.0, 7.0)) * env  # (rumbling, not a steady hum)
    f = 75.0 * np.exp(-t / 1.2) + 40.0
    ph = 2 * np.pi * np.cumsum(f) / SR
    env = np.clip((t - tb) / 0.08, 0, 1) * np.where(t >= tb, np.exp(-np.maximum(t - tb, 0) / 1.0), 0.0)
    low = low / (np.abs(low).max() + 1e-12) + 0.7 * np.sin(ph) * env
    x += 2.2 * audible_bass(low, 0.9, 5.0)
    x = outdoor_tail(rng, x, 4.0, 0.5, 1200)
    x = soft_clip(x, 2.2)
    x *= np.clip((t[-1] - t) / 0.6, 0, 1)  # (no click at the end)
    return x


def thunder_low(seed, seconds=11.0):
    """The low rumble rolling on after a strike: swells of deep noise."""
    rng = np.random.default_rng(seed)
    n = int(seconds * SR)
    t = np.arange(n) / SR
    x = filt(filt(brown(rng, n), "lowpass", 160), "highpass", 38, 2)
    x *= 1 + 0.5 * periodic_mod(rng, n, 1.5, 6.0)  # (grumbling, not a steady hum)
    env = np.zeros(n)
    for k in range(rng.integers(5, 8)):
        c = rng.uniform(0.2, seconds * 0.65) if k else 0.25
        w = rng.uniform(0.35, 1.4)
        a = rng.uniform(0.5, 1.0) * np.exp(-c / (seconds * 0.4))
        env += a * np.exp(-0.5 * ((t - c) / w) ** 2)
    env *= np.clip(t / 0.03, 0, 1) * np.clip((t[-1] - t) / 1.0, 0, 1)
    x = audible_bass(x * env, 1.0, 5.0)
    return soft_clip(x, 2.0)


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


# ---- coast -----------------------------------------------------------------------------------

def periodic_env(n, cycles, shape):
    """An envelope repeating `cycles` times in n samples: shape(phase 0..1)."""
    ph = (np.arange(n) * cycles / n) % 1.0
    return shape(ph)


def surf_heavy(seed, seconds=24.0):
    """Heavy surf on a beach: the low rumble of the breakers, three waves a loop, each building,
    crashing (broadband) and washing back up the sand (a fizzing hiss). Seamless."""
    rng = np.random.default_rng(seed)
    n = int(seconds * SR)
    rumble = periodic_noise(rng, n, lambda f: 1 / np.sqrt(f) * np.exp(-f / 500) * (f > 25))
    crash = periodic_noise(rng, n, lambda f: 1 / np.sqrt(f) * (f > 120) * np.exp(-f / 6000))
    hiss = periodic_noise(rng, n, lambda f: (f > 1500) * np.exp(-f / 9000))
    def wave(ph):  # build 0..0.35, crash at 0.35, washing to 1
        build = np.clip(ph / 0.35, 0, 1) ** 2
        after = np.where(ph >= 0.35, np.exp(-(ph - 0.35) / 0.12), 0.0)
        return np.where(ph < 0.35, 0.25 * build, after)
    def wash(ph):
        x = np.clip((ph - 0.4) / 0.15, 0, 1) * np.exp(-np.maximum(ph - 0.55, 0) / 0.2)
        return x
    # the three waves of a loop not all alike: a phase shift and a strength each
    e_crash = np.zeros(n); e_wash = np.zeros(n)
    for k, (shift, amp) in enumerate([(0.0, 1.0), (0.05, 0.7), (-0.04, 0.85)]):
        seg = np.zeros(n)
        a, b = int(k * n / 3), int((k + 1) * n / 3)
        ph = ((np.arange(b - a) / (b - a)) + shift) % 1.0
        e_crash[a:b] = amp * wave(ph)
        e_wash[a:b] = amp * wash(ph)
    e_crash = np.convolve(e_crash, np.ones(441) / 441, mode="same")
    e_wash = np.convolve(e_wash, np.ones(441) / 441, mode="same")
    x = 0.8 * rumble / np.abs(rumble).max() * (0.6 + 0.4 * periodic_mod(rng, n, 0.05, 0.2))
    x += 1.0 * crash / np.abs(crash).max() * e_crash
    x += 0.45 * hiss / np.abs(hiss).max() * e_wash
    return soft_clip(x, 1.4)


def wave_crash(seed, kind):
    """One wave breaking, four kinds clearly unlike each other:

    plunge: a big breaker; a long swelling roar, a deep heavy boom, foam washing out for seconds.
    slap:   a small wave on rocks; little warning, a sharp bright smack and spray, over quickly.
    double: a wave breaking twice, a smaller break and a bigger one after it.
    drag:   a spilling wave on shingle; a rolling roar with no single crash, then the backwash
            dragging the pebbles, a rattle of clicks fading."""
    rng = np.random.default_rng(seed)
    secs = {"plunge": 7.0, "slap": 3.5, "double": 6.0, "drag": 7.0}[kind]
    n = int(secs * SR)
    t = np.arange(n) / SR
    x = np.zeros(n)

    def crash_at(tc, size, attack, decay, dark, boom):
        env = np.where(t >= tc, np.exp(-(t - tc) / decay), 0.0) * np.clip((t - tc) / attack, 0, 1)
        c = filt(filt(rng.standard_normal(n), "lowpass", dark), "highpass", 80, 2)
        out = size * c / np.abs(c).max() * env
        if boom:
            lo = filt(filt(brown(rng, n), "lowpass", 160), "highpass", 35, 2) * env
            out += boom * size * lo / np.abs(lo).max()
        return out

    def swell(t0, t1, level, dark=700):
        b = filt(filt(rng.standard_normal(n), "lowpass", dark), "highpass", 50, 2)
        e = np.clip((t - t0) / (t1 - t0), 0, 1) ** 3 * (t < t1 + 0.05)
        return level * b / np.abs(b).max() * e

    def foam(t0, decay, level, lo=2500, hi=6000, rate=120):
        e = np.where(t >= t0, np.exp(-(t - t0) / decay), 0.0) * np.clip((t - t0) / 0.3, 0, 1)
        f = filt(rng.standard_normal(n), "highpass", lo) + droplets(rng, n, rate, lo, hi)
        return level * f / np.abs(f).max() * e

    if kind == "plunge":
        tc = 1.4
        x += swell(0.0, tc, 0.55, 500)
        x += crash_at(tc, 1.0, 0.06, 1.1, 2500, 1.3)
        x += foam(tc + 0.4, 2.2, 0.3, 1800, 5000, 90)
    elif kind == "slap":
        tc = 0.35
        x += swell(0.05, tc, 0.2, 1500)
        x += crash_at(tc, 1.0, 0.004, 0.22, 11000, 0.25)
        x += foam(tc + 0.05, 0.8, 0.45, 3500, 9000, 400)  # spray falling back
        x = filt(x, "highpass", 150, 2)
    elif kind == "double":
        t1, t2 = 0.8, 1.75
        x += swell(0.0, t1, 0.35, 800)
        x += crash_at(t1, 0.55, 0.03, 0.45, 5000, 0.5)
        x += crash_at(t2, 1.0, 0.03, 0.9, 6500, 0.9)
        x += foam(t2 + 0.3, 1.6, 0.35)
    else:  # drag
        # the roar rising and rolling without a single crash
        tc = 1.0
        e = np.clip(t / tc, 0, 1) ** 2 * np.where(t > tc, np.exp(-(t - tc) / 1.0), 1.0)
        r = filt(filt(rng.standard_normal(n), "lowpass", 3500), "highpass", 60, 2)
        r *= 1 + 0.5 * filt(rng.standard_normal(n), "lowpass", 6, 2) / 0.05  # (rolling, uneven)
        x += 0.8 * r / np.abs(r).max() * e
        # the backwash: pebbles clicking and rattling as the water draws back, thinning out
        tb = 2.2
        clicks = np.zeros(n)
        k = int(rng.uniform(500, 700))
        at = tb + rng.exponential(0.9, k)
        for a in at[at < secs - 0.3]:
            i = int(a * SR)
            ln = int(rng.uniform(0.002, 0.006) * SR)
            fr = rng.uniform(1500, 5000)
            tt = np.arange(ln) / SR
            clicks[i:i + ln] += np.sin(2 * np.pi * fr * tt) * np.exp(-tt / (ln / SR / 3)) * rng.uniform(0.2, 1.0)
        hiss = filt(rng.standard_normal(n), "bandpass", [1500, 7000], 2)
        e2 = np.where(t >= tb, np.exp(-(t - tb) / 1.4), 0.0) * np.clip((t - tb) / 0.4, 0, 1)
        x += 0.5 * clicks / np.abs(clicks).max() + 0.25 * hiss / np.abs(hiss).max() * e2
    x *= np.clip((t[-1] - t) / 0.3, 0, 1)
    return soft_clip(x, 1.3)


# ---- rain ------------------------------------------------------------------------------------

def rain(seed, heavy, seconds=20.0):
    """Rain at the listener (stereo): a wash of fine drops and single ones ticking, heavy rain
    denser and lower, with a drumming patter under it. Seamless."""
    rng = np.random.default_rng(seed)
    n = int(seconds * SR)
    out = []
    for ch in range(2):
        wash = periodic_noise(rng, n, lambda f: (f > 300) * np.exp(-f / (9000 if heavy else 12000)) / (1 + 400 / f))
        x = wash / np.abs(wash).max() * (1.0 if heavy else 0.55)
        x *= 1.0 + 0.15 * periodic_mod(rng, n, 0.05, 0.3)
        drops = droplets(rng, n, 900 if heavy else 260, 1800, 5500)
        x += (0.5 if heavy else 0.7) * drops / np.abs(drops).max()
        if heavy:
            patter = periodic_noise(rng, n, lambda f: ((f > 80) & (f < 700)).astype(float))
            x += 0.45 * patter / np.abs(patter).max() * (1.0 + 0.3 * periodic_mod(rng, n, 0.1, 0.6))
        out.append(x)
    return np.stack(out, axis=1)


# ---- insects, sand ---------------------------------------------------------------------------

def crickets(seed, seconds=12.0):
    """Field crickets at night: several, each chirping its own pulse trains at its own pitch."""
    rng = np.random.default_rng(seed)
    n = int(seconds * SR)
    t = np.arange(n) / SR
    x = np.zeros(n)
    for _ in range(7):
        f0 = rng.uniform(3900, 5200)
        rate = rng.uniform(1.5, 3.0) * seconds / seconds   # chirps a second
        rate = round(rate * seconds) / seconds           # (whole chirps a loop: seamless)
        pulses = rng.integers(3, 5)
        ph = (t * rate + rng.uniform(0, 1)) % 1.0
        # each chirp: `pulses` short pulses in the first 25 % of its period
        pp = ph / 0.25
        gate = (pp < 1.0) * (0.5 - 0.5 * np.cos(2 * np.pi * (pp * pulses % 1.0)))
        x += np.sin(2 * np.pi * f0 * t) * gate * rng.uniform(0.2, 1.0)
    bed = periodic_noise(rng, n, lambda f: ((f > 3500) & (f < 6000)).astype(float))
    x += 0.08 * bed / np.abs(bed).max() * np.abs(x).max()
    return x


def insects_summer(seed, seconds=16.0):
    """A summer meadow by day: grasshoppers rasping in the grass, each its own rhythm and pauses,
    a fly or bee now and then buzzing past, a faint shimmer of far ones. Nothing steady and low:
    a constant drone of low tones is a road or a machine, not insects. Seamless."""
    rng = np.random.default_rng(seed)
    n = int(seconds * SR)
    t = np.arange(n) / SR
    x = np.zeros(n)

    def put(sig, at):  # add wrapped round (a seamless loop)
        idx = (at + np.arange(len(sig))) % n
        np.add.at(x, idx, sig)

    # grasshoppers: bursts of high rasping noise ("tsk-tsk-tsk"), each a pulse train, then a pause
    for _ in range(6):
        centre = rng.uniform(5500, 10000)
        pulse_rate = rng.uniform(8, 22)          # rasps a second in a burst
        level = rng.uniform(0.25, 1.0)
        at = rng.uniform(0, seconds)
        while at < seconds * 2:
            burst = rng.uniform(0.6, 2.5)
            m = int(burst * SR)
            tt = np.arange(m) / SR
            rasp = (0.5 - 0.5 * np.cos(2 * np.pi * pulse_rate * tt)) ** 3
            noise = filt(rng.standard_normal(m), "bandpass", [centre * 0.7, min(centre * 1.35, 20000)], 2)
            env = np.clip(tt / 0.15, 0, 1) * np.clip((burst - tt) / 0.2, 0, 1)
            put(noise * rasp * env * level, int(at * SR))
            at += burst + rng.uniform(1.0, 5.0)
            if at > seconds:
                break
    # flies and bees passing: a rough buzz (wing beat 150-250 Hz, heard by its harmonics),
    # rising and falling in pitch as it comes and goes, swelling and fading
    for _ in range(4):
        dur = rng.uniform(1.2, 3.0)
        m = int(dur * SR)
        tt = np.arange(m) / SR
        f0 = rng.uniform(150, 260) * (1 + 0.06 * np.tanh((dur / 2 - tt) * 3))  # (the Doppler)
        f0 *= 1 + 0.03 * np.sin(2 * np.pi * rng.uniform(4, 9) * tt)
        ph = 2 * np.pi * np.cumsum(f0) / SR
        saw = sum(np.sin(k * ph) / k for k in range(1, 30))
        saw *= 1 + 0.4 * rng.standard_normal(m).clip(-2, 2) * 0.3           # (rough, not a pure tone)
        buzz = filt(filt(saw, "highpass", 450, 2), "lowpass", 5000, 2)
        env = np.exp(-0.5 * ((tt - dur / 2) / (dur / 5)) ** 2)
        put(buzz * env * rng.uniform(0.15, 0.35), int(rng.uniform(0, seconds) * SR))
    x = x / (np.abs(x).max() + 1e-12)
    shimmer = periodic_noise(rng, n, lambda f: np.exp(-0.5 * (np.log(f / 7000.0) / 0.25) ** 2))
    shimmer *= 0.6 + 0.4 * periodic_mod(rng, n, 0.1, 0.5)
    x += 0.12 * shimmer / np.abs(shimmer).max()
    return filt(x, "highpass", 400, 2)


def cicadas(seed, seconds=10.0):
    """Cicadas in a hot summer's day: a shrill pulsing buzz, swelling in waves."""
    rng = np.random.default_rng(seed)
    n = int(seconds * SR)
    t = np.arange(n) / SR
    x = np.zeros(n)
    for _ in range(4):
        band = periodic_noise(rng, n, lambda f, c=rng.uniform(4500, 6500): np.exp(-((f - c) / 700) ** 2))
        pulse = round(rng.uniform(90, 140) * seconds) / seconds
        am = 0.5 + 0.5 * np.sin(2 * np.pi * pulse * t)
        swell = (0.5 + 0.5 * periodic_mod(rng, n, 0.1, 0.35)).clip(0)
        x += band / np.abs(band).max() * am * swell
    return x


def sand_hiss(seed, seconds=12.0):
    """Sand blown over the ground in a strong desert wind (stereo): a fine hiss in gusts."""
    rng = np.random.default_rng(seed)
    n = int(seconds * SR)
    out = []
    gust = 0.55 + 0.45 * periodic_mod(rng, n, 0.08, 0.5)
    for ch in range(2):
        h = periodic_noise(rng, n, lambda f: (f > 1800) * np.exp(-f / 10000))
        grains = droplets(rng, n, 1500, 6000, 11000)
        x = h / np.abs(h).max() + 0.3 * grains / np.abs(grains).max()
        out.append(x * gust)
    return np.stack(out, axis=1)


if __name__ == "__main__":
    for i in range(3):
        save(f"thunder_crack_{i + 1}.wav", thunder_crack(100 + i))
        save(f"thunder_low_{i + 1}.wav", thunder_low(200 + i))
    save("waterfall_roar.wav", waterfall_roar(300), peak=0.95)
    save("waterfall_light.wav", waterfall_light(400), peak=0.95)
    save("surf_heavy.wav", surf_heavy(500), peak=0.92)
    for i, kind in enumerate(["plunge", "slap", "double", "drag"]):
        save(f"wave_crash_{i + 1}.wav", wave_crash(510 + i, kind))
    save("rain_light.wav", rain(600, False), peak=0.85)
    save("rain_heavy.wav", rain(601, True), peak=0.9)
    save("crickets.wav", crickets(700), peak=0.8)
    save("insects_summer.wav", insects_summer(710), peak=0.8)
    # (cicadas.wav: a CC0 recording now, tools/sounds/cut_recordings.py; cicadas() kept as a fallback)
    save("sand_hiss.wav", sand_hiss(800), peak=0.85)
