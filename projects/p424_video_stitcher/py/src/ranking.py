"""Deterministic multi-key ranking with lexicographic id tie-breaking."""

from parser import parse_uint, err
from store import cost_at

KEYS = ("dur", "tier", "trans", "cost")


def rank_value(clip, key, cost):
    if key == "dur":
        return clip["dur"]
    if key == "tier":
        return clip["tier"]
    if key == "trans":
        return clip["trans"]
    if key == "cost":
        return cost
    return 0


def is_ascending(key):
    return key == "trans"


def ordered_candidates(store, key):
    clips = store.ordered()
    rows = []
    for pos in range(len(clips)):
        clip = clips[pos]
        rows.append((clip["id"], rank_value(clip, key, cost_at(store, pos))))
    return rows


def sort_rows(rows, key):
    if is_ascending(key):
        return sorted(rows, key=lambda pair: (pair[1], pair[0]))
    return sorted(rows, key=lambda pair: (-pair[1], pair[0]))


def top_k(store, k, key):
    rows = ordered_candidates(store, key)
    rows = sort_rows(rows, key)
    limit = k
    if limit > len(rows):
        limit = len(rows)
    return rows[:limit]


def cmd_rank(store, args):
    if len(args) != 2:
        return err("ARGS")
    k = parse_uint(args[0], 0, 1000)
    if k is None:
        return err("NUM")
    key = args[1]
    if key not in KEYS:
        return err("DOMAIN")
    picked = top_k(store, k, key)
    parts = []
    for cid, value in picked:
        parts.append("%s:%d" % (cid, value))
    head = "OK %d" % len(picked)
    if not parts:
        return head
    return head + " " + " ".join(parts)


def best_cost_id(store):
    clips = store.ordered()
    if not clips:
        return "-"
    best_id = None
    best_val = -1
    for pos in range(len(clips)):
        cid = clips[pos]["id"]
        val = cost_at(store, pos)
        if val > best_val:
            best_val = val
            best_id = cid
        elif val == best_val and best_id is not None and cid < best_id:
            best_id = cid
    return best_id
