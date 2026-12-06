"""Bounded undo stack with inverse application of recorded snapshots."""

MAX_HISTORY = 100


class Action:
    def __init__(self, op, before, after):
        self.op = op
        self.before = before
        self.after = after

    def identifier(self):
        if self.before is not None:
            return self.before.id
        return self.after.id


class History:
    def __init__(self):
        self.actions = []

    def size(self):
        return len(self.actions)

    def record(self, op, before, after):
        if len(self.actions) >= MAX_HISTORY:
            del self.actions[0]
        self.actions.append(Action(op, before, after))

    def undo(self, store):
        if not self.actions:
            return None
        action = self.actions.pop()
        if action.op == "add":
            store.remove(action.after.id)
        elif action.op == "remove":
            store.add(action.before)
        else:
            store.replace(action.before)
        return action.op, action.identifier()
