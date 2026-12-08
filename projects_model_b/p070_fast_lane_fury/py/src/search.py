"""Predicate filtering and deterministic multi-key garage ordering."""


def _sort_key(racer, mode: str):
    if mode == "id":
        return (racer.ident,)
    if mode == "best":
        lap = racer.best if racer.best > 0 else 1_000_000_000
        return (lap, racer.ident)
    if mode == "speed":
        return (-racer.speed, racer.ident)
    if mode == "grip":
        return (-racer.grip, racer.ident)
    return (-racer.points, racer.ident)


def apply_filter(racers: list, min_speed: int = 0, car=None, top: int = 0, sort_key: str = "points") -> list:
    """Apply inclusive filters, stable ranking, and optional top-K truncation."""
    selected = []
    for racer in racers:
        if racer.speed < min_speed:
            continue
        if car is not None and racer.car != car:
            continue
        selected.append(racer)
    selected.sort(key=lambda racer: _sort_key(racer, sort_key))
    if top > 0:
        selected = selected[:top]
    return selected


def page_size(racers: list, top: int) -> int:
    """Return the effective page length for formatter counters."""
    return len(racers[:top]) if top > 0 else len(racers)
