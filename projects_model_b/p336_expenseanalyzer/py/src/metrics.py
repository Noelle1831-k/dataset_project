"""Integer statistical rollups and canonical output formatting."""

import domain
import search


def render_record(item):
    """Format one inspected record."""
    return ["RECORD %s %s %d %d" % (item.record_id, item.category, item.amount, item.essential)]


def calculate(records, budget):
    """Build a deterministic integer summary of the current ledger."""
    total = 0
    essential = 0
    optional = 0
    amounts = []
    for item in records:
        total += item.amount
        amounts.append(item.amount)
        if item.essential == domain.ESSENTIAL:
            essential += 1
        else:
            optional += 1
    count = len(records)
    mean = total // count if count > 0 else 0
    amounts.sort()
    if count == 0:
        median = 0
    elif count % 2 == 1:
        median = amounts[count // 2]
    else:
        median = (amounts[count // 2 - 1] + amounts[count // 2]) // 2
    over = 1 if budget > 0 and total > budget else 0
    return {
        "count": count,
        "total": total,
        "mean": mean,
        "median": median,
        "essential": essential,
        "optional": optional,
        "over": over,
        "budget": budget,
        "status": domain.budget_status(total, budget),
    }


def render_report(summary):
    """Format the fixed-order REPORT key/value line."""
    line = (
        "REPORT count=%d total=%d mean=%d median=%d essential=%d optional=%d "
        "over=%d budget=%d status=%s"
    ) % (
        summary["count"],
        summary["total"],
        summary["mean"],
        summary["median"],
        summary["essential"],
        summary["optional"],
        summary["over"],
        summary["budget"],
        summary["status"],
    )
    return [line]


def render_filter(rows):
    """Format the FILTER block, including its terminating END marker."""
    lines = ["COUNT %d" % search.total_count(rows)]
    for item in rows:
        lines.append("ITEM %s %s %d %d" % (item.record_id, item.category, item.amount, item.essential))
    lines.append("END")
    return lines


def render_leaderboard(rows):
    """Format ranked categories with one-based ranks and an END marker."""
    lines = ["COUNT %d" % len(rows)]
    for index, row in enumerate(rows):
        lines.append("RANK %d %s %d %d" % (index + 1, row[0], row[1], row[2]))
    lines.append("END")
    return lines
