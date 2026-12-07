"""Deterministic multi-key ranking with explicit score/position/id tie-breaks."""

from parser import arity_ok, parse_int
from store import vehicle_score

RANK_LIMIT = 1000


def ordered(state):
    items = []
    for vid in state.ids():
        veh = state.find(vid)
        score = vehicle_score(veh, state.track_len)
        items.append((score, veh.pos, vid, veh))
    items.sort(key=lambda row: (-row[0], -row[1], row[2]))
    return items


def leader_id(state):
    if not state.vehicles:
        return "-"
    rows = ordered(state)
    return rows[0][2]


def apply_rank(state, args):
    if len(args) > 1:
        return "ERR ARGS"
    limit = RANK_LIMIT
    if args:
        val = parse_int(args[0])
        if val is None:
            return "ERR ARGS"
        if val < 1 or val > RANK_LIMIT:
            return "ERR RANGE"
        limit = val
    if not state.vehicles:
        return "ERR EMPTY"
    rows = ordered(state)
    out = ["RANK %d" % min(limit, len(rows))]
    index = 0
    for row in rows:
        if index >= limit:
            break
        index += 1
        out.append("%d %s %d %d %d" % (index, row[2], row[0], row[1], row[3].speed))
    return out
