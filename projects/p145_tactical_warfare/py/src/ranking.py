"""Deterministic multi-key ranking with explicit tie-breaking."""

from parser import parse_uint


def score_of(unit):
    base = unit.hp * 10 + unit.atk * 3 + unit.mov * 2
    if unit.active:
        base += 5
    return base


def compare(a, b):
    """Return True when a should precede b: score desc, then uid asc."""
    sa = score_of(a)
    sb = score_of(b)
    if sa > sb:
        return True
    if sa < sb:
        return False
    if a.uid < b.uid:
        return True
    if a.uid > b.uid:
        return False
    return False


def sort_units(units):
    arr = list(units)
    n = len(arr)
    for i in range(1, n):
        key = arr[i]
        j = i - 1
        while j >= 0 and compare(key, arr[j]):
            arr[j + 1] = arr[j]
            j -= 1
        arr[j + 1] = key
    return arr


def rank(bf, args):
    if len(args) != 1:
        return ["ERR ARGS"]
    n = parse_uint(args[0])
    if n is None:
        return ["ERR ARGS"]
    if n > 1000:
        return ["ERR RANGE"]
    ranked = sort_units(bf.live())
    limit = n
    if limit > len(ranked):
        limit = len(ranked)
    lines = []
    i = 0
    while i < limit:
        unit = ranked[i]
        lines.append("R %d %s %d" % (i + 1, unit.uid, score_of(unit)))
        i += 1
    lines.append("END %d" % limit)
    return lines


def best(bf):
    ranked = sort_units(bf.live())
    if not ranked:
        return None
    return ranked[0]
