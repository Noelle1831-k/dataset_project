"""Pattern transform sampling and single pixel inspection queries."""

from parser import valid_color


def scaled_size(pattern, scale):
    return (pattern.width * scale, pattern.height * scale)


def rotated_size(pattern, scale, rot):
    sw = pattern.width * scale
    sh = pattern.height * scale
    if rot == 90 or rot == 270:
        return (sh, sw)
    return (sw, sh)


def source_point(tx, ty, sw, sh, rot):
    if rot == 0:
        return (tx, ty)
    if rot == 90:
        return (ty, sh - 1 - tx)
    if rot == 180:
        return (sw - 1 - tx, sh - 1 - ty)
    return (sw - 1 - ty, tx)


def sample_transformed(pattern, tx, ty, scale, rot):
    sw = pattern.width * scale
    sh = pattern.height * scale
    sx, sy = source_point(tx, ty, sw, sh, rot)
    if sx < 0 or sy < 0 or sx >= sw or sy >= sh:
        return 0
    px = sx // scale
    py = sy // scale
    return pattern.cell(px, py)


def pattern_extent(pattern, scale, rot):
    return rotated_size(pattern, scale, rot)


def pixel_value(canvas, x, y):
    if canvas is None:
        return (False, 0)
    if not canvas.inside(x, y):
        return (False, 0)
    return (True, canvas.get(x, y))
