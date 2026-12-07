"""Predicate filtering, multi-key sorting and top-K leaderboard scanning."""

from domain import dir_index, dir_name, manhattan
from lexer import decode_int, lookup, reject_unknown


SORT_KEYS = ("id", "x", "y", "dir")


def sort_key(mode):
    """Return the deterministic tie-broken sort key for a listing mode."""
    if mode == "x":
        return lambda a: (a.x, a.ident)
    if mode == "y":
        return lambda a: (a.y, a.ident)
    if mode == "dir":
        return lambda a: (a.dir, a.ident)
    return lambda a: (a.ident,)


def apply_sort(arrows, mode):
    """Stable multi-key sort over a filtered arrow slice."""
    return sorted(arrows, key=sort_key(mode))


def filter_arrows(reg, dir_token, x, y):
    """Predicate scan: keep arrows matching every supplied constraint."""
    picked = []
    wanted = dir_index(dir_token) if dir_token not in (None, "ALL") else None
    for arrow in reg.sorted_arrows():
        if wanted is not None and arrow.dir != wanted:
            continue
        if x is not None and arrow.x != x:
            continue
        if y is not None and arrow.y != y:
            continue
        picked.append(arrow)
    return picked


def op_query(reg, pairs):
    """QUERY reader: filter, sort, limit and render arrow rows."""
    if not reg.active:
        return ("NO_LEVEL", [])
    if reject_unknown(pairs, ("dir", "x", "y", "sort", "limit")):
        return ("BAD_ARG", [])
    raw_dir = lookup(pairs, "dir")
    if raw_dir is not None and raw_dir != "ALL" and dir_index(raw_dir) is None:
        return ("BAD_ARG", [])
    mode = lookup(pairs, "sort") or "id"
    if mode not in SORT_KEYS:
        return ("BAD_ARG", [])
    x = None
    y = None
    limit = 64
    for key in ("x", "y"):
        raw = lookup(pairs, key)
        if raw is None:
            continue
        value = decode_int(raw)
        if value is None:
            return ("BAD_TYPE", [])
        if not reg.in_bounds(value, 0):
            return ("RANGE", [])
        if key == "x":
            x = value
        else:
            y = value
    raw_limit = lookup(pairs, "limit")
    if raw_limit is not None:
        limit = decode_int(raw_limit)
        if limit is None:
            return ("BAD_TYPE", [])
        if limit < 0 or limit > 64:
            return ("RANGE", [])
    rows = apply_sort(filter_arrows(reg, raw_dir, x, y), mode)
    lines = []
    for arrow in rows[:limit]:
        lines.append("ARROW id=%s x=%d y=%d dir=%s" % (arrow.ident, arrow.x, arrow.y, dir_name(arrow.dir)))
    lines.append("QUERY count=%d shown=%d" % (len(rows), len(rows[:limit])))
    return (None, lines)


def op_rank(reg, pairs):
    """RANK reader: nearest arrows to the goal, id breaking distance ties."""
    if not reg.active:
        return ("NO_LEVEL", [])
    if reject_unknown(pairs, ("k",)):
        return ("BAD_ARG", [])
    k = 5
    raw_k = lookup(pairs, "k")
    if raw_k is not None:
        k = decode_int(raw_k)
        if k is None:
            return ("BAD_TYPE", [])
        if k < 1 or k > 64:
            return ("RANGE", [])
    ranked = []
    for arrow in reg.arrows.values():
        dist = manhattan(arrow.x, arrow.y, reg.goal[0], reg.goal[1])
        ranked.append((dist, arrow.ident, arrow))
    ranked.sort(key=lambda row: (row[0], row[1]))
    lines = []
    for pos, row in enumerate(ranked[:k], start=1):
        lines.append("RANK i=%d id=%s dist=%d" % (pos, row[1], row[0]))
    lines.append("RANK_TOTAL shown=%d total=%d" % (len(ranked[:k]), len(ranked)))
    return (None, lines)
