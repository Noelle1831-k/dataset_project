"""State transitions: canvas creation, painting, sealed noise and blending."""

import parser
import query
from store import Canvas, clamp, mix_hash

BLEND_MODES = ("SET", "ADD", "MUL", "SUB")


def do_new(canvas, args, history):
    width = parser.int_arg(args, 0)
    height = parser.int_arg(args, 1)
    base = parser.int_arg(args, 2)
    if width is None or height is None or base is None:
        return canvas, "ERR ARG"
    if not parser.valid_dim(width) or not parser.valid_dim(height):
        return canvas, "ERR RANGE"
    if not parser.valid_value(base):
        return canvas, "ERR RANGE"
    history.clear()
    fresh = Canvas(width, height, base)
    return fresh, "OK NEW %d %d" % (width, height)


def do_set(canvas, history, args):
    if canvas is None:
        return "ERR NO_CANVAS"
    if len(args) < 3:
        return "ERR ARG"
    x = parser.int_arg(args, 0)
    y = parser.int_arg(args, 1)
    value = parser.int_arg(args, 2)
    if x is None or y is None or value is None:
        return "ERR ARG"
    if not parser.valid_coord(x, canvas.width):
        return "ERR RANGE"
    if not parser.valid_coord(y, canvas.height):
        return "ERR RANGE"
    if not parser.valid_value(value):
        return "ERR RANGE"
    history.push(canvas)
    canvas.put(x, y, value)
    return "OK SET %d %d" % (x, y)


def do_rect(canvas, history, args):
    region, err = query.resolve_region(canvas, args)
    if err is not None:
        return err
    value = parser.int_arg(args, 4)
    if value is None:
        return "ERR ARG"
    if not parser.valid_value(value):
        return "ERR RANGE"
    x0, y0, x1, y1 = region
    history.push(canvas)
    painted = 0
    for y in range(y0, y1 + 1):
        row = y * canvas.width
        for x in range(x0, x1 + 1):
            canvas.grid[row + x] = value
            painted += 1
    return "OK RECT %d" % painted


def do_noise(canvas, history, args):
    if canvas is None:
        return "ERR NO_CANVAS"
    if len(args) < 3:
        return "ERR ARG"
    seed = parser.int_arg(args, 0)
    amplitude = parser.int_arg(args, 1)
    cell = parser.int_arg(args, 2)
    if seed is None or amplitude is None or cell is None:
        return "ERR ARG"
    if not parser.in_range(seed, 0, 1000000000):
        return "ERR RANGE"
    if not parser.valid_value(amplitude):
        return "ERR RANGE"
    if not parser.in_range(cell, 1, 32):
        return "ERR RANGE"
    history.push(canvas)
    span = 2 * amplitude + 1
    painted = 0
    for y in range(canvas.height):
        row = y * canvas.width
        for x in range(canvas.width):
            raw = mix_hash(seed, x, y, cell) % span
            offset = raw - amplitude
            canvas.grid[row + x] = clamp(canvas.grid[row + x] + offset)
            painted += 1
    return "OK NOISE %d" % painted


def blend_target(mode, current, value):
    if mode == "SET":
        return value
    if mode == "ADD":
        return clamp(current + value)
    if mode == "MUL":
        return clamp((current * value) // 255)
    return clamp(current - value)


def do_blend(canvas, history, args):
    if canvas is None:
        return "ERR NO_CANVAS"
    if len(args) < 7:
        return "ERR ARG"
    mode = args[0].upper()
    if mode not in BLEND_MODES:
        return "ERR MODE"
    region, err = query.resolve_region(canvas, args[1:])
    if err is not None:
        return err
    value = parser.int_arg(args, 5)
    alpha = parser.int_arg(args, 6)
    if value is None or alpha is None:
        return "ERR ARG"
    if not parser.valid_value(value):
        return "ERR RANGE"
    if not parser.in_range(alpha, 0, 10000):
        return "ERR RANGE"
    x0, y0, x1, y1 = region
    history.push(canvas)
    painted = 0
    for y in range(y0, y1 + 1):
        row = y * canvas.width
        for x in range(x0, x1 + 1):
            current = canvas.grid[row + x]
            target = blend_target(mode, current, value)
            mixed = (current * (10000 - alpha) + target * alpha) // 10000
            canvas.grid[row + x] = mixed
            painted += 1
    return "OK BLEND %d" % painted
