"""Integer statistical rollups and canonical output formatters."""
from domain import unit_line


def integer_mean(values):
    """Floor-average a non-empty integer sequence."""
    return sum(values) // len(values) if values else 0


def median_value(values):
    """Return the lower-middle value for even samples."""
    if not values:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def percentile(values, percent):
    """Nearest lower-rank percentile with exact integer indexing."""
    if not values:
        return 0
    ordered = sorted(values)
    index = (len(ordered) - 1) * percent // 100
    return ordered[index]


def count_outliers(values):
    """Count power values more than 100 above the integer mean."""
    if not values:
        return 0
    ceiling = integer_mean(values) + 100
    total = 0
    for value in values:
        if value > ceiling:
            total += 1
    return total


def winrate_basis_points(wins, losses):
    """Win rate scaled to basis points without floating point."""
    games = wins + losses
    return wins * 10000 // games if games else 0


def format_unit(unit):
    """Delegate one unit's canonical row rendering."""
    return unit_line(unit)


def render_stats(units, battle):
    """Build the two-line aggregate report."""
    powers = [unit.power for unit in units]
    active = sum(1 for unit in units if unit.active == 1)
    mean = integer_mean(powers)
    median = median_value(powers)
    p90 = percentile(powers, 90)
    low = min(powers) if powers else 0
    high = max(powers) if powers else 0
    outliers = count_outliers(powers)
    rate = winrate_basis_points(battle["wins"], battle["losses"])
    summary = (
        f"STATS units={len(units)} active={active} "
        f"wins={battle['wins']} losses={battle['losses']} "
        f"winrate_bp={rate} total_score={battle['total_score']} "
        f"best_score={battle['best_score']}"
    )
    power = (
        f"POWER mean={mean} median={median} p90={p90} "
        f"min={low} max={high} outliers={outliers}"
    )
    return [summary, power]
