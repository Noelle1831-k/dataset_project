"""Deterministic multi-key ranking of lap results (time first, then car id)."""

try:
    from . import parser, query
except ImportError:
    import parser
    import query


TOP_LIMIT = 5


def comes_before(left, right):
    if left[0] != right[0]:
        return left[0] < right[0]
    return left[1] < right[1]


def rank_entries(entries):
    ranked = []
    for entry in entries:
        slot = len(ranked)
        while slot > 0 and comes_before(entry, ranked[slot - 1]):
            slot -= 1
        ranked.insert(slot, entry)
    return ranked


def top_k(ranked, limit):
    picked = []
    for position in range(len(ranked)):
        if position >= limit:
            break
        picked.append((position + 1, ranked[position]))
    return picked


def cmd_best(store, stack, tokens):
    if len(tokens) != 2:
        return ["ERR ARGS"]
    tid, err = parser.parse_id_arg(tokens, 1)
    if err is not None:
        return [err]
    if store.find_track(tid) is None:
        return ["ERR NO_TRACK"]
    entries = query.track_entries(store, tid)
    ranked = rank_entries(entries)
    lines = ["BEST " + tid + " " + str(len(ranked))]
    for place, entry in top_k(ranked, TOP_LIMIT):
        lines.append("R " + str(place) + " " + entry[1] + " " + str(entry[0]))
    return lines
