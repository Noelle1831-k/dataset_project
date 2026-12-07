"""Undo stack recording enough information to invert each mutation."""


class Action:
    """A reversible mutation with an optional prior value or entity snapshot."""

    __slots__ = ("kind", "athlete_id", "metric", "old_value", "snapshot")

    def __init__(self, kind, athlete_id, metric=None, old_value=None, snapshot=None):
        self.kind = kind
        self.athlete_id = athlete_id
        self.metric = metric
        self.old_value = old_value
        self.snapshot = snapshot


class History:
    """LIFO action ledger; successful commands append exactly one action."""

    def __init__(self):
        self.actions = []

    def record(self, kind, athlete_id, metric=None, old_value=None, snapshot=None):
        self.actions.append(Action(kind, athlete_id, metric, old_value, snapshot))

    def pop(self):
        if not self.actions:
            return None
        return self.actions.pop()

    def is_empty(self):
        return len(self.actions) == 0

    def size(self):
        return len(self.actions)
