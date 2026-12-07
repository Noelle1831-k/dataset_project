"""Aggregate counters and integer-only report metrics."""


def completed_actions(state):
    total = 0
    for record in state["records"]:
        total += record["actions"]
    return total


def mean_actions(state):
    count = len(state["records"])
    if count == 0:
        return 0
    return completed_actions(state) // count


def best_actions(state):
    if not state["records"]:
        return 0
    best = state["records"][0]["actions"]
    for record in state["records"]:
        if record["actions"] < best:
            best = record["actions"]
    return best


def stats_line(state):
    stats = state["stats"]
    return ("STATS runs=%d escaped=%d moves=%d slides=%d undos=%d failed=%d "
            "records=%d avg_actions=%d best_actions=%d" % (
                stats["runs"], stats["escaped"], stats["moves"], stats["slides"],
                stats["undos"], stats["failed"], len(state["records"]),
                mean_actions(state), best_actions(state)))
