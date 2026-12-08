from dataclasses import dataclass


@dataclass
class Entry:
    job_id: str
    before: dict
    action: str


class JournalLog:
    def __init__(self):
        self.entries = []

    def record(self, job_id, before, action):
        snapshot = None if before is None else dict(before)
        self.entries.append(Entry(job_id, snapshot, action))

    def count_for(self, job_id):
        total = 0
        for entry in self.entries:
            if entry.job_id == job_id:
                total += 1
        return total

    def take(self, job_id, steps):
        indexes = []
        for index, entry in enumerate(self.entries):
            if entry.job_id == job_id:
                indexes.append(index)
        if len(indexes) < steps:
            return False, None
        selected = indexes[-steps:]
        before = self.entries[selected[0]].before
        for index in reversed(selected):
            self.entries.pop(index)
        return True, before

    def actions_for(self, job_id):
        return [entry.action for entry in self.entries if entry.job_id == job_id]
