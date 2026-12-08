"""Predicate filtering, stable multi-key sorting, and bounded result sets."""

from functools import cmp_to_key

from lexer import LexError, parse_int, require_keys

FILTER_FIELDS = {"prio", "dur", "deadline", "start"}
COMPARISONS = {"lt", "lte", "eq", "gte", "gt"}
SORT_FIELDS = {"id", "prio", "dur", "deadline", "start"}
STATUS_VALUES = {"ALL", "SCHEDULED", "UNSCHEDULED"}


class FilterSpec:
    """Normalized FILTER arguments with a deterministic id tie-break."""

    def __init__(self):
        self.field = None
        self.op = None
        self.value = None
        self.status = "ALL"
        self.sort = "id"
        self.order = "asc"
        self.limit = None


def build_filter(args):
    """Validate optional FILTER keys and convert numeric bounds exactly."""
    require_keys(args, (), tuple(FILTER_FIELDS) + (
        "field", "op", "value", "status", "sort", "order", "limit",
    ))
    spec = FilterSpec()
    present = ("field" in args, "op" in args, "value" in args)
    if any(present) and not all(present):
        raise LexError("SYNTAX")
    if all(present):
        if args["field"] not in FILTER_FIELDS or args["op"] not in COMPARISONS:
            raise LexError("SYNTAX")
        spec.field = args["field"]
        spec.op = args["op"]
        spec.value = parse_int(args["value"])
    if "status" in args:
        if args["status"] not in STATUS_VALUES:
            raise LexError("SYNTAX")
        spec.status = args["status"]
    if "sort" in args:
        if args["sort"] not in SORT_FIELDS:
            raise LexError("SYNTAX")
        spec.sort = args["sort"]
    if "order" in args:
        if args["order"] not in ("asc", "desc"):
            raise LexError("SYNTAX")
        spec.order = args["order"]
    if "limit" in args:
        spec.limit = parse_int(args["limit"])
        if spec.limit < 1 or spec.limit > 1000:
            raise LexError("RANGE")
    return spec


def matches(value, op, target):
    """Apply a comparison table without floating-point arithmetic."""
    if op == "lt":
        return value < target
    if op == "lte":
        return value <= target
    if op == "eq":
        return value == target
    if op == "gte":
        return value >= target
    return value > target


def _sort_value(task, field):
    if field == "id":
        return task.id
    return getattr(task, field)


def _compare(left, right, spec):
    lv = _sort_value(left, spec.sort)
    rv = _sort_value(right, spec.sort)
    if lv != rv:
        result = -1 if lv < rv else 1
        return result if spec.order == "asc" else -result
    return -1 if left.id < right.id else (1 if left.id > right.id else 0)


def apply_filter(tasks, spec):
    """Scan predicates, then stable-sort by the requested field and id."""
    chosen = []
    for task in tasks:
        if spec.status != "ALL" and task.status != spec.status:
            continue
        if spec.field is not None and not matches(
            getattr(task, spec.field), spec.op, spec.value
        ):
            continue
        chosen.append(task)
    chosen.sort(key=cmp_to_key(lambda left, right: _compare(left, right, spec)))
    if spec.limit is not None:
        chosen = chosen[:spec.limit]
    return chosen
