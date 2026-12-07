"""Integer statistical rollups and report rendering."""


def _percentile(sorted_scores, numerator, denominator):
    """Nearest-rank percentile using integer ceiling arithmetic."""
    size = len(sorted_scores)
    rank = (numerator * size + denominator - 1) // denominator
    return sorted_scores[rank - 1]


def summarize(items):
    """Compute count, floor mean, median, P90, outlier count and top id."""
    if not items:
        return {"count": 0, "mean": 0, "median": 0, "p90": 0, "outliers": 0, "top": "-"}
    scores = sorted(entity.score() for entity in items)
    size = len(scores)
    total = 0
    for value in scores:
        total += value
    mean = total // size
    if size % 2 == 1:
        median = scores[size // 2]
    else:
        median = (scores[size // 2 - 1] + scores[size // 2]) // 2
    p90 = _percentile(scores, 9, 10)
    outlier_limit = (mean * 3) // 2
    outliers = 0
    for value in scores:
        if value > outlier_limit:
            outliers += 1
    ranked = sorted(items, key=lambda entity: entity.id)
    ranked.sort(key=lambda entity: entity.score(), reverse=True)
    return {"count": size, "mean": mean, "median": median, "p90": p90,
            "outliers": outliers, "top": ranked[0].id}


def run_report(items):
    """Render the single canonical REPORT line."""
    result = summarize(items)
    return ["REPORT count=" + str(result["count"])
            + " mean=" + str(result["mean"])
            + " median=" + str(result["median"])
            + " p90=" + str(result["p90"])
            + " outliers=" + str(result["outliers"])
            + " top=" + result["top"]]
