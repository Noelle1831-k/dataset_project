"""State transitions: blended stamp application and rectangular fills."""

from parser import valid_color, valid_rotation, in_range
from query import pattern_extent, sample_transformed


def blend(old, color, opacity):
    keep = 100 - opacity
    return (old * keep + color * opacity) // 100


def apply_pattern(canvas, library, history, name, x, y, scale, rot, opacity):
    if canvas is None:
        return "NOINIT"
    pattern = library.find(name)
    if pattern is None:
        return "NOPATTERN"
    if not in_range(scale, 1, 4):
        return "VALUE"
    if not valid_rotation(rot):
        return "VALUE"
    if not in_range(opacity, 0, 100):
        return "VALUE"
    if not canvas.inside(x, y):
        return "BOUNDS"
    bw, bh = pattern_extent(pattern, scale, rot)
    history.push(canvas.clone_cells())
    for ty in range(bh):
        for tx in range(bw):
            color = sample_transformed(pattern, tx, ty, scale, rot)
            if color == 0:
                continue
            gx = x + tx
            gy = y + ty
            if not canvas.inside(gx, gy):
                continue
            canvas.put(gx, gy, blend(canvas.get(gx, gy), color, opacity))
    return None


def fill_rect(canvas, history, x0, y0, x1, y1, color):
    if canvas is None:
        return "NOINIT"
    if not valid_color(color):
        return "VALUE"
    if not canvas.inside(x0, y0) or not canvas.inside(x1, y1):
        return "BOUNDS"
    if x0 > x1 or y0 > y1:
        return "BOUNDS"
    history.push(canvas.clone_cells())
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            canvas.put(x, y, color)
    return None
