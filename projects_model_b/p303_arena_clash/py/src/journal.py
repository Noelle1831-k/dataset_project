"""Transactional journal: append-only events plus rewind snapshots."""
import copy


class JournalLog:
    def __init__(self):
        self.events = []
        self.snapshots = []

    def record(self, message):
        self.events.append(message)

    def push(self, players, counters):
        self.snapshots.append({
            "players": [player.clone() for player in players],
            "counters": copy.deepcopy(counters),
            "log_len": len(self.events),
        })

    def rewind(self, steps):
        if steps < 1 or steps > len(self.snapshots):
            return None
        snapshot = None
        for _ in range(steps):
            snapshot = self.snapshots.pop()
        self.events = self.events[:snapshot["log_len"]]
        self.record("ROLLBACK steps=" + str(steps))
        return snapshot

    def history_size(self):
        return len(self.events)
