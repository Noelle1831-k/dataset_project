"""Integer statistical rollups and report formatting."""


def lower_median(values):
    """Return the lower middle value of an already sorted list."""
    return values[(len(values) - 1) // 2]


def p90_value(values):
    """Return the deterministic lower-index ninetieth percentile."""
    return values[((len(values) - 1) * 9) // 10]


class MetricsCalculator:
    """Computes aggregate garrison statistics for REPORT."""

    def __init__(self, registry):
        self.registry = registry

    def garrison_values(self):
        """Collect garrisons in ascending numeric order."""
        return sorted(province.garrison for province in self.registry.ordered())

    def summary(self):
        """Return count, sums, mean, median and p90 as integers."""
        values = self.garrison_values()
        garrison_sum, resource_sum, tech_sum = self.registry.totals()
        count = len(values)
        mean = garrison_sum // count if count else 0
        median = lower_median(values) if count else 0
        p90 = p90_value(values) if count else 0
        return count, garrison_sum, resource_sum, tech_sum, mean, median, p90

    def render(self, ranked):
        """Format the full REPORT response, including owner rollups and TOP."""
        count, gsum, rsum, tsum, mean, median, p90 = self.summary()
        lines = ["TOTAL %d" % count]
        lines.append("SUM garrison=%d resource=%d tech=%d" % (gsum, rsum, tsum))
        lines.append("MEAN garrison=%d" % mean)
        lines.append("MEDIAN garrison=%d" % median)
        lines.append("P90 garrison=%d" % p90)
        rollup = self.registry.owner_rollup()
        present = [owner for owner in (0, 1, 2) if rollup[owner][0] > 0]
        lines.append("OWNERS %d" % len(present))
        for owner in present:
            lines.append("OWNER %d %d %d" % (owner, rollup[owner][0],
                                             rollup[owner][1]))
        for rank, province in enumerate(ranked, 1):
            lines.append("TOP %d %d %d" % (rank, province.pid,
                                            province.score()))
        return lines
