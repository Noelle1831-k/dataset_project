"""NotebookMind metric rollups and canonical output formatters."""
from domain import OUTLIER_BAND
def percentile(values, num):
    """Nearest-rank element at `num` tenths of a pre-sorted value list."""
    count = len(values)
    if count == 0:
        return 0
    index = (num * count + 9) // 10 - 1
    if index < 0:
        index = 0
    if index >= count:
        index = count - 1
    return values[index]


def median(values):
    """Integer median; even counts average the two centre values downward."""
    count = len(values)
    if count == 0:
        return 0
    middle = count // 2
    if count % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def mean_bps(total, count):
    """Floor mean expressed in basis points (10000 == one weight unit)."""
    if count <= 0:
        return 0
    return (total * 10000) // count


def rollup(values):
    """Summarise a weight sample: count, sum, mean, median, p90, spread, outliers."""
    ordered = sorted(values)
    total = sum(ordered)
    count = len(ordered)
    mean_units = total // count if count else 0
    outliers = 0
    for value in ordered:
        distance = value - mean_units
        if distance < 0:
            distance = -distance
        if distance > OUTLIER_BAND:
            outliers += 1
    spread = ordered[-1] - ordered[0] if count else 0
    return {
        "count": count,
        "sum": total,
        "mean_bps": mean_bps(total, count),
        "median": median(ordered),
        "p90": percentile(ordered, 9),
        "spread": spread,
        "outliers": outliers,
    }


def format_find(nb_id, total, matched, rows):
    """Render the FIND header plus its ranked IDX rows."""
    lines = ["FIND nb=%s total=%d matched=%d shown=%d" % (nb_id, total, matched, len(rows))]
    for position, idea in enumerate(rows, 1):
        lines.append("IDX %d id=%s weight=%d label=%s color=%s tool=%s page=%s"
                     % (position, idea.idea_id, idea.weight, idea.label,
                        idea.color, idea.tool, idea.page_id))
    return lines


def format_board(nb_id, pages, summary, limit):
    """Render the BOARD rollup header and the top-K page ladder."""
    lines = ["BOARD nb=%s pages=%d ideas=%d sum=%d mean_bps=%d median=%d p90=%d spread=%d outliers=%d"
             % (nb_id, len(pages), summary["count"], summary["sum"], summary["mean_bps"],
                summary["median"], summary["p90"], summary["spread"], summary["outliers"])]
    for position, row in enumerate(pages[:limit], 1):
        lines.append("PAGE %d id=%s score=%d ideas=%d mean_bps=%d order=%d"
                     % (position, row["page_id"], row["score"], row["count"],
                        mean_bps(row["score"], row["count"]), row["order"]))
    return lines


