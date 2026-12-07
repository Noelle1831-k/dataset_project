"""State transitions for expenses and budgets with validation and history hooks."""

from parser import MAX_AMOUNT, MAX_DAY, parse_uint, valid_cat
from store import Expense
import history


def parse_number(token, limit, low):
    """Return (value, error_code) for a canonical non-negative integer token."""
    if token is None or not token.isdigit():
        return None, "SYNTAX"
    value = parse_uint(token, limit)
    if value is None or value < low:
        return None, "ARG"
    return value, None


def add_expense(store, hist, tokens):
    if len(tokens) != 5:
        return ["ERR SYNTAX"]
    cat = tokens[2]
    if not valid_cat(cat):
        return ["ERR CAT"]
    eid, code = parse_number(tokens[1], 1000000, 1)
    if code is not None:
        return ["ERR " + code]
    amount, code = parse_number(tokens[3], MAX_AMOUNT, 0)
    if code is not None:
        return ["ERR " + code]
    day, code = parse_number(tokens[4], MAX_DAY, 1)
    if code is not None:
        return ["ERR " + code]
    if store.has(eid):
        return ["ERR DUP"]
    store.put(Expense(eid, cat, amount, day))
    history.record_add(hist, eid)
    return ["OK ADD %d" % eid]


def update_expense(store, hist, tokens):
    if len(tokens) != 3:
        return ["ERR SYNTAX"]
    eid, code = parse_number(tokens[1], 1000000, 1)
    if code is not None:
        return ["ERR " + code]
    amount, code = parse_number(tokens[2], MAX_AMOUNT, 0)
    if code is not None:
        return ["ERR " + code]
    exp = store.get(eid)
    if exp is None:
        return ["ERR NOENT"]
    old = exp.amount
    exp.amount = amount
    history.record_update(hist, eid, old)
    return ["OK UPD %d" % eid]


def delete_expense(store, hist, tokens):
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    eid, code = parse_number(tokens[1], 1000000, 1)
    if code is not None:
        return ["ERR " + code]
    exp = store.drop(eid)
    if exp is None:
        return ["ERR NOENT"]
    history.record_delete(hist, exp)
    return ["OK DEL %d" % eid]


def set_budget(store, hist, tokens):
    if len(tokens) != 3:
        return ["ERR SYNTAX"]
    cat = tokens[1]
    if not valid_cat(cat):
        return ["ERR CAT"]
    limit, code = parse_number(tokens[2], MAX_AMOUNT, 0)
    if code is not None:
        return ["ERR " + code]
    previous = store.get_budget(cat)
    store.set_budget(cat, limit)
    history.record_budget(hist, cat, previous)
    return ["OK BUDGET %s %d" % (cat, limit)]
