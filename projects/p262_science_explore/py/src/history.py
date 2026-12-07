"""Mutation journal with inverse replay for the UNDO command."""

from store import Item


def record(store, kind, ident, cost=0, quality=0, runs=0, last=0, field=-1):
    """Save the information required to invert one state transition."""
    snapshot = (kind, ident, cost, quality, runs, last, field)
    if len(store.history) >= 4096:
        store.history.pop(0)
    store.history.append(snapshot)


def undo(store):
    """Apply the inverse of the newest journal entry."""
    if not store.history:
        return ["ERR EMPTY"]
    kind, ident, cost, quality, runs, last, field = store.history.pop()
    item = store.get(ident)
    if kind == "ADD":
        if item is None:
            return ["ERR NOTFOUND"]
        store.remove(ident)
    elif kind == "DEL":
        if item is not None:
            return ["ERR EXISTS"]
        store.add(Item(ident, field, cost, quality, runs, last))
    elif kind == "SET":
        if item is None:
            return ["ERR NOTFOUND"]
        item.cost = cost
        item.quality = quality
    elif kind == "RUN":
        if item is None:
            return ["ERR NOTFOUND"]
        item.runs = runs
        item.last = last
    return ["UNDO " + kind + " " + ident]
