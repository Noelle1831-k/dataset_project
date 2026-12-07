"""Integer statistics and canonical output formatting."""

from domain import SCORE_CAP, classify, threshold_for


def integer_median(values):
    """Return the lower-middle integer median without floating point."""
    ordered = sorted(values)
    n = len(ordered)
    if n % 2 == 1:
        return ordered[n // 2]
    return (ordered[n // 2 - 1] + ordered[n // 2]) // 2


def compute_stats(dataset):
    """Compute all anomaly aggregates for one dataset."""
    values = dataset.values
    n = len(values)
    mean = sum(values) // n
    median = integer_median(values)
    deviations = [abs(value - median) for value in values]
    mad = integer_median(deviations)
    threshold = threshold_for(dataset.sensitivity)
    scores = [min(SCORE_CAP, dev * SCORE_CAP // (mad + 1)) for dev in deviations]
    anomalies = sum(1 for score in scores if score >= threshold)
    rate = anomalies * SCORE_CAP // n
    max_score = max(scores)
    status = classify(max_score, dataset.sensitivity)
    return {
        "n": n,
        "mean": mean,
        "median": median,
        "mad": mad,
        "threshold": threshold,
        "scores": scores,
        "anomalies": anomalies,
        "rate": rate,
        "max_score": max_score,
        "status": status,
    }


def format_report(dataset, stats):
    """Render a summary line followed by one line per observation."""
    lines = [
        "REPORT id=%s n=%d mean=%d median=%d mad=%d threshold=%d anomalies=%d rate=%d max_score=%d status=%s"
        % (
            dataset.ident,
            stats["n"],
            stats["mean"],
            stats["median"],
            stats["mad"],
            stats["threshold"],
            stats["anomalies"],
            stats["rate"],
            stats["max_score"],
            stats["status"],
        )
    ]
    for index, value in enumerate(dataset.values):
        point_status = classify(stats["scores"][index], dataset.sensitivity)
        lines.append(
            "POINT index=%d value=%d score=%d status=%s"
            % (index, value, stats["scores"][index], point_status)
        )
    return lines


def format_filter_row(dataset, stats):
    """Render one filtered dataset in a compact query row."""
    return "FILTER id=%s name=%s n=%d max_score=%d rate=%d anomalies=%d status=%s" % (
        dataset.ident,
        dataset.name,
        stats["n"],
        stats["max_score"],
        stats["rate"],
        stats["anomalies"],
        stats["status"],
    )


def metric_value(stats, mode):
    """Select the ranking key named by the protocol."""
    if mode == "rate":
        return stats["rate"]
    if mode == "anomalies":
        return stats["anomalies"]
    return stats["max_score"]


def format_rank_row(position, dataset, stats, mode):
    """Render a stable ranked row with its selected metric."""
    return "RANK position=%d id=%s name=%s by=%s value=%d" % (
        position,
        dataset.ident,
        dataset.name,
        mode,
        metric_value(stats, mode),
    )
