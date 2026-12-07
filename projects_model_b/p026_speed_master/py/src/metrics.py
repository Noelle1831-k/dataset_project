"""Statistical rollups and canonical output formatters."""


def percentile_index(size, percentage):
    """Locate a percentile slot using integer floor arithmetic."""
    index = (size * percentage) // 100
    if index > size - 1:
        return size - 1
    return index


def summarise(times):
    """Compute avg, lower median, p90 and best from non-negative integers."""
    if not times:
        return None
    ordered = sorted(times)
    size = len(ordered)
    total = 0
    for value in ordered:
        total += value
    stats = {
        "n": size,
        "avg": total // size,
        "median": ordered[(size - 1) // 2],
        "p90": ordered[percentile_index(size, 90)],
        "best": ordered[0],
    }
    return stats


def format_report(registry):
    """Render the aggregate REPORT line for the current garage."""
    stats = summarise([lap.time for lap in registry.laps])
    if stats is None:
        return []
    cars, tracks, laps, clean = registry.counts()
    return [
        "REPORT cars=%d tracks=%d laps=%d clean=%d avg=%d median=%d p90=%d best=%d"
        % (
            cars,
            tracks,
            laps,
            clean,
            stats["avg"],
            stats["median"],
            stats["p90"],
            stats["best"],
        )
    ]


def format_form(car_id, score, tier, laps):
    """Render the canonical FORM line."""
    return "FORM car=%s score=%d tier=%s laps=%d" % (car_id, score, tier, laps)
