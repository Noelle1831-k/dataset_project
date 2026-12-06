from store import make_shot


def add_shot(store, history, values):
    if store.find(values["id"]) is not None:
        return "DUP_ID"
    shot = make_shot(values, store.next_sequence())
    if not store.insert(shot):
        return "FULL"
    history.record("ADD", shot["id"], None)
    return None


def update_shot(store, history, values):
    current = store.find(values["id"])
    if current is None:
        return "NOT_FOUND"
    previous = dict(current)
    current["player"] = values["player"]
    current["type"] = values["type"]
    current["distance"] = values["distance"]
    current["made"] = values["made"]
    history.record("UPDATE", current["id"], previous)
    return None


def delete_shot(store, history, ident):
    current = store.find(ident)
    if current is None:
        return "NOT_FOUND"
    previous = dict(current)
    store.remove(ident)
    history.record("DEL", ident, previous)
    return None
