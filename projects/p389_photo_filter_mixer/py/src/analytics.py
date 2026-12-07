"""Integer filter evaluation, intensity blending and aggregate statistics."""

def idiv(num, den):
    """Truncate toward zero explicitly so all languages agree on signs."""
    sign = 1
    work = num
    if work < 0:
        sign = -1
        work = -work
    return sign * (work // den)

def clamp8(v):
    if v < 0:
        return 0
    if v > 255:
        return 255
    return v

def luma(r, g, b):
    return (299 * r + 587 * g + 114 * b) // 1000

def eval_filter(store, filt, r, g, b):
    """Render one pixel through a filter definition (recursive for CHAIN)."""
    op = filt.op
    if op == "TINT":
        return (clamp8(r + filt.a), clamp8(g + filt.b), clamp8(b + filt.c))
    if op == "SCALE":
        return (clamp8(idiv(r * filt.a, 10000)), clamp8(idiv(g * filt.b, 10000)),
                clamp8(idiv(b * filt.c, 10000)))
    if op == "CONTRAST":
        return (clamp8(128 + idiv((r - 128) * filt.a, 10000)),
                clamp8(128 + idiv((g - 128) * filt.a, 10000)),
                clamp8(128 + idiv((b - 128) * filt.a, 10000)))
    if op == "INVERT":
        return (255 - r, 255 - g, 255 - b)
    if op == "GRAY":
        y = luma(r, g, b)
        return (y, y, y)
    if op == "DUOTONE":
        y = luma(r, g, b)
        v = clamp8(filt.a + idiv((filt.b - filt.a) * y, 255))
        return (v, v, v)
    if op == "CHAIN":
        first = store.find_filter(filt.refs[0])
        second = store.find_filter(filt.refs[1])
        r, g, b = eval_filter(store, first, r, g, b)
        return eval_filter(store, second, r, g, b)
    return (r, g, b)

def apply_buffer(store, px, filt, bp):
    """Blend the original buffer with the fully filtered buffer by basis points."""
    out = []
    i = 0
    while i + 2 < len(px):
        r = px[i]
        g = px[i + 1]
        b = px[i + 2]
        fr, fg, fb = eval_filter(store, filt, r, g, b)
        out.append(idiv(r * (10000 - bp) + fr * bp, 10000))
        out.append(idiv(g * (10000 - bp) + fg * bp, 10000))
        out.append(idiv(b * (10000 - bp) + fb * bp, 10000))
        i += 3
    return out

def mix_buffer(store, px, left, right, t):
    """Blend two independent filter renders; `t` weights the right filter."""
    out = []
    i = 0
    while i + 2 < len(px):
        r = px[i]
        g = px[i + 1]
        b = px[i + 2]
        lr, lg, lb = eval_filter(store, left, r, g, b)
        rr, rg, rb = eval_filter(store, right, r, g, b)
        out.append(idiv(lr * (10000 - t) + rr * t, 10000))
        out.append(idiv(lg * (10000 - t) + rg * t, 10000))
        out.append(idiv(lb * (10000 - t) + rb * t, 10000))
        i += 3
    return out

def compute_stats(img):
    total = 0
    clipped = 0
    lum = []
    for i in range(img.n):
        base = i * 3
        r = img.px[base]
        g = img.px[base + 1]
        b = img.px[base + 2]
        y = luma(r, g, b)
        lum.append(y)
        total += y
        if r == 0 or g == 0 or b == 0 or r == 255 or g == 255 or b == 255:
            clipped += 1
    lum.sort()
    return {
        "mean": total // img.n,
        "median": lum[(img.n - 1) // 2],
        "min": lum[0],
        "max": lum[-1],
        "clipped": clipped,
    }

def format_stats(img, stats):
    return "STATS %s pixels=%d mean=%d median=%d min=%d max=%d clipped=%d" % (
        img.id, img.n, stats["mean"], stats["median"], stats["min"],
        stats["max"], stats["clipped"])
