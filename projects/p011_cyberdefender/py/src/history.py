"""Undo history: snapshot capture and inverse state replay."""


def snapshot(store):
    saved = {}
    for eid in store.order:
        saved[eid] = store.events[eid].copy()
    record = (saved, list(store.order))
    if len(store.history) >= store.cap:
        store.history.pop(0)
    store.history.append(record)
    return len(store.history)


def has_history(store):
    return len(store.history) > 0


def restore(store):
    if not store.history:
        return None
    saved, order = store.history.pop()
    store.events = saved
    store.order = order
    return len(order)


def depth(store):
    return len(store.history)
