"""State transitions for class registration and party selection."""

from parser import in_range, parse_int, valid_role, valid_token
from store import MAX_CLASSES, ClassItem


def add_class(store, args):
    if len(args) != 7:
        return "ERR SYNTAX"
    cid = args[0]
    name = args[1]
    if not valid_token(cid, 16) or not valid_token(name, 24):
        return "ERR SYNTAX"
    role = valid_role(args[2])
    if role is None:
        return "ERR ROLE"
    values = []
    for token in args[3:7]:
        number = parse_int(token)
        if number is None:
            return "ERR ARG"
        values.append(number)
    atk, dfn, util, cost = values
    if not in_range(atk, 0, 100) or not in_range(dfn, 0, 100):
        return "ERR RANGE"
    if not in_range(util, 0, 100) or not in_range(cost, 0, 1000):
        return "ERR RANGE"
    if store.class_count() >= MAX_CLASSES:
        return "ERR FULL"
    if store.find(cid) is not None:
        return "ERR DUP"
    store.add_class(ClassItem(cid, name, role, atk, dfn, util, cost))
    return "OK ADD id=%s" % cid


def update_class(store, history, args):
    if len(args) != 5:
        return "ERR SYNTAX"
    cid = args[0]
    if not valid_token(cid, 16):
        return "ERR SYNTAX"
    item = store.find(cid)
    if item is None:
        return "ERR MISSING"
    values = []
    for token in args[1:5]:
        number = parse_int(token)
        if number is None:
            return "ERR ARG"
        values.append(number)
    atk, dfn, util, cost = values
    if not in_range(atk, 0, 100) or not in_range(dfn, 0, 100):
        return "ERR RANGE"
    if not in_range(util, 0, 100) or not in_range(cost, 0, 1000):
        return "ERR RANGE"
    history.push_update(cid, item)
    item.atk = atk
    item.dfn = dfn
    item.util = util
    item.cost = cost
    return "OK UPDATE id=%s" % cid


def pick(store, history, args):
    if len(args) != 1:
        return "ERR SYNTAX"
    cid = args[0]
    if not valid_token(cid, 16):
        return "ERR SYNTAX"
    if store.find(cid) is None:
        return "ERR MISSING"
    if store.party_index(cid) >= 0:
        return "ERR DUP"
    if store.party_size() >= store.cap:
        return "ERR FULL"
    store.party.append(cid)
    history.push_pick(cid)
    return "OK PICK id=%s size=%d" % (cid, store.party_size())


def drop(store, history, args):
    if len(args) != 1:
        return "ERR SYNTAX"
    cid = args[0]
    if not valid_token(cid, 16):
        return "ERR SYNTAX"
    index = store.party_index(cid)
    if index < 0:
        return "ERR MISSING"
    store.party.pop(index)
    history.push_drop(cid, index)
    return "OK DROP id=%s size=%d" % (cid, store.party_size())
