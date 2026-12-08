"""Transaction log, state snapshots, and reverse replay."""
from domain import DomainError

MAX_SNAPSHOTS = 1024
MAX_ENTRIES = 4096


class JournalLog:
    """Audit entries plus pre-mutation snapshots for deterministic rollback."""

    def __init__(self):
        self.snapshots = []
        self.entries = []

    def reset(self):
        self.snapshots = []
        self.entries = []

    def capture(self, repository):
        if len(self.snapshots) >= MAX_SNAPSHOTS:
            raise DomainError("LIMIT")
        self.snapshots.append(repository.clone())

    def record(self, action, detail):
        if len(self.entries) >= MAX_ENTRIES:
            self.entries.pop(0)
        seq = self.entries[-1]["seq"] + 1 if self.entries else 1
        self.entries.append({"seq": seq, "action": action, "detail": detail})

    def rollback(self, repository, steps):
        if steps < 1 or steps > len(self.snapshots):
            raise DomainError("ROLLBACK")
        target = self.snapshots[-steps]
        del self.snapshots[-steps:]
        repository.restore(target)

    def entry_lines(self, limit):
        """Render the newest audit records without hiding their real sequence."""
        chosen = self.entries[-limit:] if limit < len(self.entries) else self.entries
        lines = [f"JOURNAL entries={len(self.entries)}"]
        for entry in chosen:
            lines.append(f"LOG seq={entry['seq']} action={entry['action']} detail={entry['detail']}")
        return lines
