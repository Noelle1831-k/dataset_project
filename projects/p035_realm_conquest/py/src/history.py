def undo(store, args):
    if not store.active:
        return "ERR UNINIT"
    if len(args) != 0:
        return "ERR ARG"
    depth = history_depth(store)
    if depth < 1:
        return "ERR UNDO_EMPTY"
    restored = store.restore()
    if not restored:
        return "ERR UNDO_EMPTY"
    return "OK UNDO " + str(store.turn)


def history_depth(store):
    if not store.active:
        return 0
    depth = len(store.history)
    if depth > 999:
        return 999
    return depth


def can_undo(store):
    return bool(store.active and store.history)
