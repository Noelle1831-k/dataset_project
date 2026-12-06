"""Bounded undo journal storing inverse pixel patches for every mutation."""

from store import UNSET, drop_image, find_image

MAX_HISTORY = 128


class Entry:
    def __init__(self, kind, ident, indices, old_values):
        self.kind = kind
        self.ident = ident
        self.indices = indices
        self.old_values = old_values


def record(store, kind, ident, indices, old_values):
    store.history.append(Entry(kind, ident, indices, old_values))
    while len(store.history) > MAX_HISTORY:
        del store.history[0]


def depth(store):
    return len(store.history)


def peek_kind(store):
    if not store.history:
        return None
    return store.history[-1].kind


def apply_undo(store):
    """Revert the newest mutation. Returns (kind, ident, restored) or None."""
    if not store.history:
        return None
    entry = store.history.pop()
    if entry.kind == "IMG":
        drop_image(store, entry.ident)
        return ("IMG", entry.ident, 0)
    image = find_image(store, entry.ident)
    restored = 0
    if image is not None:
        for pos in range(len(entry.indices)):
            image.cells[entry.indices[pos]] = entry.old_values[pos]
            restored += 1
    return (entry.kind, entry.ident, restored)


def reset(store):
    store.history = []
