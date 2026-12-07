"""State transitions: create, paint, noise, blend and seamless tiling."""

from parser import clamp, in_range, parse_uint, valid_id
from store import Layer, checksum
from analytics import err

MASK = 0xFFFFFFFF
MODES = ("mix", "add", "sub", "mul")


def noise_delta(seed, x, y, scale, intensity):
    """Deterministic 32-bit hash noise, identical in C, C++ and JS."""
    h = (seed * 1103515245 + x * 73856093 + y * 19349663 + scale * 83492791) & MASK
    h = (h ^ (h >> 13)) & MASK
    h = (h * 1274126177) & MASK
    h = (h ^ (h >> 16)) & MASK
    span = 2 * intensity + 1
    return int(h % span) - intensity


def do_layer(store, history, args):
    if len(args) != 4:
        return err("BADARGS")
    lid = args[0]
    width = parse_uint(args[1])
    height = parse_uint(args[2])
    seed = parse_uint(args[3])
    if not valid_id(lid):
        return err("BADARGS")
    if not in_range(width, 1, 64) or not in_range(height, 1, 64):
        return err("RANGE")
    if not in_range(seed, 0, 999999):
        return err("RANGE")
    if store.has(lid):
        return err("EXISTS")
    store.add(Layer(lid, width, height, seed))
    history.record(lid, None)
    return "OK LAYER %s %d %d %d" % (lid, width, height, seed)


def do_set(store, history, args):
    if len(args) != 4:
        return err("BADARGS")
    lid = args[0]
    x = parse_uint(args[1])
    y = parse_uint(args[2])
    value = parse_uint(args[3])
    layer = store.get(lid)
    if layer is None:
        return err("NOENT")
    if not in_range(x, 0, layer.w - 1) or not in_range(y, 0, layer.h - 1):
        return err("RANGE")
    if not in_range(value, 0, 255):
        return err("RANGE")
    history.record(lid, layer.clone())
    layer.put(x, y, value)
    return "OK SET %s %d %d %d" % (lid, x, y, value)


def do_fill(store, history, args):
    if len(args) != 6:
        return err("BADARGS")
    lid = args[0]
    x = parse_uint(args[1])
    y = parse_uint(args[2])
    fw = parse_uint(args[3])
    fh = parse_uint(args[4])
    value = parse_uint(args[5])
    layer = store.get(lid)
    if layer is None:
        return err("NOENT")
    if not in_range(x, 0, 63) or not in_range(y, 0, 63):
        return err("RANGE")
    if not in_range(fw, 1, 64) or not in_range(fh, 1, 64):
        return err("RANGE")
    if not in_range(value, 0, 255):
        return err("RANGE")
    if x >= layer.w or y >= layer.h:
        return err("RANGE")
    x_end = x + fw
    if x_end > layer.w:
        x_end = layer.w
    y_end = y + fh
    if y_end > layer.h:
        y_end = layer.h
    history.record(lid, layer.clone())
    changed = 0
    for row in range(y, y_end):
        for col in range(x, x_end):
            layer.put(col, row, value)
            changed += 1
    return "OK FILL %s %d" % (lid, changed)


def do_noise(store, history, args):
    if len(args) != 3:
        return err("BADARGS")
    lid = args[0]
    scale = parse_uint(args[1])
    intensity = parse_uint(args[2])
    layer = store.get(lid)
    if layer is None:
        return err("NOENT")
    if not in_range(scale, 1, 16) or not in_range(intensity, 0, 64):
        return err("RANGE")
    history.record(lid, layer.clone())
    changed = 0
    for row in range(layer.h):
        for col in range(layer.w):
            delta = noise_delta(layer.seed, col, row, scale, intensity)
            before = layer.get(col, row)
            after = clamp(before + delta, 0, 255)
            if after != before:
                changed += 1
            layer.put(col, row, after)
    return "OK NOISE %s %d %d" % (lid, changed, checksum(layer))


def blend_value(mode, base, other, alpha):
    """All four modes floor the weighted result after exact integer scaling."""
    if mode == "mix":
        return (base * (1000 - alpha) + other * alpha) // 1000
    if mode == "add":
        return clamp(base + (other * alpha) // 1000, 0, 255)
    if mode == "sub":
        return clamp(base - (other * alpha) // 1000, 0, 255)
    product = (base * other) // 255
    return (base * (1000 - alpha) + product * alpha) // 1000


def do_blend(store, history, args):
    if len(args) != 4:
        return err("BADARGS")
    lid = args[0]
    mode = args[1]
    src_id = args[2]
    alpha = parse_uint(args[3])
    layer = store.get(lid)
    if layer is None:
        return err("NOENT")
    if mode not in MODES:
        return err("MODE")
    other = store.get(src_id)
    if other is None:
        return err("NOENT")
    if other.w != layer.w or other.h != layer.h:
        return err("DIM")
    if not in_range(alpha, 0, 1000):
        return err("RANGE")
    history.record(lid, layer.clone())
    right = list(other.pixels)
    for index in range(len(layer.pixels)):
        layer.pixels[index] = blend_value(mode, layer.pixels[index], right[index], alpha)
    return "OK BLEND %s %s %d %d" % (lid, mode, alpha, checksum(layer))


def do_tile(store, history, args):
    if len(args) != 1:
        return err("BADARGS")
    lid = args[0]
    layer = store.get(lid)
    if layer is None:
        return err("NOENT")
    history.record(lid, layer.clone())
    source = list(layer.pixels)
    changed = 0
    for row in range(layer.h):
        up = (row - 1 + layer.h) % layer.h
        down = (row + 1) % layer.h
        for col in range(layer.w):
            left = (col - 1 + layer.w) % layer.w
            right = (col + 1) % layer.w
            acc = source[row * layer.w + col] * 2
            acc += source[row * layer.w + left] + source[row * layer.w + right]
            acc += source[up * layer.w + col] + source[down * layer.w + col]
            fresh = acc // 6
            if fresh != source[row * layer.w + col]:
                changed += 1
            layer.put(col, row, fresh)
    return "OK TILE %s %d %d" % (lid, changed, checksum(layer))
