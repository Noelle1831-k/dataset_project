"""Statistical rollups and canonical metric formatters."""

from domain import clamp, idiv, verdict


def analyze(samples, base, intensity):
    """Compute mean, median, p90, contrast and the composite focus score."""
    count = len(samples)
    total = 0
    for value in samples:
        total += value
    mean = idiv(total, count)
    ordered = sorted(samples)
    if count % 2 == 1:
        median = ordered[count // 2]
    else:
        median = idiv(ordered[count // 2 - 1] + ordered[count // 2], 2)
    index = ((count - 1) * 90) // 100
    p90 = ordered[index]
    contrast = ordered[count - 1] - ordered[0]
    energy = 0
    for position in range(1, count):
        energy += abs(samples[position] - samples[position - 1])
    if count > 1:
        avg_grad = energy // (count - 1)
    else:
        avg_grad = 0
    score = clamp(base + idiv(avg_grad * intensity, 100), 0, 1000)
    return {
        "n": count,
        "mean": mean,
        "median": median,
        "p90": p90,
        "contrast": contrast,
        "score": score,
        "verdict": verdict(score),
    }


def render_metrics(ident, stats):
    """Canonical single-line METRICS reply."""
    template = "OK METRICS id=%s mean=%d median=%d p90=%d contrast=%d score=%d verdict=%s"
    return template % (
        ident,
        stats["mean"],
        stats["median"],
        stats["p90"],
        stats["contrast"],
        stats["score"],
        stats["verdict"],
    )


def render_row(asset, stats):
    """Leaderboard row shared by FILTER output."""
    template = "ROW id=%s score=%d mean=%d contrast=%d verdict=%s"
    return template % (
        asset.ident,
        stats["score"],
        stats["mean"],
        stats["contrast"],
        stats["verdict"],
    )


def render_asset(asset, score, verdict_name, history):
    """Full descriptor used by INSPECT."""
    template = "ASSET id=%s w=%d h=%d base=%d intensity=%d n=%d score=%d verdict=%s history=%d"
    return template % (
        asset.ident,
        asset.width,
        asset.height,
        asset.base,
        asset.intensity,
        len(asset.samples),
        score,
        verdict_name,
        history,
    )
