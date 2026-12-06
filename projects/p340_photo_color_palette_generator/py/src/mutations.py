"""State transitions for canvas creation, rectangle paint and shading."""

import history
from parser import parse_hex, parse_id, parse_int, parse_scalar, channel, pack_color
from store import (
    MAX_DIM,
    MAX_PIXELS,
    UNSET,
    cell_index,
    create_image,
    find_image,
    has_image,
    rect_cells,
    valid_rect,
)


def cmd_img(store, args):
    if len(args) != 3:
        return ["ERR SYNTAX"]
    ident = parse_id(args[0])
    if ident is None:
        return ["ERR ARG"]
    width = parse_int(args[1])
    height = parse_int(args[2])
    if width is None or height is None:
        return ["ERR ARG"]
    if width < 1 or height < 1 or width > MAX_DIM or height > MAX_DIM:
        return ["ERR RANGE"]
    if width * height > MAX_PIXELS:
        return ["ERR RANGE"]
    if has_image(store, ident):
        return ["ERR DUP"]
    create_image(store, ident, width, height)
    history.record(store, "IMG", ident, [], [])
    return ["OK IMG %s %d %d" % (ident, width, height)]


def resolve_target(store, args, need_color):
    """Shared arity/id/geometry validation for SET and SHADE."""
    expect = 6 if need_color else 6
    if len(args) != expect:
        return None, "ERR SYNTAX"
    ident = parse_id(args[0])
    if ident is None:
        return None, "ERR ARG"
    image = find_image(store, ident)
    if image is None:
        return None, "ERR ID"
    coords = []
    for pos in range(1, 5):
        value = parse_int(args[pos])
        if value is None:
            return None, "ERR ARG"
        coords.append(value)
    if not valid_rect(image, coords[0], coords[1], coords[2], coords[3]):
        return None, "ERR RANGE"
    return (image, coords), None


def cmd_set(store, args):
    target, err = resolve_target(store, args, True)
    if err is not None:
        return [err]
    image, coords = target
    color = parse_hex(args[5])
    if color is None:
        return ["ERR ARG"]
    indices = rect_cells(image, coords[0], coords[1], coords[2], coords[3])
    old_values = []
    for pos in indices:
        old_values.append(image.cells[pos])
        image.cells[pos] = color
    history.record(store, "SET", image.ident, indices, old_values)
    return ["OK SET %s %d" % (image.ident, len(indices))]


def cmd_shade(store, args):
    target, err = resolve_target(store, args, False)
    if err is not None:
        return [err]
    image, coords = target
    percent = parse_scalar(args[5], 0, 200)
    if percent is None:
        return ["ERR ARG"]
    indices = rect_cells(image, coords[0], coords[1], coords[2], coords[3])
    touched = 0
    old_values = []
    for pos in indices:
        value = image.cells[pos]
        old_values.append(value)
        if value == UNSET:
            continue
        red = channel(value, 16) * percent // 100
        green = channel(value, 8) * percent // 100
        blue = channel(value, 0) * percent // 100
        if red > 255:
            red = 255
        if green > 255:
            green = 255
        if blue > 255:
            blue = 255
        image.cells[pos] = pack_color(red, green, blue)
        touched += 1
    if touched > 0:
        history.record(store, "SHADE", image.ident, indices, old_values)
    return ["OK SHADE %s %d" % (image.ident, touched)]


def cmd_undo(store, args):
    if len(args) != 0:
        return ["ERR SYNTAX"]
    result = history.apply_undo(store)
    if result is None:
        return ["ERR EMPTY"]
    kind, ident, restored = result
    if kind == "IMG":
        return ["OK UNDO IMG %s" % ident]
    return ["OK UNDO %s %d" % (kind, restored)]
