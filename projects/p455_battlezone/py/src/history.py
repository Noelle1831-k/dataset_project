"""Bounded undo journal of complete arena snapshots."""

import store

MAX_HISTORY = 512


class History:
    """A last-in-first-out stack of immutable snapshots and action labels."""

    def __init__(self):
        self.items = []

    def clear(self):
        self.items = []

    def record(self, snapshot, action):
        if len(self.items) >= MAX_HISTORY:
            self.items.pop(0)
        self.items.append((snapshot, action))

    def undo(self):
        if not self.items:
            return None
        return self.items.pop()

    def replay(self, state):
        """Restore one snapshot in place and return its action label."""
        item = self.undo()
        if item is None:
            return None
        snapshot, action = item
        state.clear()
        state.update(store.clone_state(snapshot))
        return action


def journal_size(history):
    return len(history.items)
