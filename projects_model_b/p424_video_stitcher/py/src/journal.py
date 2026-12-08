"""Mutation journal with whole-state snapshots for deterministic rollback."""
import copy
MAX_JOURNAL = 256
class JournalLog:
    """LIFO undo store; each entry is the state before one mutation."""
    def __init__(self):
        self.snapshots = []
        self.labels = []
    def capture(self, repo, label):
        if len(self.snapshots) == MAX_JOURNAL:
            self.snapshots.pop(0)
            self.labels.pop(0)
        self.snapshots.append(copy.deepcopy(repo))
        self.labels.append(label)
    def rollback(self, repo, steps):
        if steps < 1:
            return None, "ERR ARG"
        if steps > len(self.snapshots):
            return None, "ERR RANGE"
        target = self.snapshots[-steps]
        del self.snapshots[-steps:]
        del self.labels[-steps:]
        repo.restore(target)
        return "OK ROLLBACK steps=%d remaining=%d" % (steps, len(self.snapshots)), None
    def size(self):
        return len(self.snapshots)
