"""Integer statistics and canonical output formatting."""

from domain import canonical_row


def compute_report(entries):
    """Compute count/total/mean/median/p90/max/min using floor arithmetic."""
    values = sorted(activity.minutes for activity in entries)
    count = len(values)
    if count == 0:
        return {"count": 0, "total": 0, "mean": 0, "median": 0,
                "p90": 0, "maximum": 0, "minimum": 0}
    total = sum(values)
    mean = total // count
    middle = count // 2
    if count % 2 == 0:
        median = (values[middle - 1] + values[middle]) // 2
    else:
        median = values[middle]
    p90_index = (9 * count - 1) // 10
    return {"count": count, "total": total, "mean": mean, "median": median,
            "p90": values[p90_index], "maximum": values[-1], "minimum": values[0]}


def render_report(stats):
    """Format one report summary line."""
    return ("REPORT %d %d %d %d %d %d %d" %
            (stats["count"], stats["total"], stats["mean"], stats["median"],
             stats["p90"], stats["maximum"], stats["minimum"]))


def render_query(matched, rows):
    """Format query result count and entity rows."""
    lines = [f"RESULT {matched}"]
    for activity in rows:
        lines.append(canonical_row(activity))
    return lines


def render_board(all_groups, selected):
    """Format leaderboard metadata followed by category rows."""
    lines = [f"BOARD {len(selected)} {len(all_groups)}"]
    for category, total, count in selected:
        lines.append(f"CAT {category} {total} {count}")
    return lines
