"""Predicate filtering, range scans and ranked leaderboards."""
from domain import ORDER_CHOICES, metric_value
from lexer import LexError, ensure_keys, parse_choice, parse_identifier, parse_int


def select_group(registry, pairs):
    """Return the validated group label and matching samples."""
    ensure_keys(pairs, optional=("group",))
    if "group" not in pairs:
        return "ALL", registry.all_samples()
    group = parse_identifier(pairs["group"], 24)
    return group, [item for item in registry.all_samples() if item.group == group]


def _sort_key(order, sample):
    if order == "value_asc":
        return (sample.value, sample.sample_id)
    if order == "value_desc":
        return (-sample.value, sample.sample_id)
    if order == "score_asc":
        return (sample.score, sample.sample_id)
    if order == "score_desc":
        return (-sample.score, sample.sample_id)
    return (sample.sample_id,)


def filter_request(registry, pairs):
    """Apply inclusive bounds, group predicate, ordering and row limit."""
    ensure_keys(pairs, optional=("group", "min", "max", "order", "limit"))
    low = parse_int(pairs.get("min", "-1000000"), -1000000, 1000000)
    high = parse_int(pairs.get("max", "1000000"), -1000000, 1000000)
    if low > high:
        raise LexError("ARG")
    order = parse_choice(pairs.get("order"), ORDER_CHOICES, "id_asc")
    limit = parse_int(pairs.get("limit", "1000"), 0, 1000)
    group = None
    if "group" in pairs:
        group = parse_identifier(pairs["group"], 24)
    selected = [
        item
        for item in registry.all_samples()
        if (group is None or item.group == group) and low <= item.value <= high
    ]
    selected.sort(key=lambda item: _sort_key(order, item))
    return selected[:limit]


def leaderboard_request(registry, pairs):
    """Return top-K samples for the chosen metric with id tie-breaking."""
    ensure_keys(pairs, required=("top",), optional=("group", "metric"))
    top = parse_int(pairs["top"], 1, 1000)
    metric = parse_choice(pairs.get("metric"), ("score", "value", "weight"), "score")
    if "group" in pairs:
        group = parse_identifier(pairs["group"], 24)
    else:
        group = None
    selected = [
        item for item in registry.all_samples() if group is None or item.group == group
    ]
    selected.sort(key=lambda item: (-metric_value(item, metric), item.sample_id))
    return metric, selected[:top]
