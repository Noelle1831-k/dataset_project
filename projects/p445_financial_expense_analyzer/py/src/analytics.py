"""Aggregate analytics: budget report, percentile-free integer stats."""

import ranking


def report(store):
    cats = store.known_categories()
    lines = ["REPORT %d" % len(cats)]
    total_spent = 0
    total_limit = 0
    over_count = 0
    for cat in cats:
        spent, _seen = store.category_total(cat)
        total_spent += spent
        limit = store.get_budget(cat)
        if limit is None:
            lines.append("REPORT %s %d - - - NONE" % (cat, spent))
            continue
        total_limit += limit
        remaining = limit - spent
        pct = 0
        if limit > 0:
            pct = (spent * 10000) // limit
        if spent > limit:
            state = "OVER"
            over_count += 1
        elif spent < limit:
            state = "UNDER"
        else:
            state = "OK"
        lines.append("REPORT %s %d %d %d %d %s" % (cat, spent, limit, remaining, pct, state))
    lines.append("TOTAL %d %d %d" % (total_spent, total_limit, over_count))
    return lines


def stats(store):
    values = ranking.rank_amounts([exp.amount for exp in store.all_items()])
    count = len(values)
    total = 0
    for value in values:
        total += value
    mean = 0
    median = 0
    if count > 0:
        mean = total // count
        median = values[(count - 1) // 2]
    over_count = 0
    for cat in store.budgets:
        limit = store.get_budget(cat)
        spent, _seen = store.category_total(cat)
        if spent > limit:
            over_count += 1
    maximum = values[-1] if count > 0 else 0
    minimum = values[0] if count > 0 else 0
    line = "STATS count=%d total=%d mean=%d median=%d max=%d min=%d over=%d cats=%d" % (
        count, total, mean, median, maximum, minimum, over_count, len(store.categories))
    return [line]
