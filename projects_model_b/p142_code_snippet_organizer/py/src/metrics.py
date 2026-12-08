"""Integer-only statistical rollups and REPORT rendering."""


def mean_of(values):
    """Floored arithmetic mean over a non-empty ascending list."""
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_of(values):
    """Middle value, or the floored mean of the central pair."""
    count = len(values)
    middle = count // 2
    if count % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def p90_of(values):
    """Nearest-rank 90th percentile index, clamped by construction."""
    index = ((9 * len(values) + 9) // 10) - 1
    if index < 0:
        index = 0
    return values[index]


def count_outliers(values, mean):
    """A score below 75% of the mean signals a weak snippet."""
    outliers = 0
    for value in values:
        if value * 4 < mean * 3:
            outliers += 1
    return outliers


def summarize(scores):
    """Bundle every statistic the REPORT line needs."""
    values = sorted(scores)
    stats = {"count": len(values), "mean": 0, "median": 0, "p90": 0, "outliers": 0}
    if not values:
        return stats
    stats["mean"] = mean_of(values)
    stats["median"] = median_of(values)
    stats["p90"] = p90_of(values)
    stats["outliers"] = count_outliers(values, stats["mean"])
    return stats


def render_report(store):
    """Two-line rollup: summary plus per-language distribution."""
    records = store.records()
    stats = summarize([row.score for row in records])
    pairs = store.lang_pairs()
    summary = "REPORT count=%d langs=%d mean=%d median=%d p90=%d outliers=%d" % (
        stats["count"],
        len(pairs),
        stats["mean"],
        stats["median"],
        stats["p90"],
        stats["outliers"],
    )
    if pairs:
        rendered = " ".join("%s=%d" % (lang, hits) for lang, hits in pairs)
        return [summary, "LANGS " + rendered]
    return [summary, "LANGS"]

