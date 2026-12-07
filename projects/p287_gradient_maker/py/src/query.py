"""Predicate filtering and positional scanning over sorted stop ramps."""

DARK_LIMIT = 128


def match_filter(g, flt):
    if flt == "all":
        return True
    if flt == "linear":
        return g.gtype == "linear"
    if flt == "radial":
        return g.gtype == "radial"
    if flt == "dark":
        return g.mean_lum() < DARK_LIMIT
    return g.mean_lum() >= DARK_LIMIT


def candidates(store, flt):
    out = []
    ids = store.ids()
    i = 0
    while i < len(ids):
        g = store.get(ids[i])
        if match_filter(g, flt):
            out.append(ids[i])
        i += 1
    return out


def coverage(stops, pos):
    """Index of the final stop whose position is <= pos (stops are sorted)."""
    idx = 0
    for i in range(len(stops)):
        if stops[i][0] <= pos:
            idx = i
        else:
            break
    return idx


def stop_count(store, flt):
    total = 0
    for gid in candidates(store, flt):
        total += store.get(gid).count()
    return total
