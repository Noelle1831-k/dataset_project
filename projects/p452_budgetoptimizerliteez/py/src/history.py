"""Undo stack: record push, inverse replay and remaining-depth reporting."""

from store import MAX_HISTORY


def push_history(store, record):
    if len(store.hist) >= MAX_HISTORY:
        return False
    store.hist.append(record)
    return True


def _replay_inverse(store, record):
    tag = record[0]
    if tag == "del":
        store.remove(record[1])
    elif tag == "upd":
        entry = store.find(record[1])
        entry.cents = record[2]
        entry.day = record[3]
    elif tag == "add":
        store.add(record[1])
    else:
        cat = record[1]
        if record[2] is None:
            store.remove_goal(cat)
        else:
            store.set_goal(cat, record[2])


def handle_undo(store):
    if len(store.hist) == 0:
        return ["ERR NOTHING"]
    record = store.hist.pop()
    _replay_inverse(store, record)
    return ["OK UNDO " + str(len(store.hist))]
