"""Filter state transitions: target colour maths, integer blending, invariant clamps."""

import analytics
import history

INTENSITY_MIN = 0
INTENSITY_MAX = 100


def clamp8(value):
    if value < 0:
        return 0
    if value > 255:
        return 255
    return value


def blend(channel, target, intensity):
    weighted = (100 - intensity) * channel
    weighted += intensity * target
    return clamp8(weighted // 100)


def target_for(name, red, green, blue):
    if name == "bw":
        tone = analytics.luma(red, green, blue)
        return (tone, tone, tone)
    if name == "sepia":
        sr = (393 * red + 769 * green + 119 * blue) // 1000
        sg = (196 * red + 687 * green + 169 * blue) // 1000
        sb = (68 * red + 534 * green + 24 * blue) // 1000
        return (sr, sg, sb)
    if name == "vintage":
        vr = (85 * red + 15 * green) // 100 + 30
        vg = (10 * red + 90 * green) // 100 + 10
        vb = (20 * green + 80 * blue) // 100 + 25
        return (vr, vg, vb)
    if name == "invert":
        return (255 - red, 255 - green, 255 - blue)
    if name == "artistic":
        ar = (blue // 64) * 64 + 32
        ag = (red // 64) * 64 + 16
        ab = (green // 64) * 64
        return (ar, ag, ab)
    return None


def apply_filter(store, image, name, intensity):
    pushed = history.push(store, image)
    if not pushed:
        return "ERR HISTORY_FULL"
    pixels = image.pixels
    for idx in range(image.count):
        base = idx * 3
        red = pixels[base]
        green = pixels[base + 1]
        blue = pixels[base + 2]
        targets = target_for(name, red, green, blue)
        if targets is None:
            return "ERR BAD_FILTER"
        pixels[base] = blend(red, targets[0], intensity)
        pixels[base + 1] = blend(green, targets[1], intensity)
        pixels[base + 2] = blend(blue, targets[2], intensity)
    image.last_filter = name
    image.applied += 1
    tone = analytics.mean_luma(image)
    return "OK FILTER %s %s %d %d" % (image.ident, name, intensity, tone)
