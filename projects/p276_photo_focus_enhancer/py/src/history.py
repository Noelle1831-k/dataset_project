"""Per-image snapshot stack used for deterministic undo."""

from store import MAX_HISTORY


def push_snapshot(image):
    if len(image.history) >= MAX_HISTORY:
        return False
    image.history.append(image.pixels[:])
    return True


def pop_snapshot(image):
    if not image.history:
        return None
    return image.history.pop()


def history_size(image):
    return len(image.history)


def undo_last(store, ident):
    image = store.get(ident)
    if image is None:
        return "ERR NO_IMAGE"
    snapshot = pop_snapshot(image)
    if snapshot is None:
        return "ERR NO_UNDO"
    image.pixels = snapshot
    return "OK %s %d %d" % (ident, history_size(image), sum(snapshot))
