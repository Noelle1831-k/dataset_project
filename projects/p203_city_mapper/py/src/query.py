"""Filtering scans, listings and deterministic itinerary search."""


def list_legs(store, mode, limit):
    """Rows for live legs of one mode whose distance fits the limit."""
    rows = []
    for leg in store.ordered():
        if leg.mode != mode:
            continue
        if leg.dist > limit:
            continue
        rows.append(
            "ROW %d %s %s %s %d %d"
            % (leg.leg_id, store.mode_label(leg.mode), leg.src, leg.dst, leg.dist, leg.dur)
        )
    return rows


def pick_best(best, cand):
    if best is None:
        return cand
    if cand[0] != best[0]:
        return cand if cand[0] < best[0] else best
    if len(cand[2]) != len(best[2]):
        return cand if len(cand[2]) < len(best[2]) else best
    for pos in range(len(cand[2])):
        if cand[2][pos] != best[2][pos]:
            return cand if cand[2][pos] < best[2][pos] else best
    if cand[1] != best[1]:
        return cand if cand[1] < best[1] else best
    return best


def best_route(store, src, dst):
    """Cheapest one-leg or two-leg journey as (duration, distance, ids)."""
    best = None
    legs = store.ordered()
    for first in legs:
        if first.src != src or first.dst != dst:
            continue
        best = pick_best(best, (first.dur, first.dist, [first.leg_id]))
    for first in legs:
        if first.src != src:
            continue
        for second in legs:
            if second.leg_id == first.leg_id:
                continue
            if second.src != first.dst or second.dst != dst:
                continue
            cand = (first.dur + second.dur, first.dist + second.dist, [first.leg_id, second.leg_id])
            best = pick_best(best, cand)
    return best
