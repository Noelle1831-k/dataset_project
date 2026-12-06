"""Deterministic multi-key top-K ranking over catalog attributes."""

RANK_KEYS = ("mag", "ra", "dec")

def key_value(star, key):
    if key == "mag":
        return star.mag
    if key == "ra":
        return star.ra
    return star.dec

def sort_by_key(rows, key):
    """Descending value with ascending id as the stable tie breaker."""
    ordered = list(rows)
    ordered.sort(key=lambda star: (-key_value(star, key), star.sid))
    return ordered

def top_k(store, k, key):
    if k < 0:
        return []
    rows = sort_by_key(store.stars.values(), key)
    if k == 0:
        return []
    if k >= len(rows):
        return rows
    return rows[:k]

def key_limit(key):
    """Each rankable attribute reports its own absolute ceiling."""
    if key == "mag":
        return 10000
    if key == "ra":
        return 360000
    return 90000
