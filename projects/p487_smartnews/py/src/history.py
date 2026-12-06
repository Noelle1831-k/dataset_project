"""Bounded rollback stack: snapshot before every accepted mutation."""

import store as st

LIMIT = 16


def new_history():
    return {"states": [], "labels": []}


def begin(hist, catalog, label):
    if len(hist["labels"]) >= LIMIT:
        hist["states"].pop(0)
        hist["labels"].pop(0)
    hist["states"].append(st.clone_state(catalog))
    hist["labels"].append(label)


def abort(hist):
    if len(hist["labels"]) == 0:
        return False
    hist["labels"].pop()
    hist["states"].pop()
    return True


def depth(hist):
    return len(hist["labels"])


def undo(hist, catalog):
    if len(hist["labels"]) == 0:
        return "ERR EMPTY"
    label = hist["labels"].pop()
    snapshot = hist["states"].pop()
    st.restore_state(catalog, snapshot)
    return "OK UNDO " + label
