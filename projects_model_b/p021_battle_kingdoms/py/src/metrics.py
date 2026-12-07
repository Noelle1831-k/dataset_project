"""Statistical rollups and canonical output formatters."""
from domain import BUILD_FIELD, KINDS


def median_of(values):
    """Return the lower-middle integer median of a sorted numeric sample."""
    if not values:
        return 0
    ordered = sorted(values)
    size = len(ordered)
    middle = size // 2
    if size % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile_of(values, percent):
    """Return the nearest-rank percentile using integer index arithmetic."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (len(ordered) - 1) * percent // 100
    return ordered[index]


def spread_of(values):
    """Return (max, max - min) so reports can describe the observed range."""
    if not values:
        return 0, 0
    ordered = sorted(values)
    return ordered[-1], ordered[-1] - ordered[0]


def format_state(kingdom):
    """Render one kingdom as the canonical STATE record."""
    return (
        "STATE {0} status={1} gold={2} wood={3} stone={4} farms={5} mines={6} "
        "barracks={7} walls={8} spear={9} archer={10} knight={11} troops={12} "
        "power={13} raids_won={14} raids_lost={15}"
    ).format(
        kingdom.name,
        kingdom.status,
        kingdom.gold,
        kingdom.wood,
        kingdom.stone,
        kingdom.farms,
        kingdom.mines,
        kingdom.barracks,
        kingdom.walls,
        kingdom.spear,
        kingdom.archer,
        kingdom.knight,
        kingdom.total_troops(),
        kingdom.power(),
        kingdom.raids_won,
        kingdom.raids_lost,
    )


def format_summary(registry, journal):
    """Render the realm-wide SUMMARY rollup including prestige dispersion."""
    totals = registry.tally()
    powers = [kingdom.power() for kingdom in registry.all()]
    kingdom_count = totals["kingdoms"]
    mean_power = totals["power"] // kingdom_count if kingdom_count else 0
    highest, width = spread_of(powers)
    return (
        "SUMMARY kingdoms={0} active={1} fallen={2} gold={3} wood={4} stone={5} "
        "troops={6} power={7} mean_power={8} median_power={9} p90_power={10} "
        "max_power={11} spread={12} journal={13}"
    ).format(
        kingdom_count,
        totals["active"],
        totals["fallen"],
        totals["gold"],
        totals["wood"],
        totals["stone"],
        totals["troops"],
        totals["power"],
        mean_power,
        median_of(powers),
        percentile_of(powers, 90),
        highest,
        width,
        journal.depth(),
    )


def building_breakdown(kingdom):
    """Return an ordered tuple of (kind, count) pairs for diagnostics."""
    return tuple((kind, getattr(kingdom, BUILD_FIELD[kind])) for kind in KINDS)
