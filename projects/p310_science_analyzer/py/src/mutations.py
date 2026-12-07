from store import Item


def apply_add(store, history, ident, metric, value):
    item = Item(ident, metric, value)
    if not store.add(item):
        return "ERR DUP"
    history.record_add(item)
    return "OK ADD " + ident


def apply_update(store, history, ident, value):
    old_value = store.update(ident, value)
    if old_value is None:
        return "ERR MISSING"
    history.record_update(ident, old_value)
    return "OK UPDATE " + ident + " " + str(value)


def apply_delete(store, history, ident):
    item = store.remove(ident)
    if item is None:
        return "ERR MISSING"
    history.record_delete(item)
    return "OK DEL " + ident


def apply_undo(store, history):
    if history.empty():
        return "ERR EMPTY"
    action = history.undo(store)
    return "OK UNDO " + action.kind + " " + action.ident
