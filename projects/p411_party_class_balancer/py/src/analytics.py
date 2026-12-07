"""Aggregate party-roster statistics and report formatting."""

from ranking import rating
from store import role_counts


def collect_totals(items):
    power = 0
    cost = 0
    synergy = 0
    for rec in items:
        power += rec.power
        cost += rec.cost
        synergy += rec.synergy
    return power, cost, synergy


def average_power(items, total):
    if not items:
        return 0
    return total // len(items)


def stats_line(store):
    items = store.ordered()
    counts = role_counts(items)
    total_power, total_cost, total_synergy = collect_totals(items)
    average = average_power(items, total_power)
    top = min(items, key=lambda rec: (-rating(rec), rec.id)) if items else None
    return "STATS classes={} roles=TANK:{} HEAL:{} DPS:{} SUPPORT:{} power={} cost={} synergy={} avg_power={} top={}".format(
        len(items), counts["TANK"], counts["HEAL"], counts["DPS"], counts["SUPPORT"],
        total_power, total_cost, total_synergy, average, top.id if top else "NONE")
