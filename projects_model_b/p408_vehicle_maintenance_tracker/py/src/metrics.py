"""Integer statistical rollups and canonical report rendering."""


def median_cost(costs):
    """Return the lower median, or zero for an empty sample."""
    if not costs:
        return 0
    ordered = sorted(costs)
    return ordered[(len(ordered) - 1) // 2]


def percentile_cost(costs, percent):
    """Return a nearest-rank percentile using only integer arithmetic."""
    if not costs:
        return 0
    ordered = sorted(costs)
    rank = (percent * len(ordered) + 99) // 100
    index = max(0, rank - 1)
    return ordered[index]


class MetricsCalculator:
    """Compute report totals from non-negative integer service costs."""

    def __init__(self, costs):
        self.costs = list(costs)
        self.total = sum(self.costs)
        self.count = len(self.costs)

    def average(self):
        """Non-negative floor division of total cost by service count."""
        return self.total // self.count if self.count else 0

    def summary(self, vehicle_count):
        """Return a compact, ordered metric dictionary for rendering."""
        return {
            "vehicles": vehicle_count,
            "services": self.count,
            "cost": self.total,
            "avg": self.average(),
            "median": median_cost(self.costs),
            "p90": percentile_cost(self.costs, 90),
        }


def render_summary(summary):
    """Render one canonical REPORT rollup line."""
    return (
        f"REPORT vehicles={summary['vehicles']} services={summary['services']} "
        f"cost={summary['cost']} avg={summary['avg']} "
        f"median={summary['median']} p90={summary['p90']}"
    )


def render_rank(position, row):
    """Render one leaderboard row with a stable one-based position."""
    return f"RANK {position} id={row['id']} services={row['services']} cost={row['cost']}"
