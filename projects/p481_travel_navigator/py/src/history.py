"""Bounded undo journal: record inverse operations and replay them."""

from store import HISTORY_CAP


def record(store, entry):
    store.history.append(entry)
    if len(store.history) > HISTORY_CAP:
        store.history.pop(0)



def undo(store):
    """Replay the most recent recorded mutation; returns a protocol line."""
    if not store.history:
        return "ERR EMPTY_HISTORY"
    entry = store.history.pop()
    kind = entry[0]
    if kind == "addplace":
        store.remove_place(entry[1])
    elif kind == "addroute":
        store.routes.pop(entry[1], None)
    elif kind == "delplace":
        place = entry[1]
        store.add_place(place)
        for route in entry[2]:
            store.routes[route.rid] = route
    elif kind == "mark":
        place = store.get_place(entry[1])
        if place is not None:
            place.landmark = entry[2]
    elif kind == "contact":
        place = store.get_place(entry[1])
        if place is not None:
            place.contact = entry[2]
    else:
        return "ERR EMPTY_HISTORY"
    return "OK UNDO " + kind
