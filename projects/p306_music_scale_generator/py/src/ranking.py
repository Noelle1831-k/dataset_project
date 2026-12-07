"""Deterministic density ranking with explicit tie-breaking rules."""

from parser import parse_int, MAX_K, ROOT_MIN, ROOT_MAX
from query import filter_by_root


def scale_score(scale):
    """Integer density: degrees per semitone of span, floored."""
    degrees = len(scale.pattern)
    span = scale.pattern[-1]
    return (degrees * 1000) // (span + 1)


def rank_scales(scales, limit):
    """Order by score desc, then span asc, then identifier asc."""
    rows = []
    for scale in scales:
        score = scale_score(scale)
        rows.append((-score, scale.pattern[-1], scale.scale_id, score))
    rows.sort(key=lambda row: (row[0], row[1], row[2]))
    return rows[:limit]


def cmd_rank(store, tokens):
    if len(tokens) < 2 or len(tokens) > 3:
        return "ERR ARG"
    parsed, limit = parse_int(tokens[1])
    if not parsed:
        return "ERR ARG"
    if limit < 1 or limit > MAX_K:
        return "ERR ARG"
    root = None
    if len(tokens) == 3:
        parsed_root, value = parse_int(tokens[2])
        if not parsed_root:
            return "ERR ARG"
        if value < ROOT_MIN or value > ROOT_MAX:
            return "ERR ARG"
        root = value
    candidates = filter_by_root(store.all_sorted(), root)
    rows = rank_scales(candidates, limit)
    pieces = ["RANK", str(len(rows))]
    for row in rows:
        pieces.append(row[2] + ":" + str(row[3]))
    return " ".join(pieces)
