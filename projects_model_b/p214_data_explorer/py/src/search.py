"""Predicate scanning, comparison semantics, and multi-key ordering."""

from domain import is_filter_op


def compare(value, op, threshold):
    """Evaluate one supported integer comparison."""
    if op == "LT":
        return value < threshold
    if op == "LE":
        return value <= threshold
    if op == "EQ":
        return value == threshold
    if op == "NE":
        return value != threshold
    if op == "GE":
        return value >= threshold
    return value > threshold


def filter_observations(dataset, op, threshold, tag=None):
    """Collect matches, then order them by value and key for stability."""
    matches = []
    for obs in dataset.rows.values():
        if tag is not None and obs.tag != tag:
            continue
        if compare(obs.value, op, threshold):
            matches.append(obs)
    matches.sort(key=lambda obs: (obs.value, obs.key))
    return matches


def top_values(dataset, limit):
    """Return the highest-valued observations with key tie-breaking."""
    ordered = sorted(dataset.rows.values(), key=lambda obs: (-obs.value, obs.key))
    return ordered[:limit]


def validate_filter_op(op):
    """Expose the vocabulary check to the command router."""
    return is_filter_op(op)
