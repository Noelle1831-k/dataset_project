"""Predicate filtering, magnitude scans and rectangular sky zoom."""

def brightest_first(rows):
    """Sort by brightness descending, breaking ties by ascending id."""
    ordered = list(rows)
    ordered.sort(key=lambda star: (-star.mag, star.sid))
    return ordered

def list_range(store, cons, low, high):
    """Inclusive magnitude window over a constellation (or '*' for all)."""
    rows = []
    for sid in store.ids_for(cons):
        star = store.get(sid)
        if star is None:
            continue
        if star.mag < low or star.mag > high:
            continue
        rows.append(star)
    return brightest_first(rows)

def zoom_box(store, ra0, ra1, dec0, dec1):
    """Collect stars inside an inclusive box and pick the brightest one."""
    hits = []
    for star in store.stars.values():
        if star.ra < ra0 or star.ra > ra1:
            continue
        if star.dec < dec0 or star.dec > dec1:
            continue
        hits.append(star)
    best = None
    for star in hits:
        if best is None:
            best = star
            continue
        if star.mag > best.mag:
            best = star
        elif star.mag == best.mag and star.sid < best.sid:
            best = star
    return len(hits), best

def constellation_total(store, cons):
    """Count records without materialising the filtered row list."""
    if cons == "*":
        return store.size()
    table = store.constellation_map()
    return len(table.get(cons, []))
