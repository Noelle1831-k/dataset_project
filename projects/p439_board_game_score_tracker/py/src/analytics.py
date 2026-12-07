"""Integer-only aggregate statistics and compact report formatting."""

import ranking
import store


def trunc_div(numerator, denominator):
    """Divide toward zero without relying on floating-point arithmetic."""
    if denominator == 0:
        return 0
    magnitude = abs(numerator) // denominator
    if numerator < 0:
        return -magnitude
    return magnitude


def lower_median(values):
    """Return the lower median, which is always an exact integer."""
    ordered = sorted(values)
    if not ordered:
        return 0
    return ordered[(len(ordered) - 1) // 2]


def stats_line(state):
    """Summarise the session with totals, mean, median, leader, and rule."""
    totals = []
    for player in state.players:
        totals.append(player.total)
    total = store.total_score(state)
    mean = trunc_div(total, state.turn)
    median = lower_median(totals)
    high = max(totals)
    lead = ranking.leader_index(state)
    leader = state.players[lead].name
    rule = "ON" if state.rule_enabled else "OFF"
    threshold = state.threshold if state.rule_enabled else 0
    bonus = state.bonus if state.rule_enabled else 0
    return (
        f"OK STATS players={len(state.players)} turns={state.turn} "
        f"total={total} mean={mean} median={median} high={high} "
        f"leader={leader} rule={rule} threshold={threshold} bonus={bonus}"
    )
