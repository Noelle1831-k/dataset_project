"""Aggregate statistics and HSV-based complement generation."""

from parser import format_hex, trunc_div

SCHEMES = ("comp", "analog", "triad")


def luminance(color):
    return trunc_div(299 * color[0] + 587 * color[1] + 114 * color[2], 1000)


def rgb_to_hsv(color):
    r, g, b = color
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
        hue = 0
    elif mx == r:
        hue = trunc_div(60 * (g - b), delta)
    elif mx == g:
        hue = 120 + trunc_div(60 * (b - r), delta)
    else:
        hue = 240 + trunc_div(60 * (r - g), delta)
    while hue < 0:
        hue += 360
    hue = hue % 360
    sat = 0 if mx == 0 else trunc_div(delta * 100, mx)
    return (hue, sat, mx)


def hsv_to_rgb(hue, sat, val):
    h = hue % 360
    if sat <= 0:
        return (val, val, val)
    if sat > 100:
        sat = 100
    mx = val
    mn = trunc_div(mx * (100 - sat), 100)
    delta = mx - mn
    sector = h // 60
    frac = h % 60
    rise = trunc_div(delta * frac, 60)
    fall = trunc_div(delta * (60 - frac), 60)
    if sector == 0:
        return (mx, mn + rise, mn)
    if sector == 1:
        return (mn + fall, mx, mn)
    if sector == 2:
        return (mn, mx, mn + rise)
    if sector == 3:
        return (mn, mn + fall, mx)
    if sector == 4:
        return (mn + rise, mn, mx)
    return (mx, mn, mn + fall)


def harmony_colors(scheme, base):
    hue, sat, val = rgb_to_hsv(base)
    if scheme == "comp":
        partner = (hue + 180) % 360
        shade = trunc_div(val * 70, 100)
        return [hsv_to_rgb(hue, sat, val), hsv_to_rgb(partner, sat, val),
                hsv_to_rgb(partner, sat, shade)]
    if scheme == "analog":
        return [hsv_to_rgb((hue - 30) % 360, sat, val), hsv_to_rgb(hue, sat, val),
                hsv_to_rgb((hue + 30) % 360, sat, val)]
    return [hsv_to_rgb(hue, sat, val), hsv_to_rgb((hue + 120) % 360, sat, val),
            hsv_to_rgb((hue + 240) % 360, sat, val)]


def median_of(values):
    if not values:
        return 0
    ordered = sorted(values)
    size = len(ordered)
    mid = size // 2
    if size % 2 == 1:
        return ordered[mid]
    return trunc_div(ordered[mid - 1] + ordered[mid], 2)


def stats_line(store):
    lums = []
    total = 0
    for record in store.all_photos():
        for color in record.colors:
            value = luminance(color)
            lums.append(value)
            total += value
    colors = len(lums)
    mean = 0 if colors == 0 else trunc_div(total, colors)
    median = median_of(lums)
    return ("STATS photos=" + str(store.photo_count()) + " colors=" + str(colors)
            + " palettes=" + str(store.palette_count()) + " mean_lum=" + str(mean)
            + " median_lum=" + str(median))


def harmony_lines(scheme, colors):
    lines = ["HARMONY " + scheme + " " + str(len(colors))]
    for color in colors:
        lines.append(format_hex(color))
    return lines
