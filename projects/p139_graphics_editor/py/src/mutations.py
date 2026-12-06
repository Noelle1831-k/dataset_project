"""State transitions for crop, resize, rotate, adjust, annotate and filter."""

from parser import parse_int, parse_range, valid_token, MAX_DIM
from store import build_layer

MAX_ADJUST = 100
FILTERS = ("sharpen", "blur", "sepia", "invert")


def scale_pixels(pixels, new_area, old_area):
    """Exact floor rescale of non-negative exposure totals."""
    if old_area <= 0 or new_area <= 0:
        return 0
    value = pixels * new_area
    if value < 0:
        return 0
    return value // old_area


def make_layer(store, ident, w_tok, h_tok):
    """LAYER command: build and index a fresh layer."""
    if store.has(ident):
        return "DUP"
    layer, err = build_layer(ident, w_tok, h_tok)
    if err is not None:
        return err
    store.add(layer)
    return None


def crop(store, ident, x_tok, y_tok, cw_tok, ch_tok):
    """CROP command: keep an interior rectangle, rescaling the exposure sum."""
    layer = store.get(ident)
    if layer is None:
        return "NOENT"
    x = parse_range(x_tok, 0, MAX_DIM)
    y = parse_range(y_tok, 0, MAX_DIM)
    cw = parse_range(cw_tok, 1, MAX_DIM)
    ch = parse_range(ch_tok, 1, MAX_DIM)
    if x is None or y is None or cw is None or ch is None:
        return "RANGE"
    if x + cw > layer.w or y + ch > layer.h:
        return "RANGE"
    old_area = layer.w * layer.h
    old_rev = layer.rev
    layer.pixels = scale_pixels(layer.pixels, cw * ch, old_area)
    layer.w = cw
    layer.h = ch
    if old_rev > 1:
        layer.parent = layer.id + "@" + str(old_rev)
    else:
        layer.parent = "-"
    layer.rev = old_rev + 1
    return None


def resize(store, ident, nw_tok, nh_tok):
    """RESIZE command: change dimensions and rescale the exposure sum."""
    layer = store.get(ident)
    if layer is None:
        return "NOENT"
    nw = parse_range(nw_tok, 1, MAX_DIM)
    nh = parse_range(nh_tok, 1, MAX_DIM)
    if nw is None or nh is None:
        return "RANGE"
    old_area = layer.w * layer.h
    layer.pixels = scale_pixels(layer.pixels, nw * nh, old_area)
    layer.w = nw
    layer.h = nh
    layer.rev += 1
    return None


def rotate(store, ident, deg_tok):
    """ROTATE command: quarter turns swap width and height."""
    layer = store.get(ident)
    if layer is None:
        return "NOENT"
    deg = parse_int(deg_tok)
    if deg is None:
        return "RANGE"
    if deg != 0 and deg != 90 and deg != 180 and deg != 270:
        return "RANGE"
    if deg == 90 or deg == 270:
        old_w = layer.w
        layer.w = layer.h
        layer.h = old_w
    layer.angle = deg
    layer.rev += 1
    return None


def adjust(store, ident, field, delta_tok):
    """ADJUST command: clamped brightness/contrast plus a small exposure nudge."""
    layer = store.get(ident)
    if layer is None:
        return "NOENT"
    if field != "bright" and field != "contrast":
        return "BADARGS"
    delta = parse_range(delta_tok, -MAX_ADJUST, MAX_ADJUST)
    if delta is None:
        return "RANGE"
    if field == "bright":
        target = layer.bright + delta
        if target > MAX_ADJUST:
            target = MAX_ADJUST
        if target < -MAX_ADJUST:
            target = -MAX_ADJUST
        layer.bright = target
    else:
        target = layer.contrast + delta
        if target > MAX_ADJUST:
            target = MAX_ADJUST
        if target < -MAX_ADJUST:
            target = -MAX_ADJUST
        layer.contrast = target
    mag = abs(delta) * layer.w
    nudge = mag // 8
    if delta < 0:
        nudge = -nudge
    layer.pixels += nudge
    layer.rev += 1
    return None


def annotate(store, ident, tag, font_tok, shape):
    """ANNOTATE command: attach a tag, a font size and a shape name."""
    layer = store.get(ident)
    if layer is None:
        return "NOENT"
    if not valid_token(tag) or not valid_token(shape):
        return "BADARGS"
    font = parse_range(font_tok, 1, 99)
    if font is None:
        return "RANGE"
    layer.tag = tag
    layer.font = font
    layer.shape = shape
    layer.rev += 1
    return None


def apply_filter(store, ident, kind):
    """FILTER command: deterministic integer-only pixel transformations."""
    layer = store.get(ident)
    if layer is None:
        return "NOENT"
    if kind not in FILTERS:
        return "BADARGS"
    area = layer.w * layer.h
    if kind == "sharpen":
        layer.pixels += layer.pixels // 10 + 1
    elif kind == "blur":
        layer.pixels = layer.pixels // 3
    elif kind == "sepia":
        layer.pixels = layer.pixels * 3 // 2
    else:
        layer.pixels = area * 100 - layer.pixels
        if layer.pixels < 0:
            layer.pixels = 0
    layer.rev += 1
    return None
