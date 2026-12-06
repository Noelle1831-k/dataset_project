"""Priority ranking with deterministic multi-key tie breaking."""


def priority(target):
    """Compute an integer value-per-resistance priority."""
    return target.value * 1000 // (target.difficulty + 10)


def ranking_key(target):
    """Descending priority and value, then ascending identifier."""
    return (-priority(target), -target.value, target.tid)


def ranked_active(state):
    """Produce the complete deterministic ordering of live targets."""
    ordered = []
    for target in state.targets.values():
        if target.status == 0:
            ordered.append(target)
    ordered.sort(key=ranking_key)
    return ordered


def run_rank(state, limit):
    """Format the top active targets for the RANK command."""
    active = ranked_active(state)
    selected = active[:limit]
    if not selected:
        return "NONE"
    lines = []
    for position, target in enumerate(selected, start=1):
        lines.append("R " + str(position) + " " + target.tid + " " + str(priority(target)))
    return "\n".join(lines)
