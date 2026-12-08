"""Predicate scans, multi-key ordering, and top-K leaderboard selection."""
from domain import field_value


def matches(left, op, right):
    """Evaluate one canonical comparison operator."""
    if op == "lt":
        return left < right
    if op == "le":
        return left <= right
    if op == "gt":
        return left > right
    if op == "ge":
        return left >= right
    return left == right


def filter_planets(registry, field, op, value):
    """Return matching planets in ascending identifier order."""
    selected = [planet for planet in registry.planets.values()
                if matches(field_value(planet, field), op, value)]
    return sorted(selected, key=lambda planet: planet.pid)


def leaderboard(registry, field, limit):
    """Rank by metric descending with identifier as the stable tie-break."""
    ranked = sorted(registry.planets.values(),
                    key=lambda planet: (-field_value(planet, field), planet.pid))
    return ranked[:limit]


def metric_span(registry, field):
    """Return the min and max metric values across the repository."""
    values = [field_value(planet, field)
              for planet in registry.planets.values()]
    if not values:
        return 0, 0
    return min(values), max(values)
