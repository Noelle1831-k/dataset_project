"""Wave metric computation and deterministic ASCII column rendering."""
from parser import isqrt, trunc_div


def _sign(value):
    if value > 0:
        return 1
    if value < 0:
        return -1
    return 0


def compute_metrics(track):
    """Integer-only peak/energy/mean/rms/zcr/crest/median summary."""
    samples = track["samples"]
    count = len(samples)
    if count == 0:
        return {
            "count": 0,
            "peak": 0,
            "energy": 0,
            "mean": 0,
            "rms": 0,
            "zcr": 0,
            "crest": 0,
            "median": 0,
        }
    peak = 0
    energy = 0
    total = 0
    for value in samples:
        magnitude = value if value >= 0 else -value
        if magnitude > peak:
            peak = magnitude
        energy += value * value
        total += value
    mean = trunc_div(total, count)
    rms = isqrt(energy // count)
    zcr = 0
    prev = 0
    for value in samples:
        sign = _sign(value)
        if sign != 0 and prev != 0 and sign != prev:
            zcr += 1
        if sign != 0:
            prev = sign
    ordered = sorted(samples)
    if count % 2 == 1:
        median = ordered[count // 2]
    else:
        median = trunc_div(ordered[count // 2 - 1] + ordered[count // 2], 2)
    crest = 0 if rms == 0 else trunc_div(peak * 1000, rms)
    return {
        "count": count,
        "peak": peak,
        "energy": energy,
        "mean": mean,
        "rms": rms,
        "zcr": zcr,
        "crest": crest,
        "median": median,
    }


def wave_char(value):
    magnitude = value if value >= 0 else -value
    if magnitude == 0:
        return "_"
    if magnitude < 1500:
        base = "A"
    elif magnitude < 4000:
        base = "B"
    elif magnitude < 8000:
        base = "C"
    else:
        base = "D"
    return base if value > 0 else base.lower()


def render_wave(track):
    """Project the visible sample span onto at most 64 columns."""
    samples = track["samples"]
    count = len(samples)
    if count == 0:
        return "-"
    width = (count * 100) // track["zoom"]
    if width < 1:
        width = 1
    if width > 64:
        width = 64
    span = (count * 100) // track["zoom"]
    if span < width:
        span = width
    start = track["pan"]
    if start > count - width:
        start = count - width
    if start < 0:
        start = 0
    if start + span > count:
        span = count - start
    flip = track["rot"] > 90 or track["rot"] < -90
    chars = []
    for col in range(width):
        low = (span * col) // width
        high = (span * (col + 1)) // width
        if high <= low:
            high = low + 1
        total = 0
        for idx in range(low, high):
            total += samples[start + idx]
        avg = trunc_div(total, high - low)
        if flip:
            avg = -avg
        chars.append(wave_char(avg))
    return "".join(chars)
