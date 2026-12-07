"""Create, update and delete transitions with undo recording."""

from store import Task


def add_task(store, history, values):
    ident, title, priority, start, duration, tag = values
    if store.has(ident):
        return ("ERR", "DUP_ID")
    task = Task(ident, title, priority, start, duration, tag)
    store.insert(task)
    history.record("ADD", ident, None, task)
    return ("OK", "ADD", ident)


def update_task(store, history, values):
    ident, priority, start, duration = values
    old = store.get(ident)
    if old is None:
        return ("ERR", "NOT_FOUND")
    fresh = Task(ident, old.title, priority, start, duration, old.tag)
    store.replace(fresh)
    history.record("UPDATE", ident, old, fresh)
    return ("OK", "UPDATE", ident)


def delete_task(store, history, ident):
    old = store.get(ident)
    if old is None:
        return ("ERR", "NOT_FOUND")
    store.remove(ident)
    history.record("DEL", ident, old, None)
    return ("OK", "DEL", ident)


def rollback(store, history):
    outcome = history.undo(store)
    if outcome is None:
        return ("ERR", "EMPTY")
    action, ident = outcome
    return ("OK", "UNDO", action, ident)
