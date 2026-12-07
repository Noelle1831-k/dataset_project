"""Filtering, range scans and ordered listing of stored test cases."""

from parser import valid_id


def matches(holder, sid, min_priority):
    """Predicate used by suite scans: same suite and high enough priority."""
    if holder.suite != sid:
        return False
    if holder.priority < min_priority:
        return False
    return True


def priority_order(cases):
    """Deterministic ordering: priority DESC, duration ASC, id ASC."""
    return sorted(cases, key=lambda holder: (-holder.priority, holder.duration, holder.cid))


def scan_suite(st, sid, min_priority):
    found = []
    for cid in sorted(st.cases):
        holder = st.cases[cid]
        if not matches(holder, sid, min_priority):
            continue
        if holder.duration <= 0:
            continue
        found.append(holder)
    return priority_order(found)


def cmd_query(st, hist, toks):
    if len(toks) != 2:
        return ["ERR ARG"]
    sid = toks[1]
    if not valid_id(sid):
        return ["ERR ARG"]
    if not st.has_suite(sid):
        return ["ERR NO_SUITE"]
    rows = scan_suite(st, sid, 1)
    out = ["QUERY %s %d" % (sid, len(rows))]
    for holder in rows:
        out.append("C %s %d %d %d" % (holder.cid, holder.priority, holder.duration, holder.score()))
    return out
