"""State transitions for the dataset plus the invariant checks they enforce."""

from store import CAPACITY
from history import HISTORY_LIMIT, make_set, make_del


def add_record(dataset, history, ident, value):
    """Insert a brand new record; reject duplicate ids and overflow."""
    if dataset.has(ident):
        return "DUP_ID"
    if not dataset.can_insert(1):
        return "CAP"
    dataset.raw_put(ident, value)
    dataset.touch()
    history.push([make_del(ident)])
    return None


def set_record(dataset, history, ident, value):
    """Overwrite an existing record, remembering the previous value."""
    if not dataset.has(ident):
        return "NO_ID"
    previous = dataset.get(ident)
    if previous == value:
        return None
    dataset.raw_put(ident, value)
    dataset.touch()
    history.push([make_set(ident, previous)])
    return None


def del_record(dataset, history, ident):
    """Remove a record; the inverse entry restores its last value."""
    if not dataset.has(ident):
        return "NO_ID"
    previous = dataset.get(ident)
    dataset.raw_remove(ident)
    dataset.touch()
    history.push([make_set(ident, previous)])
    return None


def batch_apply(dataset, history, entries):
    """Atomically upsert the batch, then record one combined inverse entry."""
    fresh = 0
    seen = set()
    for ident, _value in entries:
        if ident in seen:
            continue
        seen.add(ident)
        if not dataset.has(ident):
            fresh += 1
    if not dataset.can_insert(fresh):
        return "CAP"
    inverse = []
    for ident, value in entries:
        if dataset.has(ident):
            inverse.append(make_set(ident, dataset.get(ident)))
        else:
            inverse.append(make_del(ident))
        dataset.raw_put(ident, value)
    dataset.touch()
    history.push(inverse)
    return None


def batch_limit_ok(size):
    """A batch must carry between 1 and 100 pairs."""
    return 1 <= size <= 100


def history_limit_ok():
    return HISTORY_LIMIT > 0 and CAPACITY > 0
