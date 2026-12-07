class HistoryEntry:
    def __init__(self, action, target_id, snapshot):
        self.action = action
        self.target_id = target_id
        self.snapshot = snapshot


def push(history, store, action, target_id):
    history.append(HistoryEntry(action, target_id, store.snapshot()))


def undo(history, store):
    if not can_undo(history):
        return "ERR EMPTY"
    entry = history.pop()
    store.restore(entry.snapshot)
    return "OK UNDO " + entry.action + " " + str(entry.target_id)


def depth(history):
    return len(history)


def can_undo(history):
    return len(history) > 0


def latest(history):
    if len(history) == 0:
        return None
    return history[-1]


def clear(history):
    del history[:]
