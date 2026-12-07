"""Filtering, range scans and deterministic listing of live units."""

from parser import parse_side, parse_kind, parse_uint


def matches(unit, side, kind, box):
    if side >= 0 and unit.side != side:
        return False
    if kind >= 0 and unit.kind != kind:
        return False
    if box is not None:
        x0, y0, x1, y1 = box
        if unit.x < x0 or unit.x > x1:
            return False
        if unit.y < y0 or unit.y > y1:
            return False
    return True


def range_scan(bf, args):
    if len(args) != 6:
        return ["ERR ARGS"]
    side = parse_side(args[0])
    kind = parse_kind(args[1])
    if side is None:
        return ["ERR SIDE"]
    if kind is None:
        return ["ERR KIND"]
    vals = []
    for tok in args[2:]:
        v = parse_uint(tok)
        if v is None:
            return ["ERR ARGS"]
        vals.append(v)
    if vals[0] >= bf.width or vals[2] >= bf.width:
        return ["ERR BOUNDS"]
    if vals[1] >= bf.height or vals[3] >= bf.height:
        return ["ERR BOUNDS"]
    x0, y0, x1, y1 = vals
    if x0 > x1:
        x0, x1 = x1, x0
    if y0 > y1:
        y0, y1 = y1, y0
    box = (x0, y0, x1, y1)
    selected = []
    for unit in bf.live():
        if matches(unit, side, kind, box):
            selected.append(unit)
    selected.sort(key=lambda u: u.uid)
    lines = []
    for unit in selected:
        lines.append("U %s %d %d %d %d %d %d" % (
            unit.uid, unit.side, unit.kind, unit.x, unit.y, unit.hp, unit.atk))
    lines.append("END %d" % len(selected))
    return lines


def find_by_prefix(bf, prefix):
    out = []
    for unit in bf.live():
        if unit.uid.startswith(prefix):
            out.append(unit.uid)
    out.sort()
    return out


def count_side(bf, side):
    total = 0
    for unit in bf.live():
        if unit.side == side:
            total += 1
    return total


def extent(bf):
    if bf.size() == 0:
        return (0, 0, 0, 0)
    minx = bf.width
    miny = bf.height
    maxx = 0
    maxy = 0
    for unit in bf.live():
        if unit.x < minx:
            minx = unit.x
        if unit.y < miny:
            miny = unit.y
        if unit.x > maxx:
            maxx = unit.x
        if unit.y > maxy:
            maxy = unit.y
    return (minx, miny, maxx, maxy)
