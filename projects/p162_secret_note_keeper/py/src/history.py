"""Undo journal: record inverse operations and replay them in LIFO order."""

KIND_BOOK = "BOOK"
KIND_ADD = "ADD"
KIND_EDIT = "EDIT"
KIND_DEL = "DEL"


def record(vault, kind, nid="", bid="", old_prio=0, old_rev=0, old_body=""):
    """Push one inverse record describing how to roll the vault back."""
    entry = {
        "kind": kind,
        "nid": nid,
        "bid": bid,
        "old_prio": old_prio,
        "old_rev": old_rev,
        "old_body": old_body,
    }
    vault.undo_stack.append(entry)


def depth(vault):
    return len(vault.undo_stack)


def prune(vault):
    """Drop stale journal rows whose note vanished with a rolled-back notebook."""
    keep = []
    for entry in vault.undo_stack:
        if entry["kind"] == KIND_BOOK:
            keep.append(entry)
            continue
        if entry["nid"] in vault.notes:
            keep.append(entry)
    vault.undo_stack = keep


def undo_last(vault):
    """Replay the newest inverse record; returns one protocol line."""
    if len(vault.undo_stack) == 0:
        return "ERR NOTHING_TO_UNDO"
    entry = vault.undo_stack.pop()
    kind = entry["kind"]
    if kind == KIND_BOOK:
        removed = vault.drop_book(entry["bid"])
        prune(vault)
        return "OK UNDO BOOK %s %d" % (entry["bid"], removed)
    if kind == KIND_ADD:
        vault.notes.pop(entry["nid"], None)
        prune(vault)
        return "OK UNDO ADD %s" % entry["nid"]
    note = vault.notes.get(entry["nid"])
    if note is None:
        prune(vault)
        return "ERR NO_NOTE"
    if kind == KIND_EDIT:
        note.prio = entry["old_prio"]
        note.rev = entry["old_rev"]
        note.body = entry["old_body"]
        return "OK UNDO EDIT %s %d" % (note.nid, note.rev)
    note.deleted = False
    return "OK UNDO DEL %s" % note.nid
