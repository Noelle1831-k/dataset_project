"""Filtering, range scans and listing queries over the experiment store."""

from parser import valid_field
from store import STATE_NAMES


def do_list_exp(store, parts):
    if len(parts) > 2:
        return ["ERR BAD_ARG"]
    want = None
    if len(parts) == 2:
        if not valid_field(parts[1]):
            return ["ERR BAD_ARG"]
        want = parts[1]
    rows = []
    live = store.live_exps()
    i = 0
    while i < len(live):
        e = live[i]
        if want is None or e.field == want:
            rows.append(e)
        i += 1
    rows.sort(key=lambda x: x.eid)
    out = []
    for e in rows:
        out.append("EXP %d %s %d %d %d %s %d" % (
            e.eid, e.field, e.budget, e.spent, e.difficulty,
            STATE_NAMES[e.state], e.trial_count))
    out.append("END %d" % len(rows))
    return out


def field_of(store, eid):
    e = store.exp_by_id.get(eid)
    if e is None:
        return None
    return e.field


def collect_field_sums(store, scratch):
    """Aggregate yield sums per distinct field into a name->sum map."""
    sums = {}
    live = store.live_exps()
    for e in live:
        prev = sums.get(e.field)
        if prev is None:
            sums[e.field] = e.yield_sum
        else:
            sums[e.field] = prev + e.yield_sum
    return sums
