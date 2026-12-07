"""Statistical rollups over discipline vectors plus output formatters."""


class MetricsCalculator:
    """Integer-only statistics so every language reports identical bytes."""

    def __init__(self, registry):
        self.registry = registry

    def mean(self, values):
        """Floor integer mean of a non-empty vector."""
        if not values:
            return 0
        total = 0
        for value in values:
            total += value
        return total // len(values)

    def median(self, values):
        """Lower-middle integer median, averaging the middle pair on ties."""
        if not values:
            return 0
        ordered = sorted(values)
        size = len(ordered)
        mid = size // 2
        if size % 2 == 1:
            return ordered[mid]
        return (ordered[mid - 1] + ordered[mid]) // 2

    def maximum(self, values):
        """Largest sample or zero for an empty vector."""
        if not values:
            return 0
        best = values[0]
        for value in values[1:]:
            if value > best:
                best = value
        return best

    def percentile(self, values, pct):
        """Nearest-rank percentile with a clamped 0..100 argument."""
        if not values:
            return 0
        if pct < 0:
            pct = 0
        if pct > 100:
            pct = 100
        ordered = sorted(values)
        rank = (pct * len(ordered) + 99) // 100
        if rank < 1:
            rank = 1
        if rank > len(ordered):
            rank = len(ordered)
        return ordered[rank - 1]

    def spread(self, values):
        """Max minus min, useful as a discipline volatility probe."""
        if not values:
            return 0
        return self.maximum(values) - min(values)

    def summary(self, registry):
        """Assemble the counter/statistic bundle consumed by the formatter."""
        values = registry.discipline_values()
        return {
            "mean": self.mean(values),
            "median": self.median(values),
            "max": self.maximum(values),
            "spread": self.spread(values),
        }

    def render(self, registry, match, journal):
        """Build the canonical STATS line."""
        bundle = self.summary(registry)
        top = registry.top()
        return "STATS flags=%d fouls=%d cards=%d goals=%d alerts=%d mean=%d median=%d max=%d top=%s" % (
            match.flags, match.fouls, match.cards, match.goals, match.alerts,
            bundle["mean"], bundle["median"], bundle["max"], top if top else "-")

    def render_query(self, hits, field, value):
        """Build the canonical QUERY line."""
        return "QUERY %d %s=%s" % (hits, field, value)
