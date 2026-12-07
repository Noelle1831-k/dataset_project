"""Create, update and delete transitions with history recording."""

from store import Item


def do_add(store, history, iid, sev, risk, asset, state):
    if store.find(iid) >= 0:
        return "ERR DUP"
    code = store.insert(Item(iid, sev, risk, asset, state))
    if code is not None:
        return code
    history.record(False, None, iid)
    return "OK ADD %d" % iid


def do_update(store, history, iid, sev, risk, state):
    idx = store.find(iid)
    if idx < 0:
        return "ERR NOTFOUND"
    old = store.items[idx]
    history.record(True, old, iid)
    old.sev = sev
    old.risk = risk
    old.state = state
    return "OK UPDATE %d" % iid


def do_delete(store, history, iid):
    idx = store.find(iid)
    if idx < 0:
        return "ERR NOTFOUND"
    old = store.remove_at(idx)
    history.record(True, old, iid)
    return "OK DEL %d" % iid
