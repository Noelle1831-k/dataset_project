"""Fleet security rollups computed with exact integer arithmetic."""

from domain import KINDS, VERDICTS


class MetricsCalculator:
    """Derives integer summary statistics from the live registry."""

    def __init__(self, registry):
        self.registry = registry

    def scores(self):
        return sorted(record.score for record in self.registry.ordered())

    def mean(self, values):
        if not values:
            return 0
        total = 0
        for value in values:
            total += value
        return total // len(values)

    def median(self, values):
        if not values:
            return 0
        middle = len(values) // 2
        if len(values) % 2 == 1:
            return values[middle]
        return (values[middle - 1] + values[middle]) // 2

    def percentile90(self, values):
        if not values:
            return 0
        index = (90 * len(values) + 99) // 100 - 1
        return values[max(0, min(index, len(values) - 1))]

    def render(self):
        """Emit a fixed-order, locale-independent report block."""
        values = self.scores()
        count = len(values)
        lines = [
            "REPORT count=%d mean_score=%d median_score=%d p90_score=%d min_score=%d max_score=%d"
            % (count, self.mean(values), self.median(values), self.percentile90(values),
               values[0] if values else 0, values[-1] if values else 0)
        ]
        lines.append("VERDICT %s" % " ".join(
            "%s=%d" % (verdict, self.registry.verdict_counts[verdict])
            for verdict in VERDICTS))
        lines.append("KIND %s" % " ".join(
            "%s=%d" % (kind, self.registry.kind_counts[kind]) for kind in KINDS))
        critical = sum(1 for value in values if value >= 8000)
        lines.append("ALERT total=%d critical=%d" % (self.registry.alerts, critical))
        return lines
