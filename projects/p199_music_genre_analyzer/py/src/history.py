"""Bounded action journal and exact inverse replay."""


class Action:
    def __init__(self, op, track_id, before):
        self.op = op
        self.track_id = track_id
        self.before = before


class History:
    def __init__(self, limit=10000):
        self.limit = limit
        self.stack = []

    def record(self, op, track_id, before):
        self.stack.append(Action(op, track_id, before))
        if len(self.stack) > self.limit:
            self.stack.pop(0)

    def depth(self):
        return len(self.stack)

    def undo(self, store):
        if not self.stack:
            return None
        action = self.stack.pop()
        if action.op == "ADD":
            store.remove(action.track_id)
        elif action.op == "DEL":
            store.add(action.before)
        else:
            current = store.get(action.track_id)
            if current is None:
                store.add(action.before)
            else:
                current.bpm = action.before.bpm
                current.energy = action.before.energy
                current.acoustic = action.before.acoustic
                current.valence = action.before.valence
                current.duration = action.before.duration
        return action.op, action.track_id
