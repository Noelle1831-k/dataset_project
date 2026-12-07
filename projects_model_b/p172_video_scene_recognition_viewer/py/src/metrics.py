"""Integer statistics and canonical output formatting."""

import domain


def render_scene(prefix, scene):
    """Render a scene as one stable protocol line."""
    return "{} id={} start={} end={} dur={} score={} label={}".format(
        prefix, scene.ident, scene.start, scene.end, scene.duration, scene.score, scene.label
    )


def percentile_90(scores):
    """Pick the nearest-rank 90th percentile using integer index math."""
    if not scores:
        return 0
    index = (len(scores) * 9 + 9) // 10 - 1
    return scores[index]


def median_score(scores):
    """Compute an integer median with floor behavior for even counts."""
    count = len(scores)
    if count == 0:
        return 0
    middle = count // 2
    if count % 2 == 1:
        return scores[middle]
    return (scores[middle - 1] + scores[middle]) // 2


def count_outliers(scores, mean):
    """Count scores far enough from the mean to trigger an alert."""
    total = 0
    for score in scores:
        distance = score - mean if score >= mean else mean - score
        if distance >= domain.OUTLIER_DISTANCE:
            total += 1
    return total


class MetricsCalculator:
    """Roll up a scene collection into deterministic integer statistics."""

    def __init__(self, scenes):
        self.scenes = list(scenes)

    def summarize(self):
        """Return the report fields in protocol order."""
        scores = sorted(scene.score for scene in self.scenes)
        count = len(scores)
        duration = 0
        total_score = 0
        for scene in self.scenes:
            duration += scene.duration
            total_score += scene.score
        mean = total_score // count if count else 0
        return {
            "count": count,
            "total_duration": duration,
            "mean_score": mean,
            "median_score": median_score(scores),
            "p90_score": percentile_90(scores),
            "outliers": count_outliers(scores, mean),
        }


def render_report(stats):
    """Render report statistics as one canonical line."""
    return "REPORT count={} total_duration={} mean_score={} median_score={} p90_score={} outliers={}".format(
        stats["count"],
        stats["total_duration"],
        stats["mean_score"],
        stats["median_score"],
        stats["p90_score"],
        stats["outliers"],
    )
