"""Statistical rollups and canonical report line formatting."""
from search import ranking


def mean_floor(total, count):
    """Non-negative integer mean without floating-point rounding."""
    return 0 if count == 0 else total // count


def median_lower(values):
    """Median with exact integer midpoint for even-sized samples."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def summary_line(units):
    """Build the aggregate SUMMARY row for the selected roster."""
    total = len(units)
    active = sum(1 for unit in units if unit.status == "ACTIVE")
    hp_total = sum(unit.hp for unit in units)
    atk_total = sum(unit.atk for unit in units)
    return "SUMMARY count=%d active=%d kia=%d hp_total=%d atk_mean=%d hp_median=%d" % (
        total, active, total - active, hp_total, mean_floor(atk_total, total),
        median_lower([unit.hp for unit in units]))


def report_lines(units, top):
    """Render summary followed by the deterministic score leaderboard."""
    lines = [summary_line(units)]
    for index, unit in enumerate(ranking(units, top), 1):
        lines.append("RANK rank=%d id=%s score=%d hp=%d atk=%d role=%s" % (
            index, unit.eid, unit.score(), unit.hp, unit.atk, unit.role))
    return lines
