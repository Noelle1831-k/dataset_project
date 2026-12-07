"""State transitions: init, single cell write, rectangle, flood fill, crop."""

from parser import capacity_ok, in_range
from store import Canvas, dims_text, make_canvas

NEIGHBORS = ((1, 0), (-1, 0), (0, 1), (0, -1))


def op_init(engine, args):
    width = args[0]
    height = args[1]
    if not capacity_ok(width, height):
        return (False, "ERR RANGE")
    engine.canvas = make_canvas(width, height, 1)
    return (True, "OK INIT " + dims_text(engine.canvas))


def op_set(engine, args):
    canvas = engine.canvas
    if canvas is None:
        return (False, "ERR NO_CANVAS")
    x = args[0]
    y = args[1]
    value = args[2]
    if not in_range(value, 0, 1):
        return (False, "ERR RANGE")
    if not canvas.inside(x, y):
        return (False, "ERR RANGE")
    canvas.put(x, y, value)
    return (True, "OK SET")


def op_rect(engine, args):
    canvas = engine.canvas
    if canvas is None:
        return (False, "ERR NO_CANVAS")
    x1 = args[0]
    y1 = args[1]
    x2 = args[2]
    y2 = args[3]
    value = args[4]
    if not in_range(value, 0, 1):
        return (False, "ERR RANGE")
    if x1 > x2 or y1 > y2:
        return (False, "ERR RANGE")
    if not canvas.inside(x1, y1) or not canvas.inside(x2, y2):
        return (False, "ERR RANGE")
    changed = 0
    for y in range(y1, y2 + 1):
        for x in range(x1, x2 + 1):
            if canvas.get(x, y) == value:
                continue
            canvas.put(x, y, value)
            changed += 1
    return (True, "OK RECT " + str(changed))


def op_flood(engine, args):
    canvas = engine.canvas
    if canvas is None:
        return (False, "ERR NO_CANVAS")
    x = args[0]
    y = args[1]
    value = args[2]
    if not in_range(value, 0, 1):
        return (False, "ERR RANGE")
    if not canvas.inside(x, y):
        return (False, "ERR RANGE")
    target = canvas.get(x, y)
    if target == value:
        return (True, "OK FLOOD 0")
    stack = [(x, y)]
    canvas.put(x, y, value)
    changed = 1
    while stack:
        cx, cy = stack.pop()
        for dx, dy in NEIGHBORS:
            nx = cx + dx
            ny = cy + dy
            if not canvas.inside(nx, ny):
                continue
            if canvas.get(nx, ny) != target:
                continue
            canvas.put(nx, ny, value)
            changed += 1
            stack.append((nx, ny))
    return (True, "OK FLOOD " + str(changed))


def op_crop(engine, args):
    canvas = engine.canvas
    if canvas is None:
        return (False, "ERR NO_CANVAS")
    x1 = args[0]
    y1 = args[1]
    x2 = args[2]
    y2 = args[3]
    if x1 > x2 or y1 > y2:
        return (False, "ERR RANGE")
    if not canvas.inside(x1, y1) or not canvas.inside(x2, y2):
        return (False, "ERR RANGE")
    width = x2 - x1 + 1
    height = y2 - y1 + 1
    cropped = Canvas(width, height, 0)
    for y in range(height):
        for x in range(width):
            cropped.put(x, y, canvas.get(x1 + x, y1 + y))
    engine.canvas = cropped
    return (True, "OK CROP " + dims_text(cropped))
