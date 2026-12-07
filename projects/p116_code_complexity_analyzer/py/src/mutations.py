"""State transitions: snippet creation, metric updates, deletion and scoring."""

import parser
import history
from store import Item

FIELD_RANGE = {
    "loc": (1, 100000),
    "branches": (0, 10000),
    "loops": (0, 10000),
    "depth": (0, 200),
    "dupes": (0, 100),
}

ADD_RANGES = ((1, 100000), (0, 10000), (0, 10000), (0, 200), (0, 100))


def cyclomatic(item):
    return 1 + item.branches + item.loops


def penalty_of(item):
    return item.depth * item.depth


def score_of(item):
    return 10 * cyclomatic(item) + 4 * penalty_of(item) + item.dupes


def grade_of(score):
    if score >= 150:
        return "CRITICAL"
    if score >= 90:
        return "HIGH"
    if score >= 50:
        return "MEDIUM"
    if score >= 20:
        return "LOW"
    return "SIMPLE"


def hints_of(item):
    """Fixed-order refactor recommendations joined by '+'."""
    parts = []
    if cyclomatic(item) >= 12:
        parts.append("SPLIT_FUNCTIONS")
    if item.depth >= 4:
        parts.append("REDUCE_NESTING")
    if item.dupes >= 25:
        parts.append("EXTRACT_HELPERS")
    if item.loops >= 4:
        parts.append("LIMIT_LOOPS")
    if item.loc >= 400:
        parts.append("MODULARIZE")
    if len(parts) == 0:
        return "NONE"
    return "+".join(parts)


def add_snippet(store, hist, tokens):
    if not parser.need_args(tokens, 8):
        return ["ERR BAD_ARGS"]
    ident = tokens[1]
    name = tokens[2]
    if not parser.valid_id(ident):
        return ["ERR BAD_ID"]
    if not parser.valid_name(name):
        return ["ERR BAD_ARGS"]
    values = []
    for idx in range(5):
        low, high = ADD_RANGES[idx]
        status, value = parser.parse_int(tokens[3 + idx], low, high)
        if status != "OK":
            return ["ERR " + status]
        values.append(value)
    if store.has(ident):
        return ["ERR DUPLICATE_ID"]
    item = Item(ident, name, *values)
    if not store.put(item):
        return ["ERR CAPACITY"]
    hist.push(history.Action("add", ident))
    line = "OK ADD %s %d %s" % (ident, score_of(item), grade_of(score_of(item)))
    return [line]


def update_snippet(store, hist, tokens):
    if not parser.need_args(tokens, 4):
        return ["ERR BAD_ARGS"]
    ident = tokens[1]
    field = tokens[2]
    if not parser.valid_id(ident):
        return ["ERR BAD_ID"]
    if field not in FIELD_RANGE:
        return ["ERR BAD_FIELD"]
    low, high = FIELD_RANGE[field]
    status, value = parser.parse_int(tokens[3], low, high)
    if status != "OK":
        return ["ERR " + status]
    item = store.get(ident)
    if item is None:
        return ["ERR NOT_FOUND"]
    old_value = item.field(field)
    item.set_field(field, value)
    hist.push(history.Action("update", ident, None, field, old_value))
    score = score_of(item)
    return ["OK UPDATE %s %d %s" % (ident, score, grade_of(score))]


def delete_snippet(store, hist, tokens):
    if not parser.need_args(tokens, 2):
        return ["ERR BAD_ARGS"]
    ident = tokens[1]
    if not parser.valid_id(ident):
        return ["ERR BAD_ID"]
    item = store.get(ident)
    if item is None:
        return ["ERR NOT_FOUND"]
    store.remove(ident)
    hist.push(history.Action("del", ident, item.clone()))
    return ["OK DEL " + ident]


def compute_snippet(store, tokens):
    if not parser.need_args(tokens, 2):
        return ["ERR BAD_ARGS"]
    ident = tokens[1]
    if not parser.valid_id(ident):
        return ["ERR BAD_ID"]
    item = store.get(ident)
    if item is None:
        return ["ERR NOT_FOUND"]
    score = score_of(item)
    line = "COMPLEX %s %d %d %d %d %d %s %s" % (
        ident, cyclomatic(item), item.loc, item.depth, item.dupes,
        score, grade_of(score), hints_of(item))
    return [line]
