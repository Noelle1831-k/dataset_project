"""Create, update, delete and goal state transitions with history recording."""

from parser import (
    parse_int,
    parse_kind,
    valid_cat,
    valid_id,
    valid_amount,
    valid_day,
    valid_limit,
)
from store import Entry, MAX_ITEMS, MAX_GOALS
from history import push_history


def handle_add(store, tokens):
    if len(tokens) != 6:
        return ["ERR SYNTAX"]
    eid = parse_int(tokens[1])
    if not valid_id(eid):
        return ["ERR BAD_ID"] if eid is not None else ["ERR SYNTAX"]
    kind = parse_kind(tokens[2])
    if kind is None:
        return ["ERR BAD_KIND"]
    cat = tokens[3]
    if not valid_cat(cat):
        return ["ERR BAD_CAT"]
    cents = parse_int(tokens[4])
    if not valid_amount(cents):
        return ["ERR BAD_AMOUNT"] if cents is not None else ["ERR SYNTAX"]
    day = parse_int(tokens[5])
    if not valid_day(day):
        return ["ERR BAD_DAY"] if day is not None else ["ERR SYNTAX"]
    if store.find(eid) is not None:
        return ["ERR ID_EXISTS"]
    if len(store.items) >= MAX_ITEMS:
        return ["ERR CAPACITY"]
    if not push_history(store, ("del", eid)):
        return ["ERR CAPACITY"]
    store.add(Entry(eid, kind, cat, cents, day))
    return ["OK ADD " + str(eid) + " " + str(len(store.items))]


def handle_upd(store, tokens):
    if len(tokens) != 4:
        return ["ERR SYNTAX"]
    eid = parse_int(tokens[1])
    if not valid_id(eid):
        return ["ERR BAD_ID"] if eid is not None else ["ERR SYNTAX"]
    cents = parse_int(tokens[2])
    if not valid_amount(cents):
        return ["ERR BAD_AMOUNT"] if cents is not None else ["ERR SYNTAX"]
    day = parse_int(tokens[3])
    if not valid_day(day):
        return ["ERR BAD_DAY"] if day is not None else ["ERR SYNTAX"]
    entry = store.find(eid)
    if entry is None:
        return ["ERR ID_MISSING"]
    if not push_history(store, ("upd", eid, entry.cents, entry.day)):
        return ["ERR CAPACITY"]
    entry.cents = cents
    entry.day = day
    return ["OK UPD " + str(eid) + " " + str(len(store.items))]


def handle_del(store, tokens):
    if len(tokens) != 2:
        return ["ERR SYNTAX"]
    eid = parse_int(tokens[1])
    if not valid_id(eid):
        return ["ERR BAD_ID"] if eid is not None else ["ERR SYNTAX"]
    entry = store.find(eid)
    if entry is None:
        return ["ERR ID_MISSING"]
    if not push_history(store, ("add", entry.copy())):
        return ["ERR CAPACITY"]
    store.remove(eid)
    return ["OK DEL " + str(eid) + " " + str(len(store.items))]


def handle_goal(store, tokens):
    if len(tokens) != 3:
        return ["ERR SYNTAX"]
    cat = tokens[1]
    if not valid_cat(cat):
        return ["ERR BAD_CAT"]
    limit = parse_int(tokens[2])
    if not valid_limit(limit):
        return ["ERR BAD_LIMIT"] if limit is not None else ["ERR SYNTAX"]
    previous = store.goal_limit(cat)
    if previous is None and len(store.goals) >= MAX_GOALS:
        return ["ERR CAPACITY"]
    if not push_history(store, ("goal", cat, previous)):
        return ["ERR CAPACITY"]
    store.set_goal(cat, limit)
    return ["OK GOAL " + cat + " " + str(limit) + " " + str(len(store.goals))]
