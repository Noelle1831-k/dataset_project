"""Core progression containers, capacity rules and state snapshots."""

MAX_STEPS = 64
MAX_HISTORY = 64


class Store:
    """Mutable song state: tempo, transposition shift and ordered chord steps."""

    def __init__(self):
        self.bpm = 120
        self.shift = 0
        self.steps = []
        self.history = []

    def count(self):
        return len(self.steps)

    def is_full(self):
        return len(self.steps) >= MAX_STEPS

    def index_of(self, step_id):
        for index in range(len(self.steps)):
            if self.steps[index]["id"] == step_id:
                return index
        return -1

    def has_id(self, step_id):
        return self.index_of(step_id) >= 0

    def get(self, step_id):
        index = self.index_of(step_id)
        if index < 0:
            return None
        return self.steps[index]

    def snapshot(self):
        """Deep copy of everything UNDO must restore."""
        steps_copy = []
        for step in self.steps:
            steps_copy.append(dict(step))
        return {"bpm": self.bpm, "shift": self.shift, "steps": steps_copy}

    def restore(self, snap):
        self.bpm = snap["bpm"]
        self.shift = snap["shift"]
        self.steps = []
        for step in snap["steps"]:
            self.steps.append(dict(step))

    def beats_total(self):
        total = 0
        for step in self.steps:
            total += step["beats"]
        return total
