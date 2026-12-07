"""Deterministic multi-key ranking and greedy capacity packing."""

from parser import parse_uint, valid_id


def score_order(cases):
    """Score DESC, duration ASC, id ASC — the tie breakers are total."""
    return sorted(cases, key=lambda holder: (-holder.score(), holder.duration, holder.cid))


def priority_order(cases):
    return sorted(cases, key=lambda holder: (-holder.priority, holder.duration, holder.cid))


def cmd_rank(st, hist, toks):
    if len(toks) != 2:
        return ["ERR ARG"]
    k = parse_uint(toks[1])
    if k is None:
        return ["ERR ARG"]
    if k < 1 or k > 50:
        return ["ERR RANGE"]
    rows = score_order(list(st.cases.values()))
    picked = rows[:k]
    out = ["RANK %d" % len(picked)]
    position = 1
    for holder in picked:
        out.append("R %d %s %d %s" % (position, holder.cid, holder.score(), holder.suite))
        position += 1
    return out


def cmd_schedule(st, hist, toks):
    if len(toks) != 3:
        return ["ERR ARG"]
    sid = toks[1]
    if not valid_id(sid):
        return ["ERR ARG"]
    capacity = parse_uint(toks[2])
    if capacity is None:
        return ["ERR ARG"]
    if capacity > 1000000:
        return ["ERR RANGE"]
    if not st.has_suite(sid):
        return ["ERR NO_SUITE"]
    candidates = priority_order(st.cases_for(sid))
    used = 0
    skipped = 0
    picked = []
    for holder in candidates:
        if used + holder.duration <= capacity:
            used += holder.duration
            picked.append(holder)
        else:
            skipped += 1
    out = ["SCHED %s %d %d %d" % (sid, len(picked), used, skipped)]
    for holder in picked:
        out.append("PICK %s %d %d" % (holder.cid, holder.priority, holder.duration))
    return out
