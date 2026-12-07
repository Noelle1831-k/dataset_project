"""Transaction journal, snapshot stack and rewind selection."""


class Journal:
    """Keeps readable events separately from state snapshots."""

    def __init__(self):
        self.reset()

    def reset(self):
        self.events = []
        self.history = []
        self.sequence = 0

    def record(self, turn, action, detail):
        self.sequence += 1
        self.events.append({
            "seq": self.sequence, "turn": turn,
            "action": action, "detail": detail,
        })

    def push(self, snapshot):
        self.history.append(snapshot)

    def rewind(self, steps):
        """Return the snapshot before the last `steps` mutations."""
        if steps < 1 or steps > len(self.history):
            return None
        index = len(self.history) - steps
        chosen = self.history[index]
        self.history = self.history[:index]
        return chosen

    def recent(self, limit=3):
        if limit <= 0 or not self.events:
            return []
        return self.events[-limit:]
