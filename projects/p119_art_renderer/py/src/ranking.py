"""Deterministic composite scoring and top-K layer ranking."""

from parser import parse_in_range
from query import ink_bps, scan_layer


def compute_score(layer, metrics):
    mean = metrics["total"] // metrics["count"] if metrics["count"] > 0 else 0
    spread = metrics["high"] - metrics["low"]
    score = mean * 2
    score += ink_bps(metrics) // 50
    score += layer.texture // 20
    score += layer.stroke * 3
    score += spread // 8
    score += layer.edits
    return score


def scored_entries(store):
    entries = []
    for lid in store.layers:
        layer = store.layers[lid]
        metrics = scan_layer(layer)
        entries.append((compute_score(layer, metrics), lid))
    return entries


def rank(store, limit):
    entries = scored_entries(store)
    if not entries:
        return ["RANK_EMPTY"]
    entries.sort(key=lambda item: (-item[0], item[1]))
    lines = []
    position = 1
    for score, lid in entries:
        if position > limit:
            break
        lines.append("RANK %d %s %d" % (position, lid, score))
        position += 1
    return lines


def handle_rank(store, args):
    if len(args) != 1:
        return ["ERR ARGS"]
    code, limit = parse_in_range(args[0], 1, 1000)
    if code is not None:
        return ["ERR " + code]
    return rank(store, limit)
