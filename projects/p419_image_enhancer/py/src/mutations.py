from analytics import clamp, div_trunc, luma
from parser import MAX_DIM, MAX_IMAGES, parse_args, parse_int, valid_id
from store import Image


def _err(code):
    return "ERR " + code


def _create(store, history, tokens):
    if len(tokens) != 7:
        return _err("BAD_ARGS")
    iid = tokens[1]
    if not valid_id(iid):
        return _err("BAD_ID")
    nums = parse_args(tokens[2:], 5)
    if nums is None:
        return _err("BAD_ARGS")
    w, h, r, g, b = nums
    if w < 1 or w > MAX_DIM or h < 1 or h > MAX_DIM:
        return _err("RANGE")
    if r < 0 or r > 255 or g < 0 or g > 255 or b < 0 or b > 255:
        return _err("RANGE")
    if store.has(iid):
        return _err("DUP_ID")
    if store.count() >= MAX_IMAGES:
        return _err("CAPACITY")
    history.record(iid, None)
    pixels = [r, g, b] * (w * h)
    store.add(Image(iid, w, h, pixels))
    return "OK CREATE %s %d %d" % (iid, w, h)


def _set(store, history, tokens):
    if len(tokens) != 7:
        return _err("BAD_ARGS")
    iid = tokens[1]
    if not valid_id(iid):
        return _err("BAD_ID")
    nums = parse_args(tokens[2:], 5)
    if nums is None:
        return _err("BAD_ARGS")
    image = store.get(iid)
    if image is None:
        return _err("NO_IMAGE")
    x, y, r, g, b = nums
    if x < 0 or x >= image.w or y < 0 or y >= image.h:
        return _err("RANGE")
    if r < 0 or r > 255 or g < 0 or g > 255 or b < 0 or b > 255:
        return _err("RANGE")
    history.record(iid, image.clone())
    image.put(x, y, r, g, b)
    return "OK SET %s %d %d" % (iid, x, y)


def _adjust(store, history, tokens):
    if len(tokens) != 5:
        return _err("BAD_ARGS")
    iid = tokens[1]
    if not valid_id(iid):
        return _err("BAD_ID")
    nums = parse_args(tokens[2:], 3)
    if nums is None:
        return _err("BAD_ARGS")
    image = store.get(iid)
    if image is None:
        return _err("NO_IMAGE")
    bright, contrast_bp, sat_bp = nums
    if bright < -255 or bright > 255:
        return _err("RANGE")
    if contrast_bp < 0 or contrast_bp > 20000:
        return _err("RANGE")
    if sat_bp < 0 or sat_bp > 20000:
        return _err("RANGE")
    history.record(iid, image.clone())
    for pos in range(0, len(image.pix), 3):
        r = clamp(128 + div_trunc((image.pix[pos] - 128) * contrast_bp, 10000) + bright)
        g = clamp(128 + div_trunc((image.pix[pos + 1] - 128) * contrast_bp, 10000) + bright)
        b = clamp(128 + div_trunc((image.pix[pos + 2] - 128) * contrast_bp, 10000) + bright)
        gray = luma(r, g, b)
        r = clamp(gray + div_trunc((r - gray) * sat_bp, 10000))
        g = clamp(gray + div_trunc((g - gray) * sat_bp, 10000))
        b = clamp(gray + div_trunc((b - gray) * sat_bp, 10000))
        image.pix[pos] = r
        image.pix[pos + 1] = g
        image.pix[pos + 2] = b
    return "OK ADJUST %s %d %d" % (iid, image.w, image.h)


def _filter(store, history, tokens):
    if len(tokens) < 3:
        return _err("BAD_ARGS")
    iid = tokens[1]
    if not valid_id(iid):
        return _err("BAD_ID")
    image = store.get(iid)
    if image is None:
        return _err("NO_IMAGE")
    name = tokens[2]
    if name not in ("invert", "gray", "sepia", "threshold"):
        return _err("FILTER")
    arg = 0
    if name == "threshold":
        if len(tokens) != 4:
            return _err("BAD_ARGS")
        value = parse_int(tokens[3])
        if value is None:
            return _err("BAD_ARGS")
        if value < 0 or value > 255:
            return _err("RANGE")
        arg = value
    elif len(tokens) != 3:
        return _err("BAD_ARGS")
    history.record(iid, image.clone())
    for pos in range(0, len(image.pix), 3):
        r, g, b = image.pix[pos], image.pix[pos + 1], image.pix[pos + 2]
        if name == "invert":
            image.pix[pos], image.pix[pos + 1], image.pix[pos + 2] = 255 - r, 255 - g, 255 - b
        elif name == "gray":
            value = luma(r, g, b)
            image.pix[pos], image.pix[pos + 1], image.pix[pos + 2] = value, value, value
        elif name == "sepia":
            image.pix[pos] = clamp((r * 3930 + g * 7690 + b * 1680) // 10000)
            image.pix[pos + 1] = clamp((r * 3490 + g * 6860 + b * 1680) // 10000)
            image.pix[pos + 2] = clamp((r * 2720 + g * 5340 + b * 1310) // 10000)
        else:
            value = 255 if luma(r, g, b) >= arg else 0
            image.pix[pos], image.pix[pos + 1], image.pix[pos + 2] = value, value, value
    return "OK FILTER %s %s" % (iid, name)


def _crop(store, history, tokens):
    if len(tokens) != 7:
        return _err("BAD_ARGS")
    nums = parse_args(tokens[3:], 4)
    if nums is None:
        return _err("BAD_ARGS")
    x, y, w, h = nums
    image = store.get(tokens[1])
    if image is None:
        return _err("NO_IMAGE")
    if x < 0 or y < 0 or w < 1 or h < 1 or x + w > image.w or y + h > image.h:
        return _err("RANGE")
    history.record(image.iid, image.clone())
    pixels = []
    for yy in range(y, y + h):
        for xx in range(x, x + w):
            pixels.extend(image.pixel(xx, yy))
    store.images[image.iid] = Image(image.iid, w, h, pixels)
    return "OK CROP %s %d %d" % (image.iid, w, h)


def _resize(store, history, tokens):
    if len(tokens) != 5:
        return _err("BAD_ARGS")
    nums = parse_args(tokens[3:], 2)
    if nums is None:
        return _err("BAD_ARGS")
    nw, nh = nums
    image = store.get(tokens[1])
    if image is None:
        return _err("NO_IMAGE")
    if nw < 1 or nw > MAX_DIM or nh < 1 or nh > MAX_DIM:
        return _err("RANGE")
    history.record(image.iid, image.clone())
    pixels = []
    for yy in range(nh):
        sy = yy * image.h // nh
        for xx in range(nw):
            sx = xx * image.w // nw
            pixels.extend(image.pixel(sx, sy))
    store.images[image.iid] = Image(image.iid, nw, nh, pixels)
    return "OK RESIZE %s %d %d" % (image.iid, nw, nh)


def _transform(store, history, tokens):
    if len(tokens) < 3:
        return _err("BAD_ARGS")
    iid = tokens[1]
    if not valid_id(iid):
        return _err("BAD_ID")
    mode = tokens[2]
    if mode == "CROP":
        return _crop(store, history, tokens)
    if mode == "RESIZE":
        return _resize(store, history, tokens)
    if mode == "DELETE":
        if len(tokens) != 3:
            return _err("BAD_ARGS")
        image = store.get(iid)
        if image is None:
            return _err("NO_IMAGE")
        history.record(iid, image.clone())
        store.remove(iid)
        return "OK DELETE %s" % iid
    return _err("BAD_ARGS")


def execute(store, history, tokens):
    """Dispatch one mutation and return its protocol response."""
    command = tokens[0]
    if command == "CREATE":
        return _create(store, history, tokens)
    if command == "SET":
        return _set(store, history, tokens)
    if command == "ADJUST":
        return _adjust(store, history, tokens)
    if command == "FILTER":
        return _filter(store, history, tokens)
    if command == "TRANSFORM":
        return _transform(store, history, tokens)
    return _err("UNKNOWN_CMD")
