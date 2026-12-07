"""Aggregate mission statistics and integer-only report formatting."""

from ranking import best_active
from store import active_count, active_value, neutralized_count, value_total


def median_distance(targets):
    """Return the lower integer median, or zero when there are no targets."""
    if not targets:
        return 0
    ordered = sorted(target["distance"] for target in targets)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def command_stats(args, state, snapshots):
    """Render two deterministic report lines from current mission state."""
    if len(args) != 0:
        return ["ERR ARGS"]
    targets = state["targets"]
    total = len(targets)
    sum_priority = 0
    sum_distance = 0
    for target in targets:
        sum_priority += target["priority"]
        sum_distance += target["distance"]
    priority_mean = sum_priority // total if total > 0 else 0
    distance_mean = sum_distance // total if total > 0 else 0
    best = best_active(state)
    best_id = best["id"] if best is not None else "-"
    summary = ("STATS total=%d active=%d neutralized=%d shots=%d hits=%d "
               "ammo=%d alert=%d score=%d failed=%d" %
               (total, active_count(state), neutralized_count(state),
                state["shots"], state["hits"], state["ammo"],
                state["alert"], state["score"], state["failed"]))
    aggregate = ("AGG value_total=%d active_value=%d priority_mean=%d "
                 "distance_mean=%d median_distance=%d top=%s" %
                 (value_total(state), active_value(state), priority_mean,
                  distance_mean, median_distance(targets), best_id))
    return [summary, aggregate]
