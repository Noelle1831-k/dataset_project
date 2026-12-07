"""State transitions: create, replace, delete and category limit changes."""

import parser
import history
from store import Entity


def do_add(store, toks):
    """Create a fresh entity; returns an error code or None."""
    if len(toks) != 6:
        return "E_ARG"
    eid, kind_tok, cat, amount_tok, day_tok = toks[1], toks[2], toks[3], toks[4], toks[5]
    if not parser.valid_id(eid):
        return "E_ID"
    kind = parser.parse_kind(kind_tok)
    if kind is None:
        return "E_KIND"
    if not parser.valid_category(cat):
        return "E_CAT"
    amount = parser.parse_amount(amount_tok)
    if amount is None:
        return "E_AMOUNT"
    day = parser.parse_day(day_tok)
    if day is None:
        return "E_DAY"
    if store.find(eid) is not None:
        return "E_DUP"
    ent = Entity(eid, kind, cat, amount, day)
    if not store.insert(ent):
        return "E_CAP"
    history.push_add(store, ent)
    return None


def do_update(store, toks):
    """Replace every mutable field of an existing entity."""
    if len(toks) != 6:
        return "E_ARG"
    eid = toks[1]
    if not parser.valid_id(eid):
        return "E_ID"
    old = store.find(eid)
    if old is None:
        return "E_ID"
    kind = parser.parse_kind(toks[2])
    if kind is None:
        return "E_KIND"
    cat = toks[3]
    if not parser.valid_category(cat):
        return "E_CAT"
    amount = parser.parse_amount(toks[4])
    if amount is None:
        return "E_AMOUNT"
    day = parser.parse_day(toks[5])
    if day is None:
        return "E_DAY"
    history.push_update(store, old)
    old.kind = kind
    old.cat = cat
    old.amount = amount
    old.day = day
    return None


def do_del(store, toks):
    if len(toks) != 3:
        return "E_ARG"
    eid = toks[1]
    if not parser.valid_id(eid):
        return "E_ID"
    ent = store.find(eid)
    if ent is None:
        return "E_ID"
    history.push_del(store, ent)
    store.remove(eid)
    return None


def do_limit(store, toks):
    if len(toks) != 3:
        return "E_ARG"
    cat = toks[1]
    if not parser.valid_category(cat):
        return "E_CAT"
    cents = parser.parse_limit(toks[2])
    if cents is None:
        return "E_AMOUNT"
    had = cat in store.limits
    old = store.limit_of(cat)
    history.push_limit(store, cat, old, had)
    if not store.set_limit(cat, cents):
        store.history.pop()
        return "E_CAP"
    return None

