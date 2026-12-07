"""Filtering, range scans and per-target inspection."""

from parser import parse_int, in_range


def target_line(target):
    return "%d %s %d %d %d %d" % (
        target["id"],
        target["name"],
        target["dist"],
        target["priority"],
        target["hp"],
        target["score"],
    )


def select_range(targets, lo, hi):
    rows = []
    for target in targets:
        if lo <= target["dist"] <= hi:
            rows.append(target)
    return rows


def order_by_distance(rows):
    ordered = sorted(rows, key=lambda row: (row["dist"], row["id"]))
    return ordered


def cmd_query(game, toks):
    if not game.ready:
        return ["ERR NO_INIT"]
    if len(toks) != 3:
        return ["ERR BAD_ARGS"]
    lo = parse_int(toks[1])
    hi = parse_int(toks[2])
    if lo is None or hi is None:
        return ["ERR BAD_ARGS"]
    if not in_range(lo, 0, 10000) or not in_range(hi, 0, 10000):
        return ["ERR RANGE"]
    if lo > hi:
        return ["ERR RANGE"]
    rows = order_by_distance(select_range(game.targets, lo, hi))
    out = ["COUNT %d" % len(rows)]
    for row in rows:
        out.append(target_line(row))
    return out


def cmd_status(game, toks):
    if not game.ready:
        return ["ERR NO_INIT"]
    if len(toks) != 2:
        return ["ERR BAD_ARGS"]
    tid = parse_int(toks[1])
    if not in_range(tid, 1, 1000000):
        return ["ERR BAD_ID"]
    target = game.find(tid)
    if target is None:
        return ["ERR NO_TARGET"]
    state = "ACTIVE"
    if target["hp"] <= 0:
        state = "KILLED"
    return [
        "%d %s %d %d %d %d %d %d %s"
        % (
            target["id"],
            target["name"],
            target["dist"],
            target["priority"],
            target["hp"],
            target["shots"],
            target["hits"],
            target["score"],
            state,
        )
    ]
