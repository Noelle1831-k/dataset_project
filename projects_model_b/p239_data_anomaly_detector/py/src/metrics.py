"""Integer statistics, anomaly scoring, and canonical output formatting."""

def trunc_div(numerator, denominator):
    """Divide integers with truncation toward zero for cross-language parity."""
    if numerator >= 0:
        return numerator // denominator
    return -((-numerator) // denominator)


def summarize(entity):
    """Compute mean, median, count, maximum deviation, score, and anomaly rate."""
    values = sorted(entity.points)
    count = len(values)
    if count == 0:
        return {"n": 0, "mean": 0, "median": 0, "anomalies": 0,
                "maxdev": 0, "score": 0, "rate": 0}
    total = 0
    maxdev = 0
    anomalies = 0
    for value in values:
        total += value
        deviation = entity.deviation(value)
        if deviation > maxdev:
            maxdev = deviation
        if deviation > entity.threshold:
            anomalies += 1
    if count % 2 == 1:
        median = values[count // 2]
    else:
        median = trunc_div(values[count // 2 - 1] + values[count // 2], 2)
    score = min(10000, trunc_div(maxdev * 10000, entity.threshold))
    rate = trunc_div(anomalies * 10000, count)
    return {"n": count, "mean": trunc_div(total, count), "median": median,
            "anomalies": anomalies, "maxdev": maxdev, "score": score,
            "rate": rate}


def entity_score(entity):
    """Return the bounded anomaly-severity score in basis points."""
    return summarize(entity)["score"]


def render_analysis(entity):
    """Format the ANALYZE line from computed statistics."""
    stats = summarize(entity)
    return ("OK ANALYZE id=%s n=%d mean=%d median=%d anomalies=%d maxdev=%d "
            "score=%d rate=%d") % (entity.ident, stats["n"], stats["mean"],
            stats["median"], stats["anomalies"], stats["maxdev"],
            stats["score"], stats["rate"])


def render_item(entity):
    """Format one LIST row with its derived status metrics."""
    stats = summarize(entity)
    return ("ITEM id=%s name=%s baseline=%d threshold=%d points=%d "
            "anomalies=%d score=%d") % (entity.ident, entity.name,
            entity.baseline, entity.threshold, stats["n"],
            stats["anomalies"], stats["score"])


def render_summary_line(label, stats):
    """Format an optional aggregate metric line used by auditing callers."""
    return ("%s n=%d mean=%d median=%d anomalies=%d maxdev=%d score=%d") % (
        label, stats["n"], stats["mean"], stats["median"],
        stats["anomalies"], stats["maxdev"], stats["score"])
