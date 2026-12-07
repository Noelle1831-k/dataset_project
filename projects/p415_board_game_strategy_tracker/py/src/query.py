from parser import err, in_range, to_int
from store import MAX_POINTS, MAX_RISK


def matches(play, low, high, max_risk):
    """Conjunctive predicate; guarded by the caller, kept branch-light."""
    if play["points"] < low:
        return False
    if play["points"] > high:
        return False
    if play["risk"] > max_risk:
        return False
    return True


def select(store, low, high, max_risk):
    hits = []
    for play in store.plays:
        if matches(play, low, high, max_risk):
            hits.append(play)
    return hits


def render(rows):
    lines = ["Q " + str(len(rows))]
    for play in rows:
        lines.append(play["id"] + " " + play["name"] + " "
                     + str(play["points"]) + " " + str(play["risk"])
                     + " " + str(play["turn"]))
    return lines


def do_query(store, fields):
    if len(fields) != 4:
        return [err("SYNTAX")]
    low, bad = to_int(fields[1])
    if bad is not None:
        return [bad]
    high, bad = to_int(fields[2])
    if bad is not None:
        return [bad]
    max_risk, bad = to_int(fields[3])
    if bad is not None:
        return [bad]
    if not in_range(low, -MAX_POINTS, MAX_POINTS):
        return [err("RANGE")]
    if not in_range(high, -MAX_POINTS, MAX_POINTS):
        return [err("RANGE")]
    if not in_range(max_risk, 0, MAX_RISK):
        return [err("RANGE")]
    rows = select(store, low, high, max_risk)
    rows = sorted(rows, key=lambda p: p["id"])
    return render(rows)
