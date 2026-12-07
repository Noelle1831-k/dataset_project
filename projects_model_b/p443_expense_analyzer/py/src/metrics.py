"""Integer statistical rollups and canonical output formatters."""

from domain import Status


def format_report(rows):
    """Render joined category rows in ascending name order."""
    lines = []
    for row in rows:
        lines.append(
            "REPORT category=%s spend=%d limit=%d remaining=%d status=%s"
            % (row.category, row.spend, row.limit, row.remaining, row.status)
        )
    return lines


def summary_line(rows):
    """Aggregate budget outcome counters across report rows."""
    over = 0
    under = 0
    exact = 0
    unbudgeted = 0
    total_spend = 0
    total_limit = 0
    for row in rows:
        total_spend += row.spend
        if row.limit >= 0:
            total_limit += row.limit
        if row.status == Status.OVER:
            over += 1
        elif row.status == Status.UNDER:
            under += 1
        elif row.status == Status.EXACT:
            exact += 1
        else:
            unbudgeted += 1
    return (
        "SUMMARY categories=%d total_spend=%d total_limit=%d "
        "over=%d under=%d exact=%d unbudgeted=%d"
        % (len(rows), total_spend, total_limit, over, under, exact, unbudgeted)
    )


def _median(values):
    size = len(values)
    if size == 0:
        return 0
    middle = size // 2
    if size % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def _p90(values):
    size = len(values)
    if size == 0:
        return 0
    rank = ((90 * size + 99) // 100) - 1
    return values[rank]


def stats_line(values):
    """Render floor-mean, median and nearest-rank p90 for sorted values."""
    size = len(values)
    total = 0
    for value in values:
        total += value
    mean = total // size if size > 0 else 0
    return "STATS count=%d mean=%d median=%d p90=%d" % (
        size, mean, _median(values), _p90(values)
    )


def format_leaderboard(selected, overall_total):
    """Render ranked expenses plus a basis-point share summary."""
    lines = []
    total = 0
    position = 1
    for expense in selected:
        total += expense.amount
        lines.append(
            "RANK pos=%d id=%s category=%s amount=%d"
            % (position, expense.ident, expense.category, expense.amount)
        )
        position += 1
    share_bp = total * 10000 // overall_total if overall_total > 0 else 0
    lines.append(
        "LEADERBOARD count=%d amount=%d share_bp=%d"
        % (len(selected), total, share_bp)
    )
    return lines
