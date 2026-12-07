"""Statistical rollups and fixed-width line formatters."""

import domain


def median(values):
    """Floor median of a non-negative integer list."""
    count = len(values)
    if count == 0:
        return 0
    ordered = sorted(values)
    if count % 2 == 1:
        return ordered[count // 2]
    left = ordered[count // 2 - 1]
    right = ordered[count // 2]
    return (left + right) // 2


def percentile90(values):
    """Nearest-rank 90th percentile with a floored index."""
    count = len(values)
    if count == 0:
        return 0
    ordered = sorted(values)
    index = (count - 1) * 90 // 100
    return ordered[index]


def summarize(entries, label):
    """Build the integer-only report summary for a selected entry set."""
    income = 0
    expense = 0
    expenses = []
    for entry in entries:
        if entry["kind"] == "income":
            income += entry["amt"]
        else:
            expense += entry["amt"]
            expenses.append(entry["amt"])
    net = income - expense
    average = expense // len(expenses) if expenses else 0
    return {
        "label": label,
        "count": len(entries),
        "income": income,
        "expense": expense,
        "net": net,
        "savings_bp": domain.signed_bp(net, income),
        "avg": average,
        "median": median(expenses),
        "p90": percentile90(expenses),
    }


def format_report(summary):
    """Render the canonical single-line REPORT record."""
    return (
        f"REPORT period={summary['label']} entries={summary['count']} "
        f"income={summary['income']} expense={summary['expense']} net={summary['net']} "
        f"savings_bp={summary['savings_bp']} avg_expense={summary['avg']} "
        f"median_expense={summary['median']} p90_expense={summary['p90']}"
    )


def format_leaderboard(metric, rows, unit):
    """Render a LEADERBOARD header plus ranked rows."""
    lines = [f"LEADERBOARD metric={metric} count={len(rows)}"]
    rank = 1
    for row in rows:
        lines.append(f"{rank}. {row['key']} {row['value']} {unit}")
        rank += 1
    return lines
