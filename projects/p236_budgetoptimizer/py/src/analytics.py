"""Aggregations, exact percentage rendering, and report blocks."""

from parser import ERR_DOMAIN, ERR_SYNTAX, to_cents
import ranking


def aggregate(expenses, key_fn):
    """Sum cents per key, preserving insertion order for ties."""
    totals = {}
    for entry in expenses:
        key = key_fn(entry)
        if key not in totals:
            totals[key] = 0
        totals[key] += entry.cents
    return totals


def pct(part, whole):
    """Exact percent rounded half away from zero, two decimals."""
    if whole == 0:
        return "0.00"
    scale = whole if whole > 0 else -whole
    num = abs(part) * 100 * 100
    twice = 2 * scale
    q = (2 * num + scale) // twice
    return "%d.%02d" % (q // 100, q % 100)


def fmt2(value):
    """Render a float with exactly two decimals and no negative zero."""
    if abs(value) < 1e-9:
        value = 0.0
    if value < 0:
        return "-%.2f" % -value
    return "%.2f" % value


def report(state):
    """Category goal rows followed by the balance summary."""
    spans = aggregate(state.expenses(), lambda entry: entry.cat)
    keys = sorted(spans.keys(), key=lambda cat: (-spans[cat], cat))
    out = []
    for cat in keys:
        spent = spans[cat]
        goal = state.goals.get(cat, 0)
        if goal > 0:
            ratio = pct(spent, goal)
            if spent > goal:
                status = "OVER"
            elif spent == goal:
                status = "MET"
            else:
                status = "UNDER"
        else:
            ratio = "-"
            status = "NONE"
        out.append("R %s %d %d %s %s" % (cat, spent, goal, ratio, status))
    inc = state.income_total()
    spent = state.expense_total()
    bal = inc - spent
    out.append("BAL %d %d %d %s" % (inc, spent, bal, pct(bal, inc)))
    return "\n".join(out)


def suggest(state, toks):
    """Rank categories by spend and report their share of total."""
    n = to_cents(toks[1])
    if n is None:
        return ERR_SYNTAX
    if n <= 0:
        return ERR_DOMAIN
    spans = aggregate(state.expenses(), lambda entry: entry.cat)
    total = 0
    for spent in spans.values():
        total += spent
    items = ranking.top_categories(spans, n)
    out = ["SUG %d" % len(items)]
    for cat, spent in items:
        out.append("%s %d %s" % (cat, spent, pct(spent, total)))
    return "\n".join(out)


def stats(state):
    """Single-line global counters plus min/max/mean amounts."""
    allrows = list(state.entries.values())
    total = 0
    minimum = 0
    maximum = 0
    if allrows:
        minimum = min(entry.cents for entry in allrows)
        maximum = max(entry.cents for entry in allrows)
        for entry in allrows:
            total += entry.cents
    avg = 0.0 if not allrows else total / float(len(allrows))
    cats = len(set(entry.cat for entry in state.expenses()))
    return "STATS inc=%d exp=%d cats=%d goals=%d ledger=%d max=%d min=%d avg=%s" % (
        len(state.incomes()), len(state.expenses()), cats, len(state.goals),
        len(state.ledger), maximum, minimum, fmt2(avg))
