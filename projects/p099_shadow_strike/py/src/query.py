"""Deterministic target filtering and listing."""

import store


def select_targets(state, zone, status, min_value):
    """Return matching targets in ascending identifier order."""
    matches = []
    for target in state.targets.values():
        if zone != "-" and target.zone != zone:
            continue
        if status == "active" and target.status != 0:
            continue
        if status == "down" and target.status != 1:
            continue
        if target.value < min_value:
            continue
        matches.append(target)
    matches.sort(key=lambda item: item.tid)
    return matches


def run_query(state, zone, status, min_value):
    """Format a QUERY response, or NONE when the result is empty."""
    matches = select_targets(state, zone, status, min_value)
    if not matches:
        return "NONE"
    lines = []
    for target in matches:
        lines.append(
            "T " + target.tid + " " + target.zone + " " +
            str(target.difficulty) + " " + str(target.value) + " " +
            store.status_name(target) + " " + str(target.attempts)
        )
    return "\n".join(lines)
