"""Predicate range filtering and deterministic top-K ranking."""

from lexer import LexError, decode_enum, decode_int, require_fields
from metrics import metric_value

RANK_METRICS = ("remaining", "expenses", "savings", "utilization")
ORDERS = ("asc", "desc")


def _rank_candidates(repository, metric, minimum, maximum):
    """Scan plans and retain those inside the optional metric range."""
    candidates = []
    for plan in repository.all_plans():
        value = metric_value(plan, metric)
        if minimum is not None and value < minimum:
            continue
        if maximum is not None and value > maximum:
            continue
        candidates.append((plan, value))
    return candidates


def rank_lines(repository, fields):
    """Apply range predicates, multi-key ordering, and a top-K cut."""
    require_fields(fields, ("metric",), ("limit", "order", "min", "max"))
    metric = decode_enum(fields, "metric", RANK_METRICS)
    limit = decode_int(fields, "limit", 1, 100, 5)
    order = decode_enum(fields, "order", ORDERS) if "order" in fields else "desc"
    minimum = decode_int(fields, "min") if "min" in fields else None
    maximum = decode_int(fields, "max") if "max" in fields else None
    if minimum is not None and maximum is not None and minimum > maximum:
        raise LexError("E_ARG", "rank range")
    candidates = _rank_candidates(repository, metric, minimum, maximum)
    if order == "desc":
        ordered = sorted(candidates, key=lambda pair: (-pair[1], pair[0].id))
    else:
        ordered = sorted(candidates, key=lambda pair: (pair[1], pair[0].id))
    selected = ordered[:limit]
    lines = ["RANK count=%d metric=%s limit=%d" % (len(selected), metric, limit)]
    for index, (plan, value) in enumerate(selected, 1):
        lines.append(
            "RANK rank=%d id=%s metric=%s value=%d"
            % (index, plan.id, metric, value)
        )
    return lines
