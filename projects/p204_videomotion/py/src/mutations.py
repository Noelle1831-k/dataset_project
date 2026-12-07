"""Validated create, update, delete and undo state transitions."""

from store import Event


class Mutations:
    """Coordinates store changes with history recording."""

    def __init__(self, store, history):
        self.store = store
        self.history = history

    def add(self, ident, start, end, score):
        if self.store.contains(ident):
            return False
        event = Event(ident, start, end, score)
        self.store.add_event(event)
        self.history.record_add(event)
        return True

    def update(self, ident, start, end, score):
        old_event = self.store.get(ident)
        if old_event is None:
            return False
        event = Event(ident, start, end, score)
        self.store.replace_event(event)
        self.history.record_update(old_event, event)
        return True

    def delete(self, ident):
        event = self.store.get(ident)
        if event is None:
            return False
        self.store.remove_event(ident)
        self.history.record_delete(event)
        return True

    def undo(self):
        return self.history.undo(self.store)
