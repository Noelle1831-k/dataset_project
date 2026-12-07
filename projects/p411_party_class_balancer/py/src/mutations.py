"""State-changing command handlers with validation and inverse recording."""

from parser import expect_args, parse_int, valid_id, valid_role
from store import ClassRec
from history import History, handle_undo

MAX_CLASSES = 15


def handle_class(store, history, tokens):
    args = expect_args(tokens, 6)
    if args is None:
        return "ERR SYNTAX"
    ident, role, power_t, cost_t, syn_t = args
    if not valid_id(ident):
        return "ERR ID"
    if not valid_role(role):
        return "ERR ROLE"
    power = parse_int(power_t, 0, 1000)
    cost = parse_int(cost_t, 0, 1000)
    synergy = parse_int(syn_t, 0, 200)
    if power is None or cost is None or synergy is None:
        return "ERR RANGE"
    old = store.get(ident)
    if old is None:
        if store.count() >= MAX_CLASSES:
            return "ERR ROSTER_FULL"
        rec = ClassRec(ident, role, power, cost, synergy)
        store.put(rec)
        history.push("ADD", rec, False)
        return "OK ADD " + ident
    history.push("UPDATE", old, True)
    store.put(ClassRec(ident, role, power, cost, synergy))
    return "OK UPDATE " + ident


def handle_remove(store, history, tokens):
    args = expect_args(tokens, 2)
    if args is None:
        return "ERR SYNTAX"
    ident = args[0]
    if not valid_id(ident):
        return "ERR ID"
    old = store.get(ident)
    if old is None:
        return "ERR NOT_FOUND"
    history.push("REMOVE", old, True)
    store.remove(ident)
    return "OK REMOVE " + ident


def mutate(store, history, tokens):
    if tokens[0] == "CLASS":
        return handle_class(store, history, tokens)
    if tokens[0] == "REMOVE":
        return handle_remove(store, history, tokens)
    if tokens[0] == "UNDO":
        return handle_undo(store, history)
    return None
