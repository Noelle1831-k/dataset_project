"""Predicate filtering, range scans, deterministic sorting, and top-K cuts."""


def scan(registry, instrument, tempo_min, tempo_max):
    """Return loops satisfying instrument and inclusive tempo bounds."""
    selected = []
    for loop in registry.all_loops():
        if instrument != "all" and loop.instrument != instrument:
            continue
        if loop.tempo < tempo_min or loop.tempo > tempo_max:
            continue
        selected.append(loop)
    return selected


def key_for(loop, mode):
    """Build a multi-key tuple with an id tie-break for stable ranking."""
    if mode == "tempo":
        return (loop.tempo, loop.id)
    if mode == "density":
        return (-loop.density_bp(), -loop.energy(), loop.id)
    if mode == "energy":
        return (-loop.energy(), -loop.density_bp(), loop.id)
    if mode == "hits":
        return (-loop.hits(), loop.id)
    return (loop.id,)


def select(registry, instrument, tempo_min, tempo_max, sort_mode, top):
    """Scan, rank, and truncate a symbolic collection."""
    matches = scan(registry, instrument, tempo_min, tempo_max)
    matches.sort(key=lambda loop: key_for(loop, sort_mode))
    return matches[:top]
