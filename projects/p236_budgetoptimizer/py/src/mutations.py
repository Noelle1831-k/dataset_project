"""State transitions for incomes, expenses, goals, and deletions."""

from parser import ERR_DUP, ERR_DOMAIN, ERR_MISSING, ERR_SYNTAX, MAX_CENTS
from parser import to_cents, valid_cat, valid_id
from store import Entry
import history


def do_income(state, toks):
    ident = toks[1]
    if not valid_id(ident):
        return ERR_DOMAIN
    cents = to_cents(toks[2])
    if cents is None:
        return ERR_SYNTAX
    if cents < 0 or cents > MAX_CENTS:
        return ERR_DOMAIN
    if state.get(ident) is not None:
        return ERR_DUP
    state.add(Entry(ident, "IN", "-", cents))
    history.record_add(state, "INCOME", ident)
    return "OK INCOME " + ident


def do_expense(state, toks):
    ident = toks[1]
    cat = toks[2]
    if not valid_id(ident) or not valid_cat(cat):
        return ERR_DOMAIN
    cents = to_cents(toks[3])
    if cents is None:
        return ERR_SYNTAX
    if cents <= 0 or cents > MAX_CENTS:
        return ERR_DOMAIN
    if state.get(ident) is not None:
        return ERR_DUP
    state.add(Entry(ident, "OUT", cat, cents))
    history.record_add(state, "EXPENSE", ident)
    return "OK EXPENSE " + ident


def do_del(state, toks):
    ident = toks[1]
    if state.get(ident) is None:
        return ERR_MISSING
    old = state.remove(ident)
    history.record_delete(state, old)
    return "OK DEL " + ident


def do_setgoal(state, toks):
    cat = toks[1]
    if not valid_cat(cat):
        return ERR_DOMAIN
    cents = to_cents(toks[2])
    if cents is None:
        return ERR_SYNTAX
    if cents <= 0 or cents > MAX_CENTS:
        return ERR_DOMAIN
    prev = state.goals.get(cat)
    state.goals[cat] = cents
    history.record_goal(state, cat, prev)
    return "OK GOAL %s %d" % (cat, cents)
