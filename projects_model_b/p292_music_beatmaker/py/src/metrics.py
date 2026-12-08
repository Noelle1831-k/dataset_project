"""Integer statistical rollups and canonical report formatters."""


def median(values):
    """Return the lower-middle integer median of a sorted value list."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile_nearest(values, percent):
    """Nearest-rank percentile using integer ceiling division."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (percent * len(ordered) + 99) // 100 - 1
    index = max(0, min(index, len(ordered) - 1))
    return ordered[index]


def build_summary(repo, config):
    """Compute deterministic repository-wide descriptive statistics."""
    patterns = repo.all()
    aggregate = repo.aggregate()
    densities = [item.density() for item in patterns]
    hit_counts = [item.hits() for item in patterns]
    mean_density = sum(densities) // len(densities) if densities else 0
    return (
        "SUMMARY patterns={} hits={} mean_density={} median_hits={} p90_hits={} "
        "mutations={} placements={} bpm={} swing={} quantize={}"
    ).format(
        aggregate["patterns"], aggregate["hits"], mean_density,
        median(hit_counts), percentile_nearest(hit_counts, 90),
        aggregate["mutations"], aggregate["placements"],
        config.bpm, config.swing, config.quantize,
    )


def render_leaderboard(patterns, metric, config):
    """Render ranked lines, or NONE when the ranking is empty."""
    rows = []
    for position, pattern in enumerate(patterns, 1):
        if metric == "hits":
            score = pattern.hits()
        elif metric == "density":
            score = pattern.density()
        elif metric == "velocity":
            score = pattern.avg_velocity()
        else:
            score = pattern.energy(config)
        rows.append("RANK {} id={} metric={} score={}".format(
            position, pattern.ident, metric, score,
        ))
    return rows or ["NONE"]


def render_inspection(pattern):
    """Render a single pattern's detailed metrics."""
    return pattern.inspect()
