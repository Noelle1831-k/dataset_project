"""Predicate filtering, multi-key sorting and bounded result windows."""

from domain import (MAX_CATEGORY, MAX_NAME, STATUS_ACTIVE, ALL_STATUS,
                    status_rank)
from lexer import decode_int, valid_cell, valid_ident

NUMERIC_FIELDS = ("tier", "spend", "risk", "perf")
TEXT_FIELDS = ("id", "name", "category")
OPERATORS = ("=", "==", "!=", "<", "<=", ">", ">=")
SORT_KEYS = ("id", "name", "tier", "category", "spend", "perf", "risk", "status")
MAX_LIMIT = 500


def cell_value(vendor, key):
    """Read a derived or stored field as a comparable value."""
    if key == "id":
        return vendor.vid
    if key == "name":
        return vendor.name
    if key == "category":
        return vendor.category
    if key == "tier":
        return vendor.tier
    if key == "spend":
        return vendor.spend
    if key == "perf":
        return vendor.perf()
    if key == "risk":
        return vendor.risk()
    return status_rank(vendor.status)


def compare(left, right):
    """Three-way comparison over int or str operands."""
    if left < right:
        return -1
    if left > right:
        return 1
    return 0


def passes(vendor, field, op, target):
    """Evaluate one predicate against a vendor."""
    if field == "status":
        actual = vendor.status
    else:
        actual = cell_value(vendor, field)
    if field in TEXT_FIELDS or field == "status":
        if op == "=" or op == "==":
            return actual == target
        if op == "!=":
            return actual != target
        return False
    if op == "=" or op == "==":
        return actual == target
    if op == "!=":
        return actual != target
    if op == "<":
        return actual < target
    if op == "<=":
        return actual <= target
    if op == ">":
        return actual > target
    if op == ">=":
        return actual >= target
    return False


def sort_rows(rows, key, descending):
    """Sort by key with an ascending id tie-break on every direction."""
    rows.sort(key=lambda v: v.vid)
    rows.sort(key=lambda v: cell_value(v, key), reverse=descending)
    return rows


def render_row(vendor):
    """One canonical vendor payload line."""
    return ("V id=" + vendor.vid + " name=" + vendor.name + " tier="
            + str(vendor.tier) + " category=" + vendor.category + " spend="
            + str(vendor.spend) + " perf=" + str(vendor.perf()) + " risk="
            + str(vendor.risk()) + " status=" + vendor.status)


def handle_filter(reg, jrn, tok):
    """FILTER <field> <op> <value> [sort=] [dir=] [limit=]."""
    if len(tok["pos"]) != 3:
        return ["ERR SYNTAX filter needs field op value"]
    field, op, raw = tok["pos"]
    if field not in NUMERIC_FIELDS and field not in TEXT_FIELDS and field != "status":
        return ["ERR ARG unknown filter field " + field]
    if op not in OPERATORS:
        return ["ERR ARG unknown operator " + op]
    allowed = ("sort", "dir", "limit")
    for key in sorted(tok["kv"].keys()):
        if key not in allowed:
            return ["ERR ARG unknown option " + key]
    target = raw
    if field in NUMERIC_FIELDS:
        low = 0
        high = 100
        if field == "tier":
            low, high = 1, 4
        elif field == "spend":
            high = 10000000
        ok, number = decode_int(raw, low, high)
        if not ok:
            return ["ERR RANGE bad filter value"]
        target = number
    elif field == "status":
        if raw not in ALL_STATUS:
            return ["ERR ARG unknown status " + raw]
    elif field == "name":
        if not valid_cell(raw, MAX_NAME):
            return ["ERR ARG invalid name"]
    elif field == "category":
        if not valid_cell(raw, MAX_CATEGORY):
            return ["ERR ARG invalid category"]
    elif not valid_ident(raw, 20):
        return ["ERR ARG invalid id"]
    sort_key = tok["kv"].get("sort", "id")
    if sort_key not in SORT_KEYS:
        return ["ERR ARG unknown sort key " + sort_key]
    direction = tok["kv"].get("dir", "asc").lower()
    if direction not in ("asc", "desc"):
        return ["ERR ARG bad direction " + direction]
    limit = MAX_LIMIT
    if "limit" in tok["kv"]:
        ok, number = decode_int(tok["kv"]["limit"], 1, MAX_LIMIT)
        if not ok:
            return ["ERR RANGE limit out of range"]
        limit = number
    rows = []
    for vendor in reg.ordered():
        if passes(vendor, field, op, target):
            rows.append(vendor)
    matched = len(rows)
    sort_rows(rows, sort_key, direction == "desc")
    window = rows[:limit]
    lines = ["OK FILTER count=" + str(len(window)) + " matched=" + str(matched)]
    for vendor in window:
        lines.append(render_row(vendor))
    return lines
