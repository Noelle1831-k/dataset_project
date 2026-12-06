"""Aggregate statistics with integer-only arithmetic."""

from store import is_ready


def median_of(values):
    ordered = sorted(values)
    count = len(ordered)
    if count == 0:
        return 0
    mid = count // 2
    if count % 2 == 1:
        return ordered[mid]
    return (ordered[mid - 1] + ordered[mid]) // 2


def extremes(values):
    if not values:
        return (0, 0)
    low = values[0]
    high = values[0]
    for value in values[1:]:
        if value < low:
            low = value
        else:
            if value > high:
                high = value
    return (high, low)


def best_cell(state):
    best = 0
    for value in state.cells:
        if value > best:
            best = value
    return best


def total_of(values):
    total = 0
    for value in values:
        total += value
    return total


def stats_line(state):
    scores = []
    for player in state.players.values():
        scores.append(player["score"])
    count = len(scores)
    total = total_of(scores)
    mean = total // count if count > 0 else 0
    median = median_of(scores)
    high, low = extremes(scores)
    parts = [
        "STATS", str(state.n), str(count), str(state.tick), str(total),
        str(mean), str(median), str(high), str(low), str(state.consumed),
        str(best_cell(state)),
    ]
    return " ".join(parts)


def cmd_stats(state, tokens):
    if len(tokens) != 1:
        return ["ERR SYNTAX"]
    if not is_ready(state):
        return ["ERR NOBOARD"]
    return [stats_line(state)]
