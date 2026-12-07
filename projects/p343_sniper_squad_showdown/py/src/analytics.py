"""Aggregate statistics over the squad and the eliminated targets."""

import ranking
import store


def median_of(values):
    """Integer median; even counts average the two middle entries."""
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    size = len(ordered)
    mid = size // 2
    if size % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def maxi_of(values):
    """Largest value or zero when the list is empty."""
    if len(values) == 0:
        return 0
    best = values[0]
    for v in values:
        if v > best:
            best = v
    return best


def collapse(state):
    """Compute the shot and value aggregates in one pass."""
    shots = 0
    kills = 0
    misses = 0
    total_score = 0
    for s in state["snipers"]:
        kills += s["kills"]
        misses += s["misses"]
        total_score += s["score"]
    shots = kills + misses
    accuracy = 0
    if shots > 0:
        accuracy = kills * 10000 // shots
    values = []
    for t in state["targets"]:
        if t["state"] == "ELIMINATED":
            values.append(t["value"])
    value_sum = 0
    for v in values:
        value_sum += v
    mean = 0
    if len(values) > 0:
        mean = value_sum // len(values)
    return {
        "shots": shots,
        "kills": kills,
        "misses": misses,
        "accuracy": accuracy,
        "score": total_score,
        "value": value_sum,
        "mean": mean,
        "median": median_of(values),
        "best": maxi_of(values),
    }


def query_stats(state):
    """Four line STATS report."""
    agg = collapse(state)
    top = ranking.leader(state)
    return [
        "STATS shots %d kills %d misses %d accuracy %d" % (
            agg["shots"], agg["kills"], agg["misses"], agg["accuracy"]),
        "STATS score %d value %d" % (agg["score"], agg["value"]),
        "STATS mean %d median %d best %d" % (agg["mean"], agg["median"], agg["best"]),
        "STATS alert %d status %s top %s" % (state["alert"], state["status"], top),
    ]
