"""Predicate filtering and range scans over the patient store."""

from parser import to_int, valid_plan, valid_op, valid_num_field, compare
from store import field_value


def parse_filter(args):
    """Validate QUERY arguments into (plan, field, op, value) or an ERR code."""
    if len(args) != 4:
        return ("ERR ARGS", None)
    plan = args[0]
    field = args[1]
    op = args[2]
    raw = args[3]
    if plan != "*" and not valid_plan(plan):
        return ("ERR PLAN", None)
    if not valid_num_field(field):
        return ("ERR FIELD", None)
    if not valid_op(op):
        return ("ERR OP", None)
    value = to_int(raw)
    if value is None:
        return ("ERR ARGS", None)
    return ("OK", (plan, field, op, value))


def select(store, spec):
    """Return every record whose field satisfies the comparison."""
    plan, field, op, value = spec
    hits = []
    for record in store.records():
        if plan != "*" and record["plan"] != plan:
            continue
        actual = field_value(record, field)
        if not compare(actual, op, value):
            continue
        hits.append(record)
    return hits


def run_query(store, args):
    """QUERY <plan|*> <field> <op> <value> -> one line of matching ids."""
    status, spec = parse_filter(args)
    if status != "OK":
        return status
    hits = select(store, spec)
    if not hits:
        return "NONE"
    ids = []
    for record in hits:
        ids.append(record["id"])
    return " ".join(ids)


def scan_range(store, field, low, high):
    """Closed-interval scan kept for threshold sweeps and diagnostics."""
    picked = []
    for record in store.records():
        actual = field_value(record, field)
        if actual < low:
            continue
        if actual > high:
            continue
        picked.append(record)
    return picked


def count_by_plan(store, plan):
    """Tally records in a plan bucket, '*' meaning all plans."""
    total = 0
    for record in store.records():
        if plan == "*" or record["plan"] == plan:
            total += 1
    return total
