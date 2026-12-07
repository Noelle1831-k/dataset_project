"""Snapshot stack used for single-step rollback of world state."""

from parser import ParseError

MAX_HISTORY = 128


class History:
    def __init__(self):
        self.snapshots = []
        self.labels = []

    def record(self, battle, action):
        self.snapshots.append(battle.clone())
        self.labels.append(action)
        if len(self.snapshots) > MAX_HISTORY:
            self.snapshots.pop(0)
            self.labels.pop(0)

    def undo(self):
        if not self.snapshots:
            raise ParseError("ERR_EMPTY_HISTORY")
        snapshot = self.snapshots.pop()
        label = self.labels.pop()
        return snapshot, label


def record(history, battle, action):
    history.record(battle, action)


def undo(battle, history, args):
    if args:
        raise ParseError("ERR_ARG_COUNT")
    snapshot, label = history.undo()
    battle.restore(snapshot)
    return "OK UNDO " + label
