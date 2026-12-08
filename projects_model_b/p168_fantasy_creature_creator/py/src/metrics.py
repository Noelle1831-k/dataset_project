"""Integer statistical rollups and canonical STATS formatting."""

import domain


class MetricsCalculator:
    """Computes count, floor mean, median, p90, range and outlier counts."""

    def __init__(self, score_fn):
        self.score_fn = score_fn

    def compute(self, creatures):
        """Return a dict of integer statistics for the supplied population."""
        values = sorted(self.score_fn(creature) for creature in creatures)
        count = len(values)
        if count == 0:
            return {"count": 0, "mean": 0, "median": 0, "p90": 0, "min": 0,
                    "max": 0, "outliers": 0}
        total = sum(values)
        mean = total // count
        middle = count // 2
        if count % 2 == 1:
            median = values[middle]
        else:
            median = (values[middle - 1] + values[middle]) // 2
        p90 = values[((count - 1) * 90) // 100]
        deviation = sum(abs(value - mean) for value in values) // count
        outliers = 0
        if deviation > 0:
            threshold = 2 * deviation
            for value in values:
                if abs(value - mean) > threshold:
                    outliers += 1
        return {"count": count, "mean": mean, "median": median, "p90": p90,
                "min": values[0], "max": values[-1], "outliers": outliers}


def format_stats(stats, species_counts):
    """Render the single-line STATS record with a sorted species bracket."""
    members = ",".join("%s=%d" % (name, count) for name, count in species_counts)
    return ("STATS count=%d mean=%d median=%d p90=%d min=%d max=%d outliers=%d "
            "species=[%s]" % (stats["count"], stats["mean"], stats["median"],
                              stats["p90"], stats["min"], stats["max"],
                              stats["outliers"], members))


def species_counts(creatures):
    """Sorted (species, count) pairs for the rendered bracket."""
    counts = {}
    for creature in creatures:
        counts[creature.species] = counts.get(creature.species, 0) + 1
    return sorted(counts.items())


def describe_scores(creatures):
    """Diagnostic helper listing raw score values for test inspection."""
    return [domain.score(creature) for creature in creatures]
