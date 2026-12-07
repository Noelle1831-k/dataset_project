"""Undo log: bounded action stack plus inverse replay against the store."""

from parser import ERR_NO_UNDO, ERR_NOTFOUND
from store import Item

ADD_KIND = 1
UPDATE_KIND = 2
DEL_KIND = 3
MAX_DEPTH = 200


class Action:
    """A recorded forward mutation, replayable in reverse."""

    def __init__(self, kind, item_id, name, sets, reps, load):
        self.kind = kind
        self.item_id = item_id
        self.name = name
        self.sets = sets
        self.reps = reps
        self.load = load

    def label(self):
        if self.kind == ADD_KIND:
            return "ADD"
        if self.kind == UPDATE_KIND:
            return "UPDATE"
        return "DEL"


class History:
    def __init__(self):
        self.entries = []

    def clear(self):
        self.entries = []

    def depth(self):
        return len(self.entries)

    def record(self, kind, item_id, name, sets, reps, load):
        self.entries.append(Action(kind, item_id, name, sets, reps, load))
        while len(self.entries) > MAX_DEPTH:
            del self.entries[0]

    def undo(self, store):
        if not self.entries:
            return ERR_NO_UNDO
        action = self.entries.pop()
        if action.kind == ADD_KIND:
            pos = store.index_of(action.item_id)
            if pos < 0:
                return ERR_NOTFOUND
            store.remove_at(pos)
            return "OK UNDO ADD %d" % action.item_id
        if action.kind == UPDATE_KIND:
            item = store.find(action.item_id)
            if item is None:
                return ERR_NOTFOUND
            item.sets = action.sets
            item.reps = action.reps
            item.load = action.load
            return "OK UNDO UPDATE %d" % action.item_id
        restored = Item(action.item_id, action.name, action.sets, action.reps, action.load)
        store.insert(restored)
        return "OK UNDO DEL %d" % action.item_id
