"""Integer statistical rollups plus canonical line formatters."""


def nearest_rank(sorted_values, pct):
    """Nearest-rank percentile over an ascending list of non-negative ints."""
    size = len(sorted_values)
    if size == 0:
        return 0
    index = (pct * size + 99) // 100 - 1
    if index < 0:
        index = 0
    if index >= size:
        index = size - 1
    return sorted_values[index]


def analyze(items):
    """Roll up count, totals, mean/median/p95 fee, outliers and hot count."""
    size = len(items)
    if size == 0:
        return {"n": 0, "enrolled": 0, "mean_fee": 0, "median_fee": 0,
                "p95_fee": 0, "outliers": 0, "score_total": 0, "hot": 0}
    fees = sorted(item.fee for item in items)
    total_fee = 0
    enrolled = 0
    score_total = 0
    hot = 0
    for item in items:
        total_fee += item.fee
        enrolled += item.enrolled
        score_total += item.score()
        if item.status() == "HOT":
            hot += 1
    mean_fee = total_fee // size
    median_fee = fees[(size - 1) // 2]
    limit = 2 * mean_fee
    outliers = 0
    for value in fees:
        if value > limit:
            outliers += 1
    return {"n": size, "enrolled": enrolled, "mean_fee": mean_fee,
            "median_fee": median_fee, "p95_fee": nearest_rank(fees, 95),
            "outliers": outliers, "score_total": score_total, "hot": hot}


def format_class(item):
    """Render one class as a canonical key=value line."""
    return "CLASS id=%s style=%s level=%d fee=%d enrolled=%d rating=%d score=%d status=%s" % (
        item.cid, item.style, item.level, item.fee,
        item.enrolled, item.rating, item.score(), item.status())


def format_rank(pos, item):
    """Render one leaderboard row."""
    return "RANK pos=%d id=%s score=%d" % (pos, item.cid, item.score())


def format_report(stats):
    """Render the aggregate studio report line."""
    return "OK REPORT n=%d enrolled=%d mean_fee=%d median_fee=%d p95_fee=%d outliers=%d score_total=%d hot=%d" % (
        stats["n"], stats["enrolled"], stats["mean_fee"], stats["median_fee"],
        stats["p95_fee"], stats["outliers"], stats["score_total"], stats["hot"])
