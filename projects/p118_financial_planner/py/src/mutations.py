"""Validated state transitions for ledger and budget records."""
from parser import MAX_AMOUNT, MAX_DAY, MAX_ID, parse_int, valid_category, valid_kind
from store import MAX_BUDGETS, MAX_TXNS


def add(store, history, args):
    if len(args) != 5:
        return "ERR SYNTAX"
    txn_id = parse_int(args[0], 1, MAX_ID)
    amount = parse_int(args[3], 0, MAX_AMOUNT)
    day = parse_int(args[4], 1, MAX_DAY)
    if txn_id is None or amount is None or day is None:
        return "ERR ARG"
    if not valid_kind(args[1]) or not valid_category(args[2]):
        return "ERR ARG"
    if store.find_txn(txn_id) is not None:
        return "ERR ID_EXISTS"
    if len(store.txns) >= MAX_TXNS:
        return "ERR CAPACITY"
    history.record(store)
    store.add_txn(txn_id, args[1], args[2], amount, day)
    return "OK ADD %d" % txn_id


def update(store, history, args):
    if len(args) != 3:
        return "ERR SYNTAX"
    txn_id = parse_int(args[0], 1, MAX_ID)
    amount = parse_int(args[1], 0, MAX_AMOUNT)
    day = parse_int(args[2], 1, MAX_DAY)
    if txn_id is None or amount is None or day is None:
        return "ERR ARG"
    txn = store.find_txn(txn_id)
    if txn is None:
        return "ERR ID_NOT_FOUND"
    history.record(store)
    txn["amount"] = amount
    txn["day"] = day
    return "OK UPDATE %d" % txn_id


def delete(store, history, args):
    if len(args) != 1:
        return "ERR SYNTAX"
    txn_id = parse_int(args[0], 1, MAX_ID)
    if txn_id is None:
        return "ERR ARG"
    txn = store.find_txn(txn_id)
    if txn is None:
        return "ERR ID_NOT_FOUND"
    history.record(store)
    store.txns.remove(txn)
    return "OK DEL %d" % txn_id


def budget(store, history, args):
    if len(args) != 2:
        return "ERR SYNTAX"
    if not valid_category(args[0]):
        return "ERR ARG"
    limit = parse_int(args[1], 0, MAX_AMOUNT)
    if limit is None:
        return "ERR ARG"
    current = store.find_budget(args[0])
    if current is None and len(store.budgets) >= MAX_BUDGETS:
        return "ERR CAPACITY"
    history.record(store)
    if current is None:
        store.add_budget(args[0], limit)
    else:
        current["limit"] = limit
    return "OK BUDGET %s %d" % (args[0], limit)
