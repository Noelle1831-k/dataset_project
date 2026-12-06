"""State transitions: create, replace, delete, budget and undo."""

from parser import parse_amount, parse_category, parse_date, parse_id
from history import push, pop, apply_inverse


def cmd_add(store, args):
    """Create a new expense after full argument validation."""
    if len(args) != 4:
        return "ERR ARG_COUNT"
    eid = parse_id(args[0])
    if eid is None:
        return "ERR ID"
    cat = parse_category(args[1])
    if cat is None:
        return "ERR CAT"
    amount = parse_amount(args[2])
    if amount is None:
        return "ERR AMOUNT"
    date = parse_date(args[3])
    if date is None:
        return "ERR DATE"
    if store.has(eid):
        return "ERR DUP"
    store.put(eid, cat, amount, date)
    push(store, {"kind": "ADD", "id": eid})
    return "OK ADD " + eid


def cmd_update(store, args):
    """Replace the fields of an existing expense, remembering the old ones."""
    if len(args) != 4:
        return "ERR ARG_COUNT"
    eid = parse_id(args[0])
    if eid is None:
        return "ERR ID"
    cat = parse_category(args[1])
    if cat is None:
        return "ERR CAT"
    amount = parse_amount(args[2])
    if amount is None:
        return "ERR AMOUNT"
    date = parse_date(args[3])
    if date is None:
        return "ERR DATE"
    if not store.has(eid):
        return "ERR NOT_FOUND"
    previous = store.get(eid)
    store.put(eid, cat, amount, date)
    push(store, {"kind": "UPDATE", "id": eid, "cat": previous["cat"],
                 "amount": previous["amount"], "date": previous["date"]})
    return "OK UPDATE " + eid


def cmd_del(store, args):
    """Delete an expense and retain enough state to restore it."""
    if len(args) != 1:
        return "ERR ARG_COUNT"
    eid = parse_id(args[0])
    if eid is None:
        return "ERR ID"
    if not store.has(eid):
        return "ERR NOT_FOUND"
    previous = store.get(eid)
    store.remove(eid)
    push(store, {"kind": "DEL", "id": eid, "cat": previous["cat"],
                 "amount": previous["amount"], "date": previous["date"]})
    return "OK DEL " + eid


def cmd_budget(store, args):
    """Set or overwrite the budget ceiling of a category."""
    if len(args) != 2:
        return "ERR ARG_COUNT"
    cat = parse_category(args[0])
    if cat is None:
        return "ERR CAT"
    limit = parse_amount(args[1])
    if limit is None:
        return "ERR AMOUNT"
    had = store.has_budget(cat)
    previous = store.budget_of(cat)
    store.set_budget(cat, limit)
    push(store, {"kind": "BUDGET", "cat": cat, "had": had, "prev": previous})
    return "OK BUDGET " + cat + " " + str(limit)


def cmd_undo(store, args):
    """Undo the most recent mutation."""
    if len(args) != 0:
        return "ERR ARG_COUNT"
    record = pop(store)
    if record is None:
        return "ERR UNDO_EMPTY"
    apply_inverse(store, record)
    return "OK UNDO " + record["kind"]
