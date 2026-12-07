"""Integer-only roster statistics and canonical REPORT rendering."""


def mean_value(values):
    """Compute a floor integer mean, returning zero for an empty sample."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_value(values):
    """Compute a lower-middle integer median for odd and even samples."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def nearest_rank_percentile(values, percentile):
    """Return the nearest-rank percentile using a zero-based integer index."""
    if not values:
        return 0
    ordered = sorted(values)
    index = ((len(ordered) - 1) * percentile) // 100
    return ordered[index]


class MetricsCalculator:
    """Build all REPORT fields from the live roster in one deterministic pass."""

    def calculate(self, players):
        """Return a summary dictionary with zero-filled empty-roster metrics."""
        if not players:
            return {
                "roster": 0, "avg_skill": 0, "median_skill": 0,
                "p90_skill": 0, "avg_score": 0, "top_score": 0, "elite": 0,
            }
        skills = [player["skill"] for player in players]
        scores = [player["score"] for player in players]
        elite = 0
        for score in scores:
            if score >= 80:
                elite += 1
        return {
            "roster": len(players),
            "avg_skill": mean_value(skills),
            "median_skill": median_value(skills),
            "p90_skill": nearest_rank_percentile(skills, 90),
            "avg_score": mean_value(scores),
            "top_score": max(scores),
            "elite": elite,
        }

    def render(self, summary, budget, slots):
        """Format the single canonical OK REPORT output line."""
        return (
            "OK REPORT roster=%d slots=%d budget=%d avg_skill=%d median_skill=%d "
            "p90_skill=%d avg_score=%d top_score=%d elite=%d"
            % (summary["roster"], slots, budget, summary["avg_skill"],
               summary["median_skill"], summary["p90_skill"], summary["avg_score"],
               summary["top_score"], summary["elite"])
        )
