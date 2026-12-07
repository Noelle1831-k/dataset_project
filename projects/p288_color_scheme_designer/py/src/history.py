"""LIFO undo journal: replay the inverse of every accepted mutation."""

ERR_EMPTY = "ERR EMPTY_HISTORY"
ERR_CORRUPT = "ERR HISTORY_CORRUPT"
KNOWN_OPS = ("ADD", "SET", "DEL")


def verify_record(record):
    if not isinstance(record, dict):
        return False
    op = record.get("op")
    if op not in KNOWN_OPS:
        return False
    if "id" not in record:
        return False
    if op != "ADD" and record.get("prev") is None:
        return False
    return True


def apply_inverse(store, record):
    op = record["op"]
    prev = record.get("prev")
    if op == "ADD":
        store.remove(record["id"])
        return "ADD"
    if op == "DEL":
        store.insert(dict(prev))
        return "DEL"
    store.insert(dict(prev))
    return "SET"


def undo(store):
    record = store.pop_history()
    if record is None:
        return [ERR_EMPTY]
    if not verify_record(record):
        return [ERR_CORRUPT]
    op = apply_inverse(store, record)
    return ["OK UNDO %s" % op]


def peek_op(store):
    if not store.history:
        return None
    return store.history[-1]["op"]
