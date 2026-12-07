"""Create/update/delete state transitions with invariant checks."""

from parser import INT_LIMIT
from store import make_account
from history import make_record


def open_account(store, hist, acc_id, name, target):
    """Create a new account; identifiers are unique."""
    if store.has(acc_id):
        return ["ERR DUPID"]
    if store.is_full():
        return ["ERR LIMIT"]
    if target < 0 or target > INT_LIMIT:
        return ["ERR RANGE"]
    hist.push(make_record("OPEN", acc_id, False, None))
    store.add(make_account(acc_id, name, target))
    store.op_count += 1
    return ["OK OPEN " + acc_id]


def deposit(store, hist, acc_id, amount):
    """Add funds and journal the prior balance."""
    acc = store.get(acc_id)
    if acc is None:
        return ["ERR NOTFOUND"]
    if amount <= 0:
        return ["ERR RANGE"]
    if acc["balance"] + amount > INT_LIMIT:
        return ["ERR RANGE"]
    hist.push(make_record("DEPOSIT", acc_id, True, acc))
    acc["balance"] += amount
    store.op_count += 1
    return ["OK DEPOSIT " + acc_id + " " + str(acc["balance"])]


def withdraw(store, hist, acc_id, amount):
    """Remove funds only when the balance covers the request."""
    acc = store.get(acc_id)
    if acc is None:
        return ["ERR NOTFOUND"]
    if amount <= 0:
        return ["ERR RANGE"]
    if amount > acc["balance"]:
        return ["ERR INSUFFICIENT"]
    hist.push(make_record("WITHDRAW", acc_id, True, acc))
    acc["balance"] -= amount
    store.op_count += 1
    return ["OK WITHDRAW " + acc_id + " " + str(acc["balance"])]


def set_goal(store, hist, acc_id, target):
    """Replace the savings target, keeping the balance untouched."""
    acc = store.get(acc_id)
    if acc is None:
        return ["ERR NOTFOUND"]
    if target < 0 or target > INT_LIMIT:
        return ["ERR RANGE"]
    hist.push(make_record("SETGOAL", acc_id, True, acc))
    acc["target"] = target
    store.op_count += 1
    return ["OK SETGOAL " + acc_id + " " + str(target)]


def undo(store, hist):
    """Replay the inverse of the most recent mutation."""
    record = hist.pop()
    if record is None:
        return ["ERR UNDO_EMPTY"]
    acc_id = record["id"]
    if not record["existed"]:
        store.remove(acc_id)
    else:
        prior = record["account"]
        acc = store.get(acc_id)
        if acc is None:
            store.add(dict(prior))
        else:
            acc["name"] = prior["name"]
            acc["balance"] = prior["balance"]
            acc["target"] = prior["target"]
    return ["OK UNDO " + record["kind"] + " " + acc_id]
