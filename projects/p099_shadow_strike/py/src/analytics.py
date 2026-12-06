"""Aggregate mission statistics and report formatting."""


def active_targets(state):
    """Collect targets that have not been eliminated."""
    return [target for target in state.targets.values() if target.status == 0]


def stats_line(state):
    """Build the single-line aggregate report."""
    active = active_targets(state)
    down = len(state.targets) - len(active)
    total_value = 0
    total_difficulty = 0
    for target in active:
        total_value += target.value
        total_difficulty += target.difficulty
    if len(active) == 0:
        mean_difficulty = 0
    else:
        mean_difficulty = total_difficulty // len(active)
    return (
        "S targets=" + str(len(state.targets)) +
        " active=" + str(len(active)) +
        " down=" + str(down) +
        " value=" + str(total_value) +
        " score=" + str(state.score) +
        " alert=" + str(state.alert) +
        " avgdiff=" + str(mean_difficulty) +
        " turns=" + str(state.turn) +
        " combo=" + str(state.combo)
    )
