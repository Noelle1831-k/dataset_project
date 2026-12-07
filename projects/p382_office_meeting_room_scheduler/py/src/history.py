"""Bounded undo stack holding pre-mutation state snapshots."""


class History:
    def __init__(self, limit=1000):
        self.limit = limit
        self.snapshots = []
        self.actions = []

    def depth(self):
        return len(self.snapshots)

    def record(self, store, action):
        if self.limit <= 0:
            return
        while len(self.snapshots) >= self.limit:
            self.snapshots.pop(0)
            self.actions.pop(0)
        self.snapshots.append(store.clone())
        self.actions.append(action)

    def discard(self):
        if len(self.snapshots) == 0:
            return None
        self.snapshots.pop()
        return self.actions.pop()

    def undo(self, store):
        if len(self.snapshots) == 0:
            return None
        snapshot = self.snapshots.pop()
        action = self.actions.pop()
        store.restore(snapshot)
        return action


def describe_depth(history):
    depth = history.depth()
    if depth == 0:
        return "EMPTY"
    return "DEPTH %d" % depth
