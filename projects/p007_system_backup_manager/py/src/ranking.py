"""Deterministic ordering and best-volume ranking."""
from parser import numeric_id, MAX_LIMIT, MIN_LIMIT


def volume_sort_key(vol):
    """Ascending numeric id: V2 before V10."""
    return numeric_id(vol.vid, "V")


def sorted_volumes(vault):
    vols = sorted(vault.volumes.values(), key=volume_sort_key)
    return vols


def rank_best(vols):
    """Largest total savings; equal savings go to the smallest numeric id."""
    best = None
    best_value = None
    for vol in vols:
        value = vol.savings()
        if best is None:
            best = vol
            best_value = value
            continue
        if value > best_value:
            best = vol
            best_value = value
        elif value == best_value and volume_sort_key(vol) < volume_sort_key(best):
            best = vol
    return best


def select_recent(vol, limit):
    """Newest-first snapshot window bounded by the clamped limit."""
    chosen = []
    cap = limit
    if cap > MAX_LIMIT:
        cap = MAX_LIMIT
    if cap < MIN_LIMIT:
        return chosen
    index = len(vol.snaps) - 1
    while index >= 0 and len(chosen) < cap:
        chosen.append(vol.snaps[index])
        index -= 1
    return chosen
