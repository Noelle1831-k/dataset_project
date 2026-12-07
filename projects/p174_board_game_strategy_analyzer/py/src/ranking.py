"""Deterministic multi-key ordering, scoring and median helpers."""


def winrate_bp(strat):
    if strat.games <= 0:
        return 0
    return strat.wins * 10000 // strat.games


def score_of(strat):
    base = winrate_bp(strat)
    base += strat.power // 100
    base += strat.turns // 50
    return base


def order_rows(rows):
    ordered = sorted(rows, key=lambda s: (-s.power, s.sid))
    return ordered


def stable_id_order(rows):
    result = []
    for strat in sorted(rows, key=lambda s: s.sid):
        result.append(strat)
    return result


def median_power(values):
    if not values:
        return 0
    ordered = sorted(values)
    n = len(ordered)
    mid = n // 2
    if n % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def spread(values):
    if not values:
        return 0, 0
    return max(values), min(values)
