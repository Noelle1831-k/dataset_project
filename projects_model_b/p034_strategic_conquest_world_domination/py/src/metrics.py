"""Statistical rollups and canonical output formatters."""


def mean_of(values):
    """Non-negative integer floor mean."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_of(values):
    """Lower-median for even counts, single middle for odd counts."""
    if not values:
        return 0
    ordered = sorted(values)
    mid = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def dominance_bp(owned, total):
    """Ownership share in basis points, integer floor."""
    if total <= 0:
        return 0
    return owned * 10000 // total


def render_territory(territory):
    return (f"OK INSPECT id={territory.tid} name={territory.name} "
            f"terrain={territory.terrain} owner={territory.owner} "
            f"troops={territory.troops} fort={territory.fort} "
            f"resource={territory.resource} power={territory.power()}")


def render_report(registry, gold, turn, faction):
    owned = registry.owned()
    troops = [t.troops for t in owned]
    total = len(registry.order)
    ordered = sorted(owned, key=lambda t: (-t.power(), t.tid))
    top = f"{ordered[0].tid}:{ordered[0].power()}" if ordered else "-"
    return (f"OK REPORT faction={faction} owned={len(owned)} total={total} "
            f"dominance_bp={dominance_bp(len(owned), total)} gold={gold} "
            f"turn={turn} troops={sum(troops)} income={registry.income()} "
            f"mean_troops={mean_of(troops)} median_troops={median_of(troops)} "
            f"top={top}")


def render_filter(items):
    if not items:
        return "OK FILTER count=0 ids=-"
    return f"OK FILTER count={len(items)} ids=" + ",".join(t.tid for t in items)


def render_board(k, items):
    if not items:
        return f"OK LEADERBOARD k={k} entries=-"
    return f"OK LEADERBOARD k={k} entries=" + ",".join(
        f"{t.tid}:{t.power()}" for t in items)
