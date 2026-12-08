"""Statistical rollups and canonical row formatting."""

from domain import is_outlier

ROW_TEMPLATE = ("ROW id=%s species=%s habitat=%s status=%s "
                "wellness=%d health=%d score=%d")
STATS_TEMPLATE = ("OK STATS total=%d active=%d released=%d mean=%d median=%d "
                  "p90=%d outliers=%d conservation=%d")


def render_row(animal):
    """Format one resident as a stable key/value row line."""
    return ROW_TEMPLATE % (animal.ident, animal.species, animal.habitat,
                           animal.status, animal.wellness, animal.health,
                           animal.score())


def mean_wellness(values):
    """Integer floor mean, with an empty cohort yielding zero."""
    if not values:
        return 0
    return sum(values) // len(values)


def median_wellness(values):
    """Lower-middle for odd cohorts, floor average of the middles for even ones."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile_90(values):
    """Nearest-rank p90 index, clamped by construction to the last element."""
    if not values:
        return 0
    ordered = sorted(values)
    index = ((len(ordered) - 1) * 90) // 100
    return ordered[index]


def summarize(registry):
    """Produce the single-line sanctuary rollup."""
    animals = registry.all()
    values = [animal.wellness for animal in animals]
    mean = mean_wellness(values)
    outliers = sum(1 for value in values if is_outlier(value, mean))
    total = len(animals)
    conservation = registry.released * 10000 // total if total else 0
    return STATS_TEMPLATE % (total, registry.active, registry.released, mean,
                             median_wellness(values), percentile_90(values),
                             outliers, conservation)
