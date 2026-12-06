"""LIFO undo log: inverse deltas replayed against the entity store."""
try:
    from . import store
except ImportError:
    import store

MAX_HISTORY = 1024


def new_history():
    return []


def depth(hist):
    return len(hist)


def record(hist, delta):
    """Append an inverse delta, dropping the oldest entry when saturated."""
    if len(hist) >= MAX_HISTORY:
        del hist[0]
    hist.append(delta)
    return delta


def undo(st, hist):
    if len(hist) == 0:
        return "ERR UNDO_EMPTY"
    delta = hist.pop()
    kind = delta["kind"]
    if kind == "EMP":
        store.delete_emp(st, delta["id"])
    elif kind == "TASK":
        store.delete_task(st, delta["id"])
    elif kind == "ASSIGN" or kind == "MOVE":
        task = store.find_task(st, delta["id"])
        if task is not None:
            task["emp"] = delta["prev_emp"]
    elif kind == "PROG":
        task = store.find_task(st, delta["id"])
        if task is not None:
            task["pct"] = delta["prev_pct"]
    return "OK UNDO " + kind


def peek_kind(hist):
    if len(hist) == 0:
        return None
    return hist[-1]["kind"]
