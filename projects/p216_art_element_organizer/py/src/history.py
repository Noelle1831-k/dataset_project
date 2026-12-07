"""Bounded snapshot stack implementing transactional undo."""

MAX_HISTORY = 40


def capture(store):
    records = []
    for asset in store.ordered():
        records.append(asset.clone())
    return records


def push(stack, snapshot):
    if len(stack) >= MAX_HISTORY:
        del stack[0]
    stack.append(snapshot)
    return len(stack)


def can_undo(stack):
    return len(stack) > 0


def undo(store, stack):
    if not can_undo(stack):
        return False, "ERR NO_UNDO"
    records = stack.pop()
    store.restore(records)
    return True, "OK UNDO %d" % store.count()


def depth(stack):
    return len(stack)
