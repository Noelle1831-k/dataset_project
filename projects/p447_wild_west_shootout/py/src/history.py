"""Snapshot-based rollback history."""

import copy

LIMIT = 20


class History:
    def __init__(self):
        self.snapshots = []

    def clear(self):
        self.snapshots = []

    def push(self, game, label):
        if len(self.snapshots) >= LIMIT:
            self.snapshots.pop(0)
        snapshot = {"label": label, "game": copy.deepcopy(game)}
        self.snapshots.append(snapshot)

    def undo(self, game):
        if not self.snapshots:
            return None
        snapshot = self.snapshots.pop()
        saved = snapshot["game"]
        game.__dict__.update(copy.deepcopy(saved.__dict__))
        return snapshot["label"]

    def depth(self):
        return len(self.snapshots)
