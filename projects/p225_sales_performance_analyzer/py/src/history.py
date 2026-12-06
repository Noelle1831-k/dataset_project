"""Undo history stack and inverse state replay."""

from store import MAX_HISTORY, make_record


class History:
    def __init__(self):
        self.actions = []
        self.replays = 0

    def record(self, action):
        if len(self.actions) >= MAX_HISTORY:
            self.actions.pop(0)
        self.actions.append(action)
        return True

    def depth(self):
        return len(self.actions)

    def pop(self):
        if len(self.actions) == 0:
            return None
        action = self.actions.pop()
        return action

    def clear(self):
        self.actions = []


def apply_inverse(store, action):
    op = action["op"]
    rid = action["id"]
    if op == "ADD":
        if not store.has(rid):
            return op
        store.remove(rid)
    elif op == "UPDATE":
        if store.has(rid):
            store.replace(rid, action["amount"], action["units"])
    elif op == "DEL":
        if not store.has(rid):
            store.insert(make_record(rid, action["rec"]["rep"], action["rec"]["region"],
                                     action["rec"]["amount"], action["rec"]["units"]))
    else:
        return "NONE"
    return op
