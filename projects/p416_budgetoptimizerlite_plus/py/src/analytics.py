"""Integer only aggregate statistics and the REPORT formatter."""

import ranking


def totals(store):
    """Return income, expense, row count and the list of expense amounts."""
    income = 0
    expense = 0
    rows = 0
    amounts = []
    for ent in store.items.values():
        rows += 1
        if ent.kind == "inc":
            income += ent.amount
        else:
            expense += ent.amount
            amounts.append(ent.amount)
    return income, expense, rows, amounts


def lower_median(amounts):
    if len(amounts) == 0:
        return 0
    ordered = sorted(amounts)
    return ordered[(len(ordered) - 1) // 2]


def overspent(store):
    """Count categories whose expense total exceeds a positive limit."""
    spend = ranking.collect_spend(store)
    count = 0
    for cat in spend:
        limit = store.limit_of(cat)
        if limit > 0 and spend[cat] > limit:
            count += 1
    return count


def report_lines(store):
    income, expense, rows, amounts = totals(store)
    spent = ranking.collect_spend(store)
    avg = expense // len(amounts) if amounts else 0
    lines = []
    lines.append("INC %d" % income)
    lines.append("EXP %d" % expense)
    lines.append("NET %d" % (income - expense))
    lines.append("CNT %d" % rows)
    lines.append("AVG %d" % avg)
    lines.append("MED %d" % lower_median(amounts))
    lines.append("MAX %d" % (max(amounts) if amounts else 0))
    lines.append("MIN %d" % (min(amounts) if amounts else 0))
    lines.append("CATS %d" % len(spent))
    lines.append("OVER %d" % overspent(store))
    return lines
