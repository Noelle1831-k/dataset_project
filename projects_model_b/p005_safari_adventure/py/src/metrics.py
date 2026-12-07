"""Statistical rollups and canonical line formatters."""


def calculate_metrics(items):
    """Compute exact integer mean, median, totals, and activity counts."""
    values = sorted(item.value for item in items)
    total = 0
    for value in values:
        total += value
    count = len(values)
    if count == 0:
        mean = 0
        median = 0
        top = 0
    else:
        mean = total // count
        middle = count // 2
        if count % 2:
            median = values[middle]
        else:
            median = (values[middle - 1] + values[middle]) // 2
        top = values[-1]
    conserved = sum(1 for item in items if item.conservation > 0)
    photographed = sum(1 for item in items if item.photos > 0)
    return {
        "count": count,
        "total_value": total,
        "mean_value": mean,
        "median_value": median,
        "top_value": top,
        "conserved": conserved,
        "photographed": photographed,
    }


def format_sighting(item):
    """Render one canonical sighting record."""
    return (
        "SIGHTING id=%d species=%s zone=%s count=%d distance=%d value=%d photos=%d conservation=%d"
        % (
            item.ident,
            item.species,
            item.zone,
            item.count,
            item.distance,
            item.value,
            item.photos,
            item.conservation,
        )
    )


def format_query(items):
    """Render the COUNT header followed by ranked records."""
    lines = ["COUNT %d" % len(items)]
    for item in items:
        lines.append(format_sighting(item))
    return lines


def render_report(engine):
    """Render state plus aggregate statistics for a live expedition."""
    items = engine.registry.all()
    stats = calculate_metrics(items)
    state = (
        "STATE turn=%d energy=%d supplies=%d days=%d credits=%d conservation=%d sightings=%d photos=%d"
        % (
            engine.turn,
            engine.energy,
            engine.supplies,
            engine.days,
            engine.credits,
            engine.conservation,
            engine.registry.count(),
            engine.photos_total,
        )
    )
    summary = (
        "STATS count=%d total_value=%d mean_value=%d median_value=%d top_value=%d "
        "conserved=%d photographed=%d"
        % (
            stats["count"],
            stats["total_value"],
            stats["mean_value"],
            stats["median_value"],
            stats["top_value"],
            stats["conserved"],
            stats["photographed"],
        )
    )
    return [state, summary]
