"""State transitions: add, observe, quarantine and atomic batch purge."""

from parser import parse_bounded, valid_id, valid_kind, valid_name
from store import Item


def do_add(store, history, args):
    if len(args) != 4:
        return ["ERR ARGS"]
    item_id, kind, risk_token, name = args
    if not valid_id(item_id):
        return ["ERR BAD_ID"]
    if not valid_kind(kind):
        return ["ERR BAD_KIND"]
    risk = parse_bounded(risk_token, 0, 100)
    if risk is None:
        return ["ERR BAD_RISK"]
    if not valid_name(name):
        return ["ERR BAD_NAME"]
    if store.get(item_id) is not None:
        return ["ERR DUPLICATE"]
    store.insert(Item(item_id, kind, risk, name))
    history.push("ADD", item_id)
    return ["OK ADD " + item_id]


def do_observe(store, history, args):
    if len(args) != 2:
        return ["ERR ARGS"]
    item_id, delta_token = args
    if not valid_id(item_id):
        return ["ERR BAD_ID"]
    delta = parse_bounded(delta_token, -50, 50)
    if delta is None:
        return ["ERR BAD_DELTA"]
    item = store.get(item_id)
    if item is None:
        return ["ERR NOENT"]
    if item.status != "open":
        return ["ERR BADSTATE"]
    history.push("OBSERVE", (item_id, (item.risk, item.obs, item.status)))
    item.obs += 1
    item.risk += delta
    if item.risk < 0:
        item.risk = 0
    elif item.risk > 100:
        item.risk = 100
    if item.risk >= 90:
        item.status = "quarantined"
        return ["OK OBSERVE %s quarantine" % item_id]
    return ["OK OBSERVE %s %d" % (item_id, item.risk)]


def do_quarantine(store, history, args):
    if len(args) != 1:
        return ["ERR ARGS"]
    item_id = args[0]
    if not valid_id(item_id):
        return ["ERR BAD_ID"]
    item = store.get(item_id)
    if item is None:
        return ["ERR NOENT"]
    if item.status != "open":
        return ["ERR BADSTATE"]
    history.push("QUARANTINE", (item_id, item.status))
    item.status = "quarantined"
    return ["OK QUARANTINE " + item_id]


def do_purge(store, history, args):
    if len(args) != 1:
        return ["ERR ARGS"]
    threshold = parse_bounded(args[0], 0, 100)
    if threshold is None:
        return ["ERR BAD_THRESHOLD"]
    touched = []
    for item_id in store.ordered_ids():
        item = store.items[item_id]
        if item.status != "removed" and item.risk >= threshold:
            touched.append((item_id, item.status))
    if touched:
        history.push("PURGE", touched)
        for item_id, _prior in touched:
            store.items[item_id].status = "removed"
    return ["OK PURGE %d" % len(touched)]
