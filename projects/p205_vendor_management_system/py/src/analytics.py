"""Aggregate portfolio statistics and deterministic output formatting."""

from parser import TIERS
from query import alert_count


def total_spend(store):
    total = 0
    for vid in store.all_ids():
        total += store.get(vid)["spend"]
    return total


def total_score(store):
    total = 0
    for vid in store.all_ids():
        total += store.get(vid)["score"]
    return total


def median_score(store):
    scores = []
    for vid in store.all_ids():
        scores.append(store.get(vid)["score"])
    scores.sort()
    if len(scores) == 0:
        return 0
    return scores[(len(scores) - 1) // 2]


def format_row(vendor):
    text = "%d %s %s %d %d" % (vendor["id"], vendor["name"], vendor["tier"],
                               vendor["score"], vendor["spend"])
    return text


def format_rows(rows):
    lines = []
    for vendor in rows:
        lines.append(format_row(vendor))
    return lines


def tier_totals(store):
    totals = []
    for tier in TIERS:
        totals.append(store.tier_count(tier))
    return totals


def report_lines(store):
    count = store.count()
    spend = total_spend(store)
    if count == 0:
        average = 0
    else:
        average = total_score(store) // count
    median = median_score(store)
    alerts = alert_count(store)
    tiers = tier_totals(store)
    lines = []
    lines.append("REPORT %d %d %d %d %d" % (count, spend, average, median, alerts))
    lines.append("TIERS %d %d %d" % (tiers[0], tiers[1], tiers[2]))
    return lines
