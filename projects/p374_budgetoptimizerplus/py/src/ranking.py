"""Deterministic category aggregation and top-K ranking."""

from parser import is_digits, parse_int

def category_totals(state):
    """Aggregate spend and counts per category, ordered by total desc then name."""
    totals = {}
    counts = {}
    for expense in state.expenses.values():
        if expense.category in totals:
            totals[expense.category] += expense.amount
            counts[expense.category] += 1
        else:
            totals[expense.category] = expense.amount
            counts[expense.category] = 1
    rows = []
    for category in totals:
        rows.append((category, totals[category], counts[category]))
    rows.sort(key=lambda row: (-row[1], row[0]))
    return rows

def report_rank(state, args):
    """Render the top-K category leaderboard with stable tie-breaking."""
    if len(args) != 1:
        return ["ERR ARGS"]
    if not is_digits(args[0]):
        return ["ERR ARG"]
    limit = parse_int(args[0], 1000)
    if limit is None or limit == 0:
        return ["ERR RANGE"]
    rows = category_totals(state)
    shown = len(rows) if len(rows) < limit else limit
    lines = []
    position = 0
    while position < shown:
        row = rows[position]
        lines.append("R " + str(position + 1) + " " + row[0] + " "
                     + str(row[1]) + " " + str(row[2]))
        position += 1
    lines.append("END " + str(shown))
    return lines
