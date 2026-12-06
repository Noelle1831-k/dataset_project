"""Create, update and delete transitions with invariant checks."""

from parser import expect_argc, fail, parse_amount, parse_id, parse_name, parse_region, parse_units
from history import apply_inverse
from store import make_record


def apply_add(store, history, tokens):
    expect_argc(tokens, 6)
    rid = parse_id(tokens[1])
    rep = parse_name(tokens[2])
    region = parse_region(tokens[3])
    amount = parse_amount(tokens[4])
    units = parse_units(tokens[5])
    if store.has(rid):
        fail("DUP")
    rec = make_record(rid, rep, region, amount, units)
    store.insert(rec)
    history.record({"op": "ADD", "id": rid, "rec": store.clone_record(rec)})
    return ["OK ADD " + str(rid)]


def apply_update(store, history, tokens):
    expect_argc(tokens, 4)
    rid = parse_id(tokens[1])
    amount = parse_amount(tokens[2])
    units = parse_units(tokens[3])
    rec = store.require(rid)
    old_amount = rec["amount"]
    old_units = rec["units"]
    if amount == old_amount and units == old_units:
        history.record({"op": "UPDATE", "id": rid, "amount": old_amount, "units": old_units})
        return ["OK UPDATE " + str(rid)]
    store.replace(rid, amount, units)
    history.record({"op": "UPDATE", "id": rid, "amount": old_amount, "units": old_units})
    return ["OK UPDATE " + str(rid)]


def apply_delete(store, history, tokens):
    expect_argc(tokens, 2)
    rid = parse_id(tokens[1])
    rec = store.require(rid)
    snapshot = store.clone_record(rec)
    store.remove(rid)
    history.record({"op": "DEL", "id": rid, "rec": snapshot})
    return ["OK DEL " + str(rid)]


def apply_undo(store, history):
    action = history.pop()
    if action is None:
        fail("EMPTY")
    op = apply_inverse(store, action)
    if op == "NONE":
        fail("EMPTY")
    return ["OK UNDO " + op + " " + str(action["id"])]
