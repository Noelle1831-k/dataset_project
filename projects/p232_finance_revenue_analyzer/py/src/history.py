"""Undo stack replay: apply the inverse of each recorded transition."""

CREATE = "create"
UPDATE = "update"
TARGET = "target"
BOOK = "book"
UNBOOK = "unbook"


def _restore_source(store, record):
    source = store.get(record["id"])
    if source is None:
        return
    if record["kind"] == UPDATE:
        source["category"] = record["category"]
        source["target"] = record["target"]


def _restore_target(store, record):
    source = store.get(record["id"])
    if source is None:
        return
    source["target"] = record["target"]


def _restore_book(store, record):
    source = store.get(record["id"])
    if source is None:
        return
    source["total"] -= record["amount"]
    if source["total"] < 0:
        source["total"] = 0
    source["count"] -= record["count"]
    if source["count"] < 0:
        source["count"] = 0


def _restore_unbook(store, record):
    source = store.get(record["id"])
    if source is None:
        return
    source["total"] += record["amount"]
    source["count"] += record["count"]


def undo(store):
    """Pop one frame; returns (error, restored_op, restored_id)."""
    record = store.pop()
    if record is None:
        return "ERR STATE", None, None
    kind = record["kind"]
    if kind == CREATE:
        store.remove(record["id"])
    elif kind == UPDATE:
        _restore_source(store, record)
    elif kind == TARGET:
        _restore_target(store, record)
    elif kind == BOOK:
        _restore_book(store, record)
    elif kind == UNBOOK:
        _restore_unbook(store, record)
    else:
        return "ERR STATE", None, None
    return None, record["op"], record["id"]


def depth(store):
    return len(store.history)
