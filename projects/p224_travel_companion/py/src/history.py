"""Reverse-operation log: recording entries and replaying inverses."""

from parser import ParseError


def note_add(store, rid):
    store.record({"kind": "add", "id": rid})


def note_update(store, rid, field, old):
    store.record({"kind": "update", "id": rid, "field": field, "old": old})


def note_delete(store, rid, leg):
    store.record({"kind": "del", "id": rid, "leg": dict(leg)})


def apply_inverse(store, entry):
    kind = entry["kind"]
    rid = entry["id"]
    if kind == "add":
        store.remove(rid)
        return kind
    if kind == "update":
        leg = store.routes.get(rid)
        if leg is not None:
            leg[entry["field"]] = entry["old"]
        return kind
    store.insert(dict(entry["leg"]))
    return kind


def undo_last(store):
    entry = store.last_entry()
    if entry is None:
        raise ParseError("EMPTY")
    store.drop_entry()
    kind = apply_inverse(store, entry)
    return ["OK UNDO %s %s %d" % (kind, entry["id"], store.count())]


def depth(store):
    return len(store.history)
