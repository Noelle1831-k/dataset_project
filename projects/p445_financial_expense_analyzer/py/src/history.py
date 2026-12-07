"""Undo stack: records inverse actions for every successful mutation."""

from store import Expense


def record_add(hist, eid):
    hist.append(("ADD", eid))


def record_update(hist, eid, old_amount):
    hist.append(("UPD", eid, old_amount))


def record_delete(hist, exp):
    hist.append(("DEL", exp.clone()))


def record_budget(hist, cat, previous):
    if previous is None:
        hist.append(("BUDGET", cat, False, 0))
    else:
        hist.append(("BUDGET", cat, True, previous))


def undo(store, hist):
    """Pop one action and replay its inverse; returns the printed lines."""
    if len(hist) == 0:
        return ["ERR UNDO"]
    action = hist.pop()
    kind = action[0]
    if kind == "ADD":
        store.drop(action[1])
    elif kind == "UPD":
        exp = store.get(action[1])
        if exp is not None:
            exp.amount = action[2]
    elif kind == "DEL":
        rec = action[1]
        copy = Expense(rec.eid, rec.cat, rec.amount, rec.day)
        store.put(copy)
    else:
        cat = action[1]
        if action[2]:
            store.set_budget(cat, action[3])
        else:
            store.drop_budget(cat)
    return ["OK UNDO " + kind]


def depth(hist):
    return len(hist)
