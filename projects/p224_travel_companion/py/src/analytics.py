"""Derived integer metrics and aggregate reporting."""

from parser import MODES


def duration_of(leg):
    return leg["end"] - leg["start"]


def speed_index(leg):
    dur = leg["end"] - leg["start"]
    if dur <= 0:
        return 0
    return (leg["dist"] * 6000) // dur


def value_of(leg):
    return speed_index(leg) + (leg["dist"] * 50) // (leg["cost"] + 1)


def route_line(leg):
    return "ROUTE %s %s %s %d %d %d %d %d %d" % (
        leg["id"], leg["name"], leg["mode"], leg["start"], leg["end"],
        duration_of(leg), leg["dist"], leg["cost"], value_of(leg))


def _lower_median(values):
    ordered = sorted(values)
    if not ordered:
        return 0
    return ordered[(len(ordered) - 1) // 2]


def best_leg(store):
    best = None
    best_value = -1
    for rid in store.sorted_ids():
        leg = store.get(rid)
        cand = value_of(leg)
        if cand > best_value:
            best = leg
            best_value = cand
    return best


def stats(store):
    ids = store.sorted_ids()
    count = len(ids)
    total_dist = 0
    total_dur = 0
    total_cost = 0
    durations = []
    for rid in ids:
        leg = store.get(rid)
        total_dist += leg["dist"]
        total_cost += leg["cost"]
        span = duration_of(leg)
        total_dur += span
        durations.append(span)
    if count == 0:
        return [
            "STATS 0 0 0 0 0 0 0 -",
            "MODES 0 0 0 0 0 0",
        ]
    best = best_leg(store)
    lines = [
        "STATS %d %d %d %d %d %d %d %s" % (
            count, total_dist, total_dur, total_cost,
            total_dur // count, _lower_median(durations),
            total_cost // count, best["id"]),
    ]
    counts = []
    for mode in MODES:
        tally = 0
        for rid in ids:
            if store.get(rid)["mode"] == mode:
                tally += 1
        counts.append(str(tally))
    lines.append("MODES " + " ".join(counts))
    return lines
