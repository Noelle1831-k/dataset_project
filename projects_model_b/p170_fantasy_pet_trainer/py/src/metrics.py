"""Aggregate report calculations over the live pet registry."""

from search import ranked


def median_of(values):
    """Integer median: middle value, or floor of the two-middle average."""
    count = len(values)
    if count <= 0:
        return 0
    middle = (count - 1) // 2
    if count % 2 == 1:
        return values[middle]
    return (values[middle] + values[middle + 1]) // 2


def percentile_nearest_rank(values, percent):
    """Pick a lower-biased integer index for deterministic percentiles."""
    if not values:
        return 0
    index = ((len(values) - 1) * percent) // 100
    return values[index]


class MetricsCalculator:
    """Turn registry contents into the canonical REPORT line."""

    def __init__(self, registry):
        self.registry = registry

    def report(self):
        pets = self.registry.all_pets()
        count = len(pets)
        total = self.registry.total_sum()
        if count == 0:
            return "REPORT count=0 sum=0 mean=0 median=0 p90=0 outliers=0 leader=-"
        mean = total // count
        order = ranked(pets)
        values = sorted(pet.total for pet in pets)
        outliers = sum(1 for value in values if value > mean * 2)
        leader = order[0].pet_id
        return "REPORT count=%d sum=%d mean=%d median=%d p90=%d outliers=%d leader=%s" % (
            count, total, mean, median_of(values),
            percentile_nearest_rank(values, 90), outliers, leader,
        )
