"""Integer statistics and canonical output rendering."""

from domain import OUTLIER_BAND


def nearest_rank(values, percentile):
    """Select a nearest-rank percentile from ascending values."""
    if not values:
        return 0
    rank = (percentile * len(values) + 99) // 100
    if rank < 1:
        rank = 1
    if rank > len(values):
        rank = len(values)
    return values[rank - 1]


def compute_stats(elements):
    """Return an integer-only statistical rollup."""
    if not elements:
        return {
            "COUNT": 0, "TOTAL_WEIGHT": 0, "MEAN": 0, "MEDIAN": 0,
            "P90": 0, "P95": 0, "MAX": 0, "MIN": 0, "SPREAD": 0,
            "OUTLIERS": 0,
        }
    values = sorted(element.weight for element in elements)
    total = sum(values)
    count = len(values)
    mean = total // count
    middle = count // 2
    if count % 2:
        median = values[middle]
    else:
        median = (values[middle - 1] + values[middle]) // 2
    outliers = sum(1 for value in values if abs(value - mean) > OUTLIER_BAND)
    return {
        "COUNT": count,
        "TOTAL_WEIGHT": total,
        "MEAN": mean,
        "MEDIAN": median,
        "P90": nearest_rank(values, 90),
        "P95": nearest_rank(values, 95),
        "MAX": values[-1],
        "MIN": values[0],
        "SPREAD": values[-1] - values[0],
        "OUTLIERS": outliers,
    }


def render_stats(stats):
    """Render the stable key/value statistics block."""
    order = ("COUNT", "TOTAL_WEIGHT", "MEAN", "MEDIAN", "P90", "P95",
             "MAX", "MIN", "SPREAD", "OUTLIERS")
    return [key + " " + str(stats[key]) for key in order]


def render_elements(elements):
    """Render filter results as canonical space-separated asset rows."""
    if not elements:
        return ["EMPTY"]
    lines = []
    for element in elements:
        lines.append(
            element.ident + " " + element.kind + " " + element.tag + " "
            + str(element.weight) + " " + element.name
        )
    return lines


def render_leaderboard(elements):
    """Render ranked assets with one-based positions."""
    if not elements:
        return ["EMPTY"]
    lines = []
    for index, element in enumerate(elements, start=1):
        lines.append(
            str(index) + " " + element.ident + " " + str(element.weight)
            + " " + element.name
        )
    return lines
