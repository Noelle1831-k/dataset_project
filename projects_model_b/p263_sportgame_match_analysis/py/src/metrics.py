"""Statistical rollups, percentile bands and output formatters."""

import domain


def median_of(values):
    """Integer median; even counts average the two middle values."""
    n = len(values)
    if n == 0:
        return 0
    ordered = sorted(values)
    mid = n // 2
    if n % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def p90_of(values):
    """Ninety-percent index with integer ceiling, clamped to the last slot."""
    n = len(values)
    if n == 0:
        return 0
    ordered = sorted(values)
    index = ((n * 90) + 99) // 100 - 1
    if index < 0:
        index = 0
    if index >= n:
        index = n - 1
    return ordered[index]


def summarize(reg):
    """Aggregate counters and distribution statistics over all matches."""
    scores = [domain.performance_score(m) for m in reg.all_matches()
              if domain.is_recorded(m)]
    total = sum(scores)
    mean = total // len(scores) if scores else 0
    outliers = 0
    for score in scores:
        if score > mean and score * 100 >= mean * 175:
            outliers += 1
    return {
        "scores": scores,
        "total": total,
        "mean": mean,
        "median": median_of(scores),
        "p90": p90_of(scores),
        "max": max(scores) if scores else 0,
        "min": min(scores) if scores else 0,
        "outliers": outliers,
    }


def sports_rollup(reg):
    """Per-sport counts and recorded-score means, ordered by sport name."""
    groups = {}
    for match in reg.all_matches():
        bucket = groups.setdefault(match["sport"], {"count": 0, "rec": 0, "total": 0})
        bucket["count"] += 1
        if domain.is_recorded(match):
            bucket["rec"] += 1
            bucket["total"] += domain.performance_score(match)
    lines = []
    for sport in sorted(groups):
        bucket = groups[sport]
        mean = bucket["total"] // bucket["rec"] if bucket["rec"] else 0
        lines.append("SPORT %s count=%d recorded=%d mean=%d" %
                     (sport, bucket["count"], bucket["rec"], mean))
    return lines


def report_all(reg):
    """REPORT scope=all: global header, rollup values and sport table."""
    stats = summarize(reg)
    lines = ["OK STATS count=%d recorded=%d pending=%d" %
             (reg.count(), reg.recorded_count(), reg.pending_count())]
    lines.append("TOTAL_SCORE %d" % stats["total"])
    lines.append("MEAN %d" % stats["mean"])
    lines.append("MEDIAN %d" % stats["median"])
    lines.append("P90 %d" % stats["p90"])
    lines.append("MAX %d" % stats["max"])
    lines.append("MIN %d" % stats["min"])
    lines.append("OUTLIERS %d" % stats["outliers"])
    lines.append("SPORTS %d" % len({m["sport"] for m in reg.all_matches()}))
    lines.extend(sports_rollup(reg))
    return True, lines


def report_match(reg, match):
    """REPORT scope=match: identity, metrics, rank and verdict."""
    match_id = match["id"]
    score = domain.performance_score(match)
    lines = ["OK REPORT " + match_id,
             "SPORT " + match["sport"],
             "TEAMS %s vs %s" % (match["home"], match["away"]),
             "STATUS " + match["status"],
             "METRICS goals=%s assists=%s minutes=%s" % (
                 domain.render_metric(match, "goals"),
                 domain.render_metric(match, "assists"),
                 domain.render_metric(match, "minutes")),
             "SCORE %d" % score]
    if not domain.is_recorded(match):
        lines.append("RANK -/%d" % reg.recorded_count())
        lines.append("PERCENTILE 0")
    else:
        peers = [domain.performance_score(m) for m in reg.all_matches()
                 if domain.is_recorded(m)]
        total = len(peers)
        rank = 1 + sum(1 for s in peers if s > score)
        lower = sum(1 for s in peers if s < score)
        band = (10000 * lower) // (total - 1) if total > 1 else 10000
        lines.append("RANK %d/%d" % (rank, total))
        lines.append("PERCENTILE %d" % band)
    lines.append("VERDICT " + domain.verdict_for(score, match["status"]))
    return True, lines
