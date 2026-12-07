"""Statistical rollups and canonical report formatting."""
from domain import OVER_UTIL, UNDER_UTIL


class MetricsCalculator:
    """Compute bounded integer utilization statistics."""

    def __init__(self, records):
        self.records = list(records)
        self.values = sorted(workspace.utilization_bps() for workspace in self.records)

    def count(self):
        """Number of workspaces in the sample."""
        return len(self.records)

    def mean_bps(self):
        """Floored arithmetic mean of per-workspace utilization."""
        if not self.values:
            return 0
        return sum(self.values) // len(self.values)

    def median_bps(self):
        """Lower median, preserving an existing sample value."""
        if not self.values:
            return 0
        return self.values[(len(self.values) - 1) // 2]

    def p90_bps(self):
        """Nearest-rank 90th percentile."""
        if not self.values:
            return 0
        index = (9 * len(self.values) - 1) // 10
        return self.values[index]

    def alerts(self):
        """Count over- and under-utilized workspaces under policy thresholds."""
        over = 0
        under = 0
        for value in self.values:
            if value >= OVER_UTIL:
                over += 1
            elif value < UNDER_UTIL:
                under += 1
        return over, under

    def render_report(self, totals):
        """Render the one-line aggregate report."""
        seats = totals["seats"]
        occupied = totals["occupied"]
        utilization = occupied * 10000 // seats if seats else 0
        over, under = self.alerts()
        return (
            f"OK REPORT count={totals['count']} seats={seats} occupied={occupied} "
            f"utilization_bps={utilization} mean_bps={self.mean_bps()} "
            f"median_bps={self.median_bps()} p90_bps={self.p90_bps()} "
            f"over={over} under={under}"
        )
