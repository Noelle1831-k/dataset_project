"""Integer-only statistical rollups and canonical output formatters."""


def floor_mean(values):
    """Return a non-negative floor mean, or zero for an empty sample."""
    if not values:
        return 0
    return sum(values) // len(values)


def median(values):
    """Return the lower-middle median for an even-sized sample."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def format_asset(asset):
    """Render one asset in the canonical inspect/filter record shape."""
    return (
        f"ASSET id={asset.id} kind={asset.kind} palette={asset.palette} "
        f"complexity={asset.complexity} score={asset.score} status={asset.status} rev={asset.rev}"
    )


def format_rank(rank, asset):
    """Render one leaderboard row with deterministic tie-visible fields."""
    return f"RANK rank={rank} id={asset.id} score={asset.score} complexity={asset.complexity}"


def report(registry):
    """Build the aggregate report from live assets and alert counters."""
    counts = registry.status_counts()
    assets = registry.all_assets()
    scores = [asset.score for asset in assets]
    avg_score = floor_mean(scores)
    med_score = median(scores)
    max_score = max(scores) if scores else 0
    return (
        f"REPORT total={len(assets)} draft={counts['DRAFT']} review={counts['REVIEW']} "
        f"approved={counts['APPROVED']} archived={counts['ARCHIVED']} "
        f"avg_score={avg_score} median_score={med_score} max_score={max_score} alerts={registry.alerts}"
    )
