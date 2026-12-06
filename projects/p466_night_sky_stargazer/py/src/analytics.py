"""Aggregate catalog statistics with integer-only arithmetic."""

def collect(store, cons):
    rows = []
    for sid in store.ids_for(cons):
        star = store.get(sid)
        if star is None:
            continue
        rows.append(star)
    return rows

def mean_of(total, count):
    """Truncating integer division; totals are always non-negative."""
    if count <= 0:
        return 0
    return total // count

def median_of(rows):
    """Lower median of brightness values, 0 for an empty set."""
    if len(rows) == 0:
        return 0
    ordered = sorted(rows, key=lambda star: (star.mag, star.sid))
    index = (len(ordered) - 1) // 2
    return ordered[index].mag

def extreme(rows, want_bright):
    """Return the id of the brightest or faintest star, '-' when empty."""
    if len(rows) == 0:
        return "-"
    best = rows[0]
    for star in rows:
        if want_bright:
            if star.mag > best.mag:
                best = star
            elif star.mag == best.mag and star.sid < best.sid:
                best = star
        else:
            if star.mag < best.mag:
                best = star
            elif star.mag == best.mag and star.sid < best.sid:
                best = star
    return best.sid

def summarize(store, cons):
    rows = collect(store, cons)
    total = 0
    for star in rows:
        total += star.mag
    count = len(rows)
    return (count, total, mean_of(total, count), median_of(rows),
            extreme(rows, True), extreme(rows, False))
