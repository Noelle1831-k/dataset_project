def expense_rows(entries):
    """Select expense entries only, preserving ledger order."""
    picked = []
    for item in entries:
        if item.kind == "exp":
            picked.append(item)
    return picked


def rank_expenses(entries):
    """Sort expenses by amount descending, id ascending for ties."""
    rows = expense_rows(entries)
    rows.sort(key=lambda item: (-item.amount, item.eid))
    return rows


def top_k(entries, k):
    """Render the TOP block for the k largest expenses."""
    rows = rank_expenses(entries)
    lines = []
    used = 0
    index = 0
    while index < len(rows) and used < k:
        item = rows[index]
        used += 1
        lines.append("T %d %d %s %d" % (used, item.eid, item.category, item.amount))
        index += 1
    lines.append("END %d" % used)
    return lines


def best_category(entries):
    """Highest expense total per category; ties break on smaller name."""
    totals = {}
    for item in entries:
        if item.kind != "exp":
            continue
        if item.category not in totals:
            totals[item.category] = 0
        totals[item.category] += item.amount
    best = None
    best_sum = 0
    for name in sorted(totals.keys()):
        value = totals[name]
        if best is None or value > best_sum:
            best = name
            best_sum = value
    if best is None:
        return ("-", 0)
    return (best, best_sum)
