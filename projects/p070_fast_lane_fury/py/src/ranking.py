"""Deterministic multi-key ranking (fastest first, then id, then sequence)."""

MAX_LIMIT = 100
DEFAULT_LIMIT = 10


def sort_rows(rows):
    rows.sort(key=lambda item: (item["ms"], item["car"], item["seq"]))
    return rows


def rank_track(state, track, limit):
    rows = []
    for res in state["results"]:
        if res["track"] != track:
            continue
        rows.append(res)
    ordered = sort_rows(rows)
    if limit >= len(ordered):
        return ordered
    return ordered[:limit]


def clamp_limit(value):
    if value < 1:
        return 1
    if value > MAX_LIMIT:
        return MAX_LIMIT
    return value


def leader(state, track):
    rows = rank_track(state, track, 1)
    if not rows:
        return None
    return rows[0]
