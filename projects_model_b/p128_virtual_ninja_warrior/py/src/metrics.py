"""Integer statistical rollups and canonical report formatting."""


def percentile90(sorted_scores):
    """Nearest-rank p90 index using integer ceiling arithmetic."""
    if not sorted_scores:
        return 0
    index = (9 * len(sorted_scores) + 9) // 10 - 1
    return sorted_scores[max(0, min(index, len(sorted_scores) - 1))]


def summarize(registry):
    """Compute count, vitality, score, central tendency, and outlier statistics."""
    ninjas = registry.all()
    count = len(ninjas)
    active, down = registry.counts()
    total_score = sum(ninja.score for ninja in ninjas)
    total_missions = sum(ninja.missions for ninja in ninjas)
    scores = sorted(ninja.score for ninja in ninjas)
    if count == 0:
        return (f"OK REPORT count=0 active=0 down=0 total_score=0 avg_score=0 "
                f"median_score=0 p90=0 max_score=0 total_missions=0 outliers=0")
    average = total_score // count
    median = scores[(count - 1) // 2]
    p90 = percentile90(scores)
    maximum = scores[-1]
    outliers = 0
    if average > 0:
        for score in scores:
            if score > average * 2:
                outliers += 1
    return (f"OK REPORT count={count} active={active} down={down} total_score={total_score} "
            f"avg_score={average} median_score={median} p90={p90} max_score={maximum} "
            f"total_missions={total_missions} outliers={outliers}")
