"""Undo stack and inverse state replay."""


class Action:
    """A reversible mutation with an optional before-image snapshot."""

    def __init__(self, seq, kind, entity, before=None):
        self.seq = seq
        self.kind = kind
        self.entity = entity
        self.before = before


class History:
    """Bounded action log that applies inverse operations on undo."""

    def __init__(self):
        self.actions = []
        self.next_seq = 1

    def record(self, kind, entity, before=None):
        """Append one action; callers record only after validation succeeds."""
        action = Action(self.next_seq, kind, entity, before)
        self.next_seq += 1
        self.actions.append(action)
        return action

    def undo(self, store):
        """Pop and invert the newest action, returning it or None."""
        if not self.actions:
            return None
        action = self.actions.pop()
        if action.kind == "ADD":
            store.delete_condition(action.entity)
        elif action.kind == "UPDATE":
            store.put_condition(action.before.clone())
        elif action.kind == "DEL":
            store.put_condition(action.before.clone())
        elif action.kind == "ANALYZE":
            store.remove_case(action.entity)
        return action

    def recent(self, limit):
        """Return at most limit actions in newest-first order."""
        if limit > len(self.actions):
            limit = len(self.actions)
        start = len(self.actions) - limit
        result = []
        index = len(self.actions) - 1
        while index >= start:
            result.append(self.actions[index])
            index -= 1
        return result
