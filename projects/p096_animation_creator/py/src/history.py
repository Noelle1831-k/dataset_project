"""Bounded undo stack and inverse state replay for the editor session."""

from store import remove_key

MAX_HISTORY = 200


class History:
    def __init__(self):
        self.actions = []

    def size(self):
        return len(self.actions)

    def record(self, action):
        if len(self.actions) >= MAX_HISTORY:
            self.actions.pop(0)
        self.actions.append(action)

    def pop(self):
        if len(self.actions) == 0:
            return None
        return self.actions.pop()


def apply_undo(store, history):
    action = history.pop()
    if action is None:
        return "ERR EMPTYHIST"
    op = action["op"]
    if op == "def":
        store.remove_at(store.find_index(action["id"]))
        return "OK UNDO def"
    if op == "key":
        track = store.find(action["id"])
        if track is not None:
            remove_key(track, action["frame"])
        return "OK UNDO key"
    if op == "del":
        if store.find_index(action["track"].id) < 0:
            store.add(action["track"])
        return "OK UNDO del"
    return "ERR CMD"
