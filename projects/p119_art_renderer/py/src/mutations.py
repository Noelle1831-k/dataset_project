"""Create, pixel update, filter and palette state transitions."""

from parser import clamp, match_enum, parse_in_range, trunc_div, is_valid_id
from store import Layer, MAX_DIM, MAX_LAYERS, MAX_PIXELS, PALETTES

FILTERS = ("INVERT", "BLUR", "POSTER", "EDGE")


def neighbor_avg(pixels, w, h, x, y, radius):
    total = 0
    count = 0
    dy = -radius
    while dy <= radius:
        ny = y + dy
        if ny < 0 or ny >= h:
            dy += 1
            continue
        dx = -radius
        while dx <= radius:
            nx = x + dx
            if nx < 0 or nx >= w:
                dx += 1
                continue
            total += pixels[ny * w + nx]
            count += 1
            dx += 1
        dy += 1
    if count == 0:
        return 0
    return total // count


def filter_targets(layer, kind, strength):
    pixels = layer.pixels
    w = layer.w
    h = layer.h
    targets = []
    if kind == "INVERT":
        for value in pixels:
            targets.append(255 - value)
    elif kind == "POSTER":
        levels = 2 + layer.texture // 2000
        for value in pixels:
            bucket = value * levels // 256
            targets.append(trunc_div(bucket * 255, levels - 1))
    elif kind == "EDGE":
        for y in range(h):
            row = y * w
            for x in range(w):
                center = pixels[row + x] * 4
                total = 0
                if y > 0:
                    total += pixels[row - w + x]
                else:
                    total += pixels[row + x]
                if y + 1 < h:
                    total += pixels[row + w + x]
                else:
                    total += pixels[row + x]
                if x > 0:
                    total += pixels[row + x - 1]
                else:
                    total += pixels[row + x]
                if x + 1 < w:
                    total += pixels[row + x + 1]
                else:
                    total += pixels[row + x]
                targets.append(clamp(center - total if center > total else total - center, 0, 255))
    else:
        radius = 1 + strength // 4000
        for y in range(h):
            for x in range(w):
                targets.append(neighbor_avg(pixels, w, h, x, y, radius))
    return targets


def handle_create(store, args):
    if len(args) != 6:
        return "ERR ARGS"
    lid = args[0]
    if not is_valid_id(lid):
        return "ERR SYNTAX"
    if store.get(lid) is not None:
        return "ERR ID_EXISTS"
    if store.size() >= MAX_LAYERS:
        return "ERR LIMIT"
    code, width = parse_in_range(args[1], 1, MAX_DIM)
    if code is not None:
        return "ERR " + code
    code, height = parse_in_range(args[2], 1, MAX_DIM)
    if code is not None:
        return "ERR " + code
    if width * height > MAX_PIXELS:
        return "ERR RANGE"
    code, base = parse_in_range(args[3], 0, 255)
    if code is not None:
        return "ERR " + code
    code, texture = parse_in_range(args[4], 0, 10000)
    if code is not None:
        return "ERR " + code
    code, stroke = parse_in_range(args[5], 1, 32)
    if code is not None:
        return "ERR " + code
    store.record("absent", lid, None)
    store.insert(Layer(lid, width, height, base, texture, stroke))
    return "OK CREATE " + lid


def handle_set(store, args):
    if len(args) != 4:
        return "ERR ARGS"
    lid = args[0]
    layer = store.get(lid)
    if layer is None:
        return "ERR ID"
    code, x = parse_in_range(args[1], 0, layer.w - 1)
    if code is not None:
        return "ERR " + code
    code, y = parse_in_range(args[2], 0, layer.h - 1)
    if code is not None:
        return "ERR " + code
    code, color = parse_in_range(args[3], 0, 255)
    if code is not None:
        return "ERR " + code
    store.record("layer", lid, layer)
    layer.pixels[y * layer.w + x] = color
    layer.edits += 1
    return "OK SET " + lid


def handle_filter(store, args):
    if len(args) != 3:
        return "ERR ARGS"
    lid = args[0]
    layer = store.get(lid)
    if layer is None:
        return "ERR ID"
    kind = match_enum(args[1], FILTERS)
    if kind is None:
        return "ERR VALUE"
    code, strength = parse_in_range(args[2], 0, 10000)
    if code is not None:
        return "ERR " + code
    store.record("layer", lid, layer)
    targets = filter_targets(layer, kind, strength)
    for index in range(len(targets)):
        current = layer.pixels[index]
        layer.pixels[index] = clamp(current + trunc_div((targets[index] - current) * strength, 10000), 0, 255)
    layer.texture = clamp(layer.texture + strength // 200, 0, 10000)
    layer.edits += 1
    return "OK FILTER " + lid + " " + kind


def handle_palette(store, args):
    if len(args) != 2:
        return "ERR ARGS"
    lid = args[0]
    layer = store.get(lid)
    if layer is None:
        return "ERR ID"
    name = match_enum(args[1], PALETTES)
    if name is None:
        return "ERR VALUE"
    store.record("layer", lid, layer)
    layer.palette = name
    pixels = layer.pixels
    for index in range(len(pixels)):
        value = pixels[index]
        if name == "SEPIA":
            pixels[index] = clamp(value * 10 // 11 + 23, 0, 255)
        elif name == "COOL":
            pixels[index] = clamp(value * 4 // 5, 0, 255)
        elif name == "WARM":
            pixels[index] = clamp(value + (255 - value) // 4, 0, 255)
    return "OK PALETTE " + lid + " " + name


def handle_del(store, args):
    if len(args) != 1:
        return "ERR ARGS"
    lid = args[0]
    layer = store.get(lid)
    if layer is None:
        return "ERR ID"
    store.record("layer", lid, layer)
    store.drop(lid)
    return "OK DEL " + lid + " " + str(store.size())
