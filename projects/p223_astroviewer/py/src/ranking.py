"""Deterministic multi-key ranking by brightness then identifier."""

from store import idiv


def rec_sort_key(obj):
    """Primary key is magnitude, secondary key is the id."""
    return (obj["mag"], obj["id"])


def rank(catalog, k):
    """Brightest k objects, mag ascending then id ascending."""
    if k <= 0:
        return []
    rows = []
    for oid in catalog.ids():
        obj = catalog.find(oid)
        if obj is not None:
            rows.append(obj)
    rows.sort(key=rec_sort_key)
    if k < len(rows):
        rows = rows[:k]
    return [row["id"] for row in rows]


def top_by(catalog, key_name, limit):
    """Generic ascending secondary ranking used for altitude listings."""
    rows = []
    for oid in catalog.ids():
        obj = catalog.find(oid)
        if obj is not None:
            rows.append((obj[key_name], obj["id"]))
    rows.sort(key=lambda pair: (pair[0], pair[1]))
    if limit >= 0 and limit < len(rows):
        rows = rows[:limit]
    return [pair[1] for pair in rows]


def brightness_band(rows, lo_mag, hi_mag):
    """Filter (id, mag) pairs into an inclusive magnitude band."""
    out = []
    for pair in rows:
        mag = pair[1]
        if mag < lo_mag:
            continue
        if mag > hi_mag:
            continue
        out.append(pair[0])
    return out


def spread(catalog):
    """Difference between faintest and brightest magnitude."""
    ids = catalog.ids()
    if not ids:
        return 0
    lo = None
    hi = None
    for oid in ids:
        obj = catalog.find(oid)
        if obj is None:
            continue
        if lo is None or obj["mag"] < lo:
            lo = obj["mag"]
        if hi is None or obj["mag"] > hi:
            hi = obj["mag"]
    if lo is None:
        return 0
    return idiv(hi - lo, 1)
