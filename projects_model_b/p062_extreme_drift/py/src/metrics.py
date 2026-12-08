"""Aggregate rollups (mean, median, p90, outliers) and STATS formatting."""

from search import count_below


def percentile90(values):
    """Nearest-rank 90th percentile over an ascending integer list."""
    if not values:
        return 0
    count = len(values)
    index = (count * 90) // 100
    if index >= count:
        index = count - 1
    return values[index]


def median_of(values):
    """Floor median; even counts average the two middle values."""
    if not values:
        return 0
    count = len(values)
    half = count // 2
    if count % 2 == 1:
        return values[half]
    return (values[half - 1] + values[half]) // 2


class MetricsCalculator:
    """Turns the live roster into one deterministic aggregate record."""

    def __init__(self, drivers):
        self.drivers = drivers

    def summarize(self):
        """Compute the STATS field map from current totals."""
        totals = [driver.total for driver in self.drivers]
        totals.sort()
        count = len(totals)
        runs = 0
        total = 0
        spins = 0
        for driver in self.drivers:
            runs += driver.runs
            total += driver.total
            spins += driver.spins
        mean = total // count if count > 0 else 0
        return {
            "drivers": count,
            "runs": runs,
            "total": total,
            "mean": mean,
            "median": median_of(totals),
            "p90": percentile90(totals),
            "outliers": count_below(self.drivers, mean // 2),
            "spins": spins,
        }

    def render(self):
        """Render the single canonical STATS line."""
        stats = self.summarize()
        return ("STATS drivers=%d runs=%d total=%d mean=%d median=%d p90=%d outliers=%d spins=%d"
                % (stats["drivers"], stats["runs"], stats["total"], stats["mean"],
                   stats["median"], stats["p90"], stats["outliers"], stats["spins"]))
