"""Undo stack: action recording and inverse state replay."""


def push(store, action):
    """Record a reversible action on top of the session stack."""
    store.history.append(action)


def depth(store):
    return len(store.history)


def undo(store):
    """Replay the inverse of the most recent mutation."""
    if len(store.history) == 0:
        return "ERR NO_UNDO"
    action = store.history.pop()
    kind = action["kind"]
    if kind == "ADD":
        ath_id = action["ath_id"]
        if ath_id in store.athletes:
            del store.athletes[ath_id]
        return "OK UNDO ADD " + ath_id
    if kind == "RECORD":
        store.detach_record(action["rid"])
        return "OK UNDO RECORD " + str(action["rid"])
    if kind == "EDIT":
        rec = store.find_record(action["rid"])
        if rec is not None:
            prev = action["prev"]
            rec.assign(prev[0], prev[1], prev[2], prev[3])
        return "OK UNDO EDIT " + str(action["rid"])
    if kind == "DEL":
        store.attach_record(action["snap"])
        return "OK UNDO DEL " + str(action["rid"])
    return "ERR NO_UNDO"
