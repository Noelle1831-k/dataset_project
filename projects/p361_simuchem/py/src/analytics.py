"""Aggregate statistics and deterministic report formatting."""

from query import count_by_verdict


def median_of(values):
    """Lower median for even counts; 0 for an empty sample."""
    n = len(values)
    if n == 0:
        return 0
    ordered = sorted(values)
    if n % 2 == 1:
        return ordered[n // 2]
    return ordered[n // 2 - 1]


def summarize(store):
    """Build the aggregate statistics dictionary."""
    runs = store.runs
    n = len(runs)
    rate_sum = 0
    abs_delta_sum = 0
    activation_sum = 0
    rates = []
    for rec in runs:
        rate_sum += rec.rate
        delta = rec.delta_e
        if delta < 0:
            abs_delta_sum += -delta
        else:
            abs_delta_sum += delta
        activation_sum += rec.activation
        rates.append(rec.rate)
    if n > 0:
        mean_rate = rate_sum // n
        mean_activation = activation_sum // n
        max_rate = max(rates)
        min_rate = min(rates)
        max_activation = max(r.activation for r in runs)
        min_activation = min(r.activation for r in runs)
        first_id = runs[0].run_id
        last_id = runs[-1].run_id
    else:
        mean_rate = 0
        mean_activation = 0
        max_rate = 0
        min_rate = 0
        max_activation = 0
        min_activation = 0
        first_id = 0
        last_id = 0
    exergic, endergic, neutral = count_by_verdict(store)
    return {
        "count": n,
        "first_id": first_id,
        "last_id": last_id,
        "rate_sum": rate_sum,
        "abs_delta_sum": abs_delta_sum,
        "activation_sum": activation_sum,
        "mean_rate": mean_rate,
        "mean_activation": mean_activation,
        "median_rate": median_of(rates),
        "max_rate": max_rate,
        "min_rate": min_rate,
        "max_activation": max_activation,
        "min_activation": min_activation,
        "exergic": exergic,
        "endergic": endergic,
        "neutral": neutral,
    }


def format_stats(stats):
    """Render the multi-line STATS report block."""
    lines = []
    lines.append("STATS %d" % stats["count"])
    lines.append("ID %d %d" % (stats["first_id"], stats["last_id"]))
    lines.append("SUM %d %d %d" % (stats["rate_sum"], stats["abs_delta_sum"], stats["activation_sum"]))
    lines.append("MEAN %d %d" % (stats["mean_rate"], stats["mean_activation"]))
    lines.append("MEDIAN %d" % stats["median_rate"])
    lines.append("MAX %d %d" % (stats["max_rate"], stats["max_activation"]))
    lines.append("MIN %d %d" % (stats["min_rate"], stats["min_activation"]))
    lines.append("VERD %d %d %d" % (stats["exergic"], stats["endergic"], stats["neutral"]))
    return lines


def format_run(rec):
    """Canonical single-line run representation."""
    return "RUN %d %s %s %d %d %d %d %s" % (
        rec.run_id, rec.reactant, rec.catalyst,
        rec.delta_e, rec.activation, rec.rate, rec.yield_pct, rec.verdict)
