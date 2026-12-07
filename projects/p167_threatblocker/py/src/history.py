"""Undo stack helpers: availability probing, snapshot replay and rollback."""


def can_undo(store):
    return len(store.history) > 0


def undo(store):
    if not can_undo(store):
        return "ERR NO_UNDO"
    restored = store.restore()
    return "OK UNDO %d" % restored


def depth(store):
    return len(store.history)


def peek_size(store):
    if not can_undo(store):
        return 0
    return len(store.history[-1])


def replay_label(store):
    if not can_undo(store):
        return "EMPTY"
    return "DEPTH%d" % depth(store)


def replay_all(store):
    actions = 0
    while can_undo(store):
        store.restore()
        actions += 1
    return actions
