"""Deterministic ranking: score descending, identifier ascending."""

from parser import parse_int, in_range

MAX_RANK = 200


def order_by_score(targets):
    return sorted(targets, key=lambda row: (-row["score"], row["id"]))


def top_k(targets, k):
    ordered = order_by_score(targets)
    limited = []
    idx = 0
    while idx < len(ordered) and idx < k:
        limited.append(ordered[idx])
        idx += 1
    return limited


def cmd_rank(game, toks):
    if not game.ready:
        return ["ERR NO_INIT"]
    if len(toks) != 2:
        return ["ERR BAD_ARGS"]
    k = parse_int(toks[1])
    if not in_range(k, 1, MAX_RANK):
        return ["ERR RANGE"]
    rows = top_k(game.targets, k)
    out = ["RANK %d" % len(rows)]
    pos = 1
    for row in rows:
        out.append("%d %d %s %d" % (pos, row["id"], row["name"], row["score"]))
        pos += 1
    return out
