"""Bounded undo stack with inverse replay for every mutation kind."""

from store import Task


def record(store, kind, task):
    """Capture the state needed to invert one successful mutation."""
    store.push_action(kind, task)


def _restore(store, snapshot):
    """Rebuild a task from a tuple and merge it into the sorted store."""
    task = Task(snapshot[0], snapshot[1], snapshot[2], snapshot[3])
    task.progress = snapshot[4]
    task.done = snapshot[5]
    return store.restore(task)


def undo(store, count):
    """Atomically invert the newest count actions."""
    if count < 1 or count > len(store.actions):
        return False
    remaining = count
    while remaining > 0:
        action = store.pop_action()
        if action is None:
            return False
        kind, snapshot = action
        task_id = snapshot[0]
        if kind == "ADD":
            index = store.find(task_id)
            if index >= 0:
                store.erase_at(index)
        else:
            _restore(store, snapshot)
        remaining -= 1
    return True
