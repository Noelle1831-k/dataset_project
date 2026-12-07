"""Predicate filtering, deterministic sorting, and capped result scans."""


def sort_value(track, mode):
    """Return a total-order tuple for the requested sort mode."""
    if mode == "score":
        return (-track.score, track.track_id)
    if mode == "level":
        return (-track.level, track.track_id)
    if mode == "key":
        return (track.key, track.track_id)
    return (track.track_id,)


def filter_tracks(registry, filters, sort_mode, top):
    """Apply inclusive metadata predicates and a deterministic top-K cap."""
    low = filters.get("level_min", 0)
    high = filters.get("level_max", 100)
    if low > high:
        return None, "RANGE"
    selected = []
    for track in registry.all_tracks():
        if filters.get("key") is not None and track.key != filters["key"]:
            continue
        if filters.get("style") is not None and track.style != filters["style"]:
            continue
        if track.level < low or track.level > high:
            continue
        selected.append(track)
    selected.sort(key=lambda item: sort_value(item, sort_mode))
    if top is not None:
        selected = selected[:top]
    return selected, None
