"""State-changing image operations: creation, pixel edits and enhancement."""

from parser import valid_id
from store import MAX_HISTORY, MAX_PIXELS
from history import push_snapshot


def load_image(store, ident, w, h, seed):
    if not valid_id(ident):
        return "ERR BAD_ID"
    if w < 1 or h < 1 or w > 64 or h > 64 or w * h > MAX_PIXELS:
        return "ERR SIZE"
    if seed < 0 or seed > 1000000000:
        return "ERR SEED"
    problem = store.create(ident, w, h, seed)
    if problem is not None:
        return "ERR " + problem
    return "OK %s %d %d" % (ident, w, h)


def set_pixel(store, ident, x, y, value):
    image = store.get(ident)
    if image is None:
        return "ERR NO_IMAGE"
    if x < 0 or x >= image.w or y < 0 or y >= image.h:
        return "ERR RANGE"
    if value < 0 or value > 255:
        return "ERR VALUE"
    if len(image.history) >= MAX_HISTORY:
        return "ERR HISTORY"
    old = image.pixels[image.index(x, y)]
    push_snapshot(image)
    image.pixels[image.index(x, y)] = value
    return "OK %s %d %d %d %d" % (ident, x, y, old, value)


def build_integral(pixels, w, h):
    stride = w + 1
    prefix = [0] * (stride * (h + 1))
    for y in range(1, h + 1):
        row_total = 0
        for x in range(1, w + 1):
            row_total += pixels[(y - 1) * w + (x - 1)]
            prefix[y * stride + x] = prefix[(y - 1) * stride + x] + row_total
    return prefix


def square_sum(prefix, stride, x0, y0, x1, y1):
    return (prefix[(y1 + 1) * stride + (x1 + 1)]
            - prefix[y0 * stride + (x1 + 1)]
            - prefix[(y1 + 1) * stride + x0]
            + prefix[y0 * stride + x0])


def enhance_image(store, ident, radius, strength):
    image = store.get(ident)
    if image is None:
        return "ERR NO_IMAGE"
    if radius < 1 or radius > 3:
        return "ERR RADIUS"
    if strength < 0 or strength > 400:
        return "ERR STRENGTH"
    if strength > 0 and len(image.history) >= MAX_HISTORY:
        return "ERR HISTORY"
    pixels = image.pixels
    width = image.w
    height = image.h
    prefix = build_integral(pixels, width, height)
    stride = width + 1
    enhanced = []
    changed = 0
    for y in range(height):
        for x in range(width):
            x0 = max(0, x - radius)
            y0 = max(0, y - radius)
            x1 = min(width - 1, x + radius)
            y1 = min(height - 1, y + radius)
            count = (x1 - x0 + 1) * (y1 - y0 + 1)
            total = square_sum(prefix, stride, x0, y0, x1, y1)
            average = total // count
            old = pixels[y * width + x]
            delta = old - average
            if delta >= 0:
                adjust = (delta * strength) // 100
            else:
                adjust = -(((-delta) * strength) // 100)
            value = old + adjust
            if value < 0:
                value = 0
            elif value > 255:
                value = 255
            if value != old:
                changed += 1
            enhanced.append(value)
    if strength > 0:
        push_snapshot(image)
    image.pixels = enhanced
    return "OK %s %d %d" % (ident, changed, sum(enhanced))
