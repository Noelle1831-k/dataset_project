"""Deterministic report rollups and canonical metric formatting."""

import domain


def median_value(values):
    """Integer median; even counts use a floor of the two middle values."""
    count = len(values)
    if count == 0:
        return 0
    middle = count // 2
    if count % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def nearest_rank(values, tenths):
    """Return a nearest-rank percentile using a 1-based rank formula."""
    if not values:
        return 0
    rank = (tenths * len(values) + 9) // 10
    return values[rank - 1]


def category_totals(rows):
    """Aggregate spend and counts by category."""
    totals = {}
    for row in rows:
        amount, count = totals.get(row.category, (0, 0))
        totals[row.category] = (amount + row.amount, count + 1)
    return totals


def report_lines(registry, period):
    """Build the complete, order-stable REPORT block."""
    rows = registry.period_rows(period)
    values = sorted(row.amount for row in rows)
    total = sum(values)
    essential = sum(row.amount for row in rows if row.essential == 1)
    limit = registry.budget_for(period)
    lines = ["REPORT {}".format(period), "TOTAL {}".format(total), "COUNT {}".format(len(rows))]
    lines.append("ESSENTIAL {}".format(essential))
    lines.append("BUDGET {}".format("NONE" if limit is None else limit))
    utilization = domain.utilization_bps(total, limit)
    lines.append("UTIL_BPS {}".format("NONE" if utilization is None else utilization))
    variance = None if limit is None else limit - total
    lines.append("VARIANCE {}".format("NONE" if variance is None else variance))
    lines.append("STATUS {}".format(domain.budget_status(total, limit)))
    lines.append("MEDIAN {}".format(median_value(values)))
    lines.append("P90 {}".format(nearest_rank(values, 9)))
    overage = 0 if limit is None else max(0, total - limit)
    lines.append("OVERAGE {}".format(overage))
    totals = category_totals(rows)
    top = None
    for name in sorted(totals):
        if top is None or totals[name][0] > totals[top][0]:
            top = name
    lines.append("TOP NONE" if top is None else "TOP {} {}".format(top, totals[top][0]))
    for name in sorted(totals):
        lines.append("CAT {} {} {}".format(name, totals[name][0], totals[name][1]))
    return lines
