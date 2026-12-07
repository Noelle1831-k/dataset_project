"""Deterministic multi-key ranking of palettes by integer quality score."""

from analytics import palette_stats, score_of
from parser import arity, parse_uint


def ranked_rows(store, limit):
    entries = []
    for pid in store.ids():
        pal = store.palettes[pid]
        stats = palette_stats(pal["colors"])
        score = score_of(stats)
        entries.append((-score, -stats["n"], pid, score, stats["n"]))
    entries.sort()
    lines = []
    pos = 1
    for row in entries:
        if pos > limit:
            break
        lines.append("R %d %d %d %d" % (pos, row[2], row[3], row[4]))
        pos += 1
    return lines


def handle(store, toks):
    if not arity(toks, 1, 1):
        return ["ERR ARGS"]
    limit = parse_uint(toks[1], 1, 999999)
    if limit is None:
        return ["ERR ARGS"]
    if store.count() == 0:
        return ["NONE"]
    return ranked_rows(store, limit)
