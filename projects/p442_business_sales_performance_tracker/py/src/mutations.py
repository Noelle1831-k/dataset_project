"""Create, update, delete, and goal mutations with invariant checks."""

import history
import parser
import store


def do_add(ledger, tokens):
    """ADD <sale_id> <rep> <region> <amount> <units> <month>."""
    if parser.arity(tokens) != 6:
        return "ERR SYNTAX"
    code, sid = parser.check_ident(tokens[1])
    if code != "OK":
        return code
    code, rep = parser.check_ident(tokens[2])
    if code != "OK":
        return code
    code, region = parser.check_ident(tokens[3])
    if code != "OK":
        return code
    code, amount = parser.check_amount(tokens[4])
    if code != "OK":
        return code
    code, units = parser.check_units(tokens[5])
    if code != "OK":
        return code
    code, month = parser.check_month(tokens[6], False)
    if code != "OK":
        return code
    if store.lookup(ledger, sid) is not None:
        return "ERR DUP"
    if store.sale_count(ledger) >= store.MAX_SALES:
        return "ERR FULL"
    rec = store.make_sale(sid, rep, region, amount, units, month)
    store.insert_sale(ledger, rec)
    history.record(ledger, "ADD", sid, None)
    return "OK ADD " + sid


def do_update(ledger, tokens):
    """UPDATE <sale_id> <amount> <units> replaces numeric fields only."""
    if parser.arity(tokens) != 3:
        return "ERR SYNTAX"
    code, sid = parser.check_ident(tokens[1])
    if code != "OK":
        return code
    code, amount = parser.check_amount(tokens[2])
    if code != "OK":
        return code
    code, units = parser.check_units(tokens[3])
    if code != "OK":
        return code
    rec = store.lookup(ledger, sid)
    if rec is None:
        return "ERR NOTFOUND"
    before = {"amount": rec["amount"], "units": rec["units"]}
    rec["amount"] = amount
    rec["units"] = units
    history.record(ledger, "UPDATE", sid, before)
    return "OK UPDATE " + sid


def do_del(ledger, tokens):
    """DEL <sale_id> removes an active row after snapshotting it."""
    if parser.arity(tokens) != 1:
        return "ERR SYNTAX"
    code, sid = parser.check_ident(tokens[1])
    if code != "OK":
        return code
    rec = store.erase_sale(ledger, sid)
    if rec is None:
        return "ERR NOTFOUND"
    history.record(ledger, "DEL", sid, rec)
    return "OK DEL " + sid


def do_goal(ledger, tokens):
    """GOAL <rep> <target> upserts a rep target without touching rows."""
    if parser.arity(tokens) != 2:
        return "ERR SYNTAX"
    code, rep = parser.check_ident(tokens[1])
    if code != "OK":
        return code
    code, target = parser.check_amount(tokens[2], parser.GOAL_MAX)
    if code != "OK":
        return code
    before = None
    if store.has_goal(ledger, rep):
        before = {"target": store.get_goal(ledger, rep)}
    store.set_goal(ledger, rep, target)
    history.record(ledger, "GOAL", rep, before)
    return "OK GOAL " + rep
