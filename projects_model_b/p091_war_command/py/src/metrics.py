"""Integer statistical rollups, percentile selection, and report formatting."""
from domain import GARRISON, MARCHING, FORTIFIED, ENGAGED

STATUS_ORDER = (GARRISON, MARCHING, FORTIFIED, ENGAGED)


def sorted_powers(registry):
    """Collect ascending power values without floating point arithmetic."""
    values = []
    for unit in registry.all():
        values.append(unit.power)
    values.sort()
    return values


def median_value(values):
    """Return the exact lower-middle median, averaging the central pair."""
    n = len(values)
    if n == 0:
        return 0
    if n % 2 == 1:
        return values[n // 2]
    return (values[n // 2 - 1] + values[n // 2]) // 2


def percentile_value(values, percent):
    """Select a nearest-rank-free integer index over sorted values."""
    if not values:
        return 0
    index = ((len(values) - 1) * percent) // 100
    return values[index]


class MetricsCalculator:
    """Builds deterministic campaign statistics from repository aggregates."""

    def __init__(self, world, registry):
        self.world = world
        self.registry = registry

    def calculate(self):
        values = sorted_powers(self.registry)
        n = len(values)
        total = self.registry.total_power()
        mean = (total // n) if n else 0
        counts = self.registry.status_counts()
        return {
            "units": n,
            "power_total": total,
            "power_mean": mean,
            "power_median": median_value(values),
            "power_p90": percentile_value(values, 90),
            "power_max": values[-1] if values else 0,
            "upkeep_total": self.registry.total_upkeep(),
            "supply_left": self.world.supply - self.registry.total_upkeep(),
            "tick": self.world.tick,
            "garrison": counts[GARRISON],
            "marching": counts[MARCHING],
            "fortified": counts[FORTIFIED],
            "engaged": counts[ENGAGED],
        }

    def render(self):
        data = self.calculate()
        return ("OK REPORT units={units} power_total={power_total} "
                "power_mean={power_mean} power_median={power_median} "
                "power_p90={power_p90} power_max={power_max} "
                "upkeep_total={upkeep_total} supply_left={supply_left} tick={tick} "
                "garrison={garrison} marching={marching} fortified={fortified} "
                "engaged={engaged}").format(**data)
