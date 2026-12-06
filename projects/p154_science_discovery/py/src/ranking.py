"""Deterministic multi-key ranking and top-K emission."""

from parser import parse_positive


def rank_key(e):
    """Primary yield desc, secondary trials desc, tertiary id asc."""
    return (-e.yield_sum, -e.trial_count, e.eid)


def do_top_exp(store, parts):
    if len(parts) != 2:
        return ["ERR BAD_ARG"]
    k = parse_positive(parts[1])
    if k is None:
        return ["ERR BAD_ARG"]
    eligible = [e for e in store.live_exps() if e.trial_count > 0]
    eligible.sort(key=rank_key)
    limit = k
    if limit > len(eligible):
        limit = len(eligible)
    out = []
    pos = 1
    while pos <= limit:
        e = eligible[pos - 1]
        out.append("RANK %d %d %d %d" % (pos, e.eid, e.yield_sum, e.trial_count))
        pos += 1
    out.append("END %d" % limit)
    return out
