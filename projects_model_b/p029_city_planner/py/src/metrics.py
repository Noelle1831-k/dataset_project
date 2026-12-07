"""Statistical rollups and canonical output formatters for the city."""

from domain import (KIND_ORDER, building_capacity, building_jobs,
                    building_tax, building_upkeep)


def mean_level_x100(buildings):
    """Average lot level scaled by 100 using floor division."""
    total = 0
    for building in buildings:
        total += building.level * 100
    if not buildings:
        return 0
    return total // len(buildings)


def median_level_x100(buildings):
    """Median lot level, scaled by 100 and stable for even counts."""
    levels = sorted(building.level for building in buildings)
    if not levels:
        return 0
    middle = len(levels) // 2
    if len(levels) % 2 == 1:
        return levels[middle] * 100
    return (levels[middle - 1] + levels[middle]) * 50


def level_spread(buildings):
    """Difference between tallest and smallest lot levels."""
    if not buildings:
        return 0
    levels = [building.level for building in buildings]
    return max(levels) - min(levels)


def utilization_x100(population, capacity):
    """Population pressure as a bounded two-decimal integer ratio."""
    if capacity <= 0:
        return 0
    ratio = population * 100 // capacity
    return min(100, max(0, ratio))


def district_score(row):
    """Deterministic productivity score for a district leaderboard."""
    return row["tax"] * 4 + row["capacity"] + row["jobs"] * 2 - row["upkeep"] * 3


def render_summary(registry):
    """Render aggregate, statistical, and kind-breakdown report lines."""
    state = registry.state
    totals = registry.totals()
    lots = registry.ordered()
    counts = registry.kind_counts()
    city = ("CITY tick={} treasury={} population={} happiness={} buildings={}"
            " capacity={} jobs={} revenue={} upkeep={}").format(
                state["tick"], state["treasury"], state["population"],
                state["happiness"], len(lots), totals["capacity"],
                totals["jobs"], totals["tax"], totals["upkeep"])
    metrics = ("METRICS mean_level_x100={} median_level_x100={}"
               " utilization_x100={} level_spread={}").format(
                   mean_level_x100(lots), median_level_x100(lots),
                   utilization_x100(state["population"], totals["capacity"]),
                   level_spread(lots))
    kinds = "KINDS " + " ".join("{}={}".format(kind, counts[kind])
                                for kind in KIND_ORDER)
    return [city, metrics, kinds]


def render_row(building):
    """Render one search-result lot with its economics."""
    return ("ROW id={} kind={} district={} level={} capacity={} jobs={}"
            " tax={} upkeep={}").format(
                building.ident, building.kind, building.district,
                building.level, building_capacity(building),
                building_jobs(building), building_tax(building),
                building_upkeep(building))


def render_rank(position, row):
    """Render one leaderboard position from a district aggregate."""
    return ("RANK pos={} district={} buildings={} capacity={} jobs={}"
            " tax={} upkeep={} score={}").format(
                position, row["district"], row["buildings"], row["capacity"],
                row["jobs"], row["tax"], row["upkeep"], row["score"])
