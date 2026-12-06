"""Undo stack: action recording, inverse replay and batch framing."""

from store import Lesion


def record(store, frame):
    store.undo.append(frame)


def depth(store):
    return len(store.undo)


def undo_last(store):
    """Revert a single recorded frame; returns True when something was replayed."""
    if not store.undo:
        return False
    frame = store.undo.pop()
    kind = frame["kind"]
    if kind == "uncreate":
        store.remove_lesion(frame["lid"])
        return True
    if kind == "undelete":
        snap = frame["lesion"]
        lesion = Lesion(snap["lid"], snap["sid"], snap["area"],
                        snap["contrast"], snap["margin"], snap["count"])
        store.add_lesion(lesion)
        return True
    if kind == "restore":
        snap = frame["lesion"]
        lesion = store.lesions.get(snap["lid"])
        if lesion is None:
            return False
        lesion.area = snap["area"]
        lesion.contrast = snap["contrast"]
        lesion.margin = snap["margin"]
        lesion.count = snap["count"]
        lesion.recompute()
        return True
    return False


def cmd_undo(store, args):
    from parser import parse_int
    if len(args) != 1:
        return "ERR ARG"
    count = parse_int(args[0])
    if count is None:
        return "ERR ARG"
    if count < 1:
        return "ERR RANGE"
    reverted = 0
    while reverted < count and depth(store) > 0:
        if undo_last(store):
            reverted += 1
        else:
            break
    if reverted == 0:
        return "UNDO 0 none"
    status = "ok" if reverted == count else "partial"
    return "UNDO " + str(reverted) + " " + status


def mark(store):
    return len(store.undo)


def rollback_to(store, mark_value):
    """Batch atomic rewind: replay frames down to the mark."""
    reverted = 0
    while len(store.undo) > mark_value:
        if undo_last(store):
            reverted += 1
        else:
            break
    return reverted
