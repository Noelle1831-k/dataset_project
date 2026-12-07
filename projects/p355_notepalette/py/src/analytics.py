"""Integer-only color metrics, hue bucketing and palette aggregates."""


def tdiv(a, b):
    """Truncating division toward zero with a positive divisor."""
    if b <= 0:
        return 0
    if a < 0:
        return -((-a) // b)
    return a // b


def lum_of(col):
    return (col["r"] * 299 + col["g"] * 587 + col["b"] * 114) // 1000


def hue_of(col):
    r = col["r"]
    g = col["g"]
    b = col["b"]
    mx = r
    if g > mx:
        mx = g
    if b > mx:
        mx = b
    mn = r
    if g < mn:
        mn = g
    if b < mn:
        mn = b
    delta = mx - mn
    if delta == 0:
        return -1
    if mx == r:
        hue = tdiv(60 * (g - b), delta)
    elif mx == g:
        hue = 120 + tdiv(60 * (b - r), delta)
    else:
        hue = 240 + tdiv(60 * (r - g), delta)
    if hue < 0:
        hue += 360
    if hue >= 360:
        hue -= 360
    return hue


def bucket_of(col):
    hue = hue_of(col)
    if hue < 0:
        return -1
    return hue // 30


def popcount(mask):
    bits = 0
    while mask:
        bits += mask & 1
        mask = mask >> 1
    return bits


def hue_mask(colors):
    mask = 0
    for col in colors:
        bucket = bucket_of(col)
        if bucket >= 0:
            mask = mask | (1 << bucket)
    return mask


def palette_stats(colors):
    count = len(colors)
    total = 0
    lo = 255
    hi = 0
    for col in colors:
        value = lum_of(col)
        total += value
        if value < lo:
            lo = value
        if value > hi:
            hi = value
    if count == 0:
        return {"n": 0, "avg": 0, "min": 0, "max": 0,
                "buckets": 0, "contrast": 100}
    avg = total // count
    mask = hue_mask(colors)
    contrast = ((hi + 13) * 100) // (lo + 13)
    return {"n": count, "avg": avg, "min": lo, "max": hi,
            "buckets": popcount(mask), "contrast": contrast}


def score_of(stats):
    spread = stats["max"] - stats["min"]
    return stats["buckets"] * 1000 + stats["avg"] * 2 + spread


def aggregate(store):
    palettes = store.count()
    total = 0
    colors = 0
    mask = 0
    for pid in store.ids():
        entries = store.palettes[pid]["colors"]
        colors += len(entries)
        mask = mask | hue_mask(entries)
        for col in entries:
            total += lum_of(col)
    if colors == 0:
        return {"palettes": palettes, "colors": 0, "avg": 0, "buckets": 0}
    return {"palettes": palettes, "colors": colors,
            "avg": total // colors, "buckets": popcount(mask)}
