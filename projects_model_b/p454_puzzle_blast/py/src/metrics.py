"""Integer statistical rollups and canonical report formatting."""

from domain import level_for


def integer_mean(values):
    """Compute a floor mean without any floating-point operation."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def integer_median(values):
    """Return the middle value, using a floored average for even counts."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def leading_color(state):
    """Choose the most-cleared color, breaking ties by color id."""
    best_color = 1
    best_cleared = state.cleared.get(1, 0)
    for color in range(2, state.colors + 1):
        amount = state.cleared.get(color, 0)
        if amount > best_cleared:
            best_color, best_cleared = color, amount
    return best_color, best_cleared


def build_report(state):
    """Assemble the REPORT record from stable integer summaries."""
    gains = state.gains
    best = max(gains) if gains else 0
    top_color, top_cleared = leading_color(state)
    return (
        "REPORT score={} moves={} level={} total={} max_cascade={} "
        "avg={} median={} best={} top_color={} top_cleared={}".format(
            state.score, state.moves, level_for(state.score),
            state.total_cleared, state.max_cascade, integer_mean(gains),
            integer_median(gains), best, top_color, top_cleared,
        )
    )
