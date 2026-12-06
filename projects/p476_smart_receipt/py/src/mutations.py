"""State transitions for create / update / delete with invariant checks."""
from parser import parse_id, parse_name, parse_date, parse_amount, parse_category


def apply_add(store, history, args):
    if len(args) != 5:
        return "ERR SYNTAX"
    rid = parse_id(args[0])
    if rid is None:
        return "ERR ID"
    date = parse_date(args[1])
    if date is None:
        return "ERR DATE"
    merchant = parse_name(args[2])
    if merchant is None:
        return "ERR NAME"
    amount = parse_amount(args[3])
    if amount is None:
        return "ERR AMOUNT"
    category = parse_category(args[4])
    if category is None:
        return "ERR NAME"
    if store.has(rid):
        return "ERR DUP"
    if store.full():
        return "ERR CAPACITY"
    receipt = store.insert_new(rid, date, merchant, amount, category)
    history.record_add(receipt)
    return "OK ADD " + rid


def apply_upd(store, history, args):
    if len(args) != 3:
        return "ERR SYNTAX"
    rid = parse_id(args[0])
    if rid is None:
        return "ERR ID"
    receipt = store.get(rid)
    if receipt is None:
        return "ERR NOTFOUND"
    field = args[1]
    value = args[2]
    if field == "amount":
        parsed = parse_amount(value)
        if parsed is None:
            return "ERR AMOUNT"
    elif field == "date":
        parsed = parse_date(value)
        if parsed is None:
            return "ERR DATE"
    elif field == "merchant":
        parsed = parse_name(value)
        if parsed is None:
            return "ERR NAME"
    elif field == "category":
        parsed = parse_category(value)
        if parsed is None:
            return "ERR NAME"
    else:
        return "ERR FIELD"
    history.record_upd(receipt, field)
    setattr(receipt, field, parsed)
    return "OK UPD " + rid


def apply_del(store, history, args):
    if len(args) != 1:
        return "ERR SYNTAX"
    rid = parse_id(args[0])
    if rid is None:
        return "ERR ID"
    receipt = store.get(rid)
    if receipt is None:
        return "ERR NOTFOUND"
    history.record_del(receipt)
    store.remove(rid)
    return "OK DEL " + rid
