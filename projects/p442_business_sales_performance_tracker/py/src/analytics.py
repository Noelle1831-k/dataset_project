"""Integer aggregates, median, regional leaders, and outlier counting."""

import parser
import query


def median_cents(amounts):
    """Lower-median convention for even counts: floor((a+b)/2)."""
    ordered = sorted(amounts)
    n = len(ordered)
    if n == 0:
        return 0
    mid = n // 2
    if n % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def top_region(region_totals):
    """Largest regional revenue, ties resolved by ascending region name."""
    if len(region_totals) == 0:
        return "-"
    names = list(region_totals.keys())
    names.sort(key=lambda name: (-region_totals[name], name))
    return names[0]


def outlier_count(amounts, mean):
    """Sales strictly above twice the integer mean."""
    if mean <= 0:
        return 0
    limit = mean * 2
    hits = 0
    for amount in amounts:
        if amount > limit:
            hits += 1
    return hits


def run_stats(ledger, tokens):
    """STATS <month|0>."""
    if parser.arity(tokens) != 1:
        return "ERR SYNTAX"
    code, month = parser.check_month(tokens[1], True)
    if code != "OK":
        return code
    rows = query.select_rows(ledger, "ALL", month, "ALL")
    count = len(rows)
    total = 0
    units = 0
    amounts = []
    region_totals = {}
    for rec in rows:
        total += rec["amount"]
        units += rec["units"]
        amounts.append(rec["amount"])
        region = rec["region"]
        if region not in region_totals:
            region_totals[region] = 0
        region_totals[region] += rec["amount"]
    if count == 0:
        return ("STATS count=0 total=0 units=0 mean=0 median=0 max=0 "
                "min=0 regions=0 top=- outliers=0")
    mean = total // count
    ordered = sorted(amounts)
    med = median_cents(amounts)
    high = ordered[-1]
    low = ordered[0]
    outliers = outlier_count(amounts, mean)
    leader = top_region(region_totals)
    return ("STATS count=%d total=%d units=%d mean=%d median=%d max=%d "
            "min=%d regions=%d top=%s outliers=%d") % (
        count, total, units, mean, med, high, low,
        len(region_totals), leader, outliers)
