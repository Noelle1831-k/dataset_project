"""Statistical rollups and canonical output formatting."""
from domain import power_of, MAX_RESOURCE


class MetricsCalculator:
    """Computes integer-only distribution summaries over kingdoms."""

    def __init__(self, registry):
        self.registry = registry

    @staticmethod
    def mean(values):
        """Non-negative floor mean."""
        return sum(values) // len(values) if values else 0

    @staticmethod
    def median(values):
        """Integer median using floor for an even-sized sample."""
        if not values:
            return 0
        ordered = sorted(values)
        middle = len(ordered) // 2
        if len(ordered) % 2:
            return ordered[middle]
        return (ordered[middle - 1] + ordered[middle]) // 2

    @staticmethod
    def percentile(values, percent):
        """Nearest-rank percentile for a positive integer percent."""
        if not values:
            return 0
        ordered = sorted(values)
        index = (percent * len(ordered) + 99) // 100 - 1
        return ordered[max(0, min(index, len(ordered) - 1))]

    def rollup(self):
        """Build the canonical METRICS response line."""
        powers = [power_of(k) for k in self.registry.all()]
        stability = [k.stability for k in self.registry.all()]
        if not powers:
            return ("METRICS count=0 power_min=0 power_mean=0 power_median=0 "
                    "power_p90=0 stability_mean=0")
        return (f"METRICS count={len(powers)} power_min={min(powers)} "
                f"power_mean={self.mean(powers)} power_median={self.median(powers)} "
                f"power_p90={self.percentile(powers, 90)} "
                f"stability_mean={self.mean(stability)}")


def format_state(registry, turns):
    """Aggregate the full kingdom table into one state line."""
    gold = sum(k.gold for k in registry.all())
    food = sum(k.food for k in registry.all())
    troops = sum(k.troops for k in registry.all())
    pop = sum(k.pop for k in registry.all())
    allies, wars = registry.pair_counts()
    return (f"STATE kingdoms={len(registry.all())} turns={turns} gold={gold} "
            f"food={food} troops={troops} pop={pop} allies={allies} wars={wars}")
