"""Transactional journal: create/answer records plus rollback replay."""


class JournalEntry:
    """One mutation: either an exercise creation or an answer snapshot."""

    def __init__(self, kind, eid, snapshot=None, latency_size=0):
        self.kind = kind
        self.eid = eid
        self.snapshot = snapshot
        self.latency_size = latency_size


class JournalLog:
    """Append-only log of reversible mutations."""

    def __init__(self):
        self.entries = []

    def record_create(self, eid):
        self.entries.append(JournalEntry("create", eid))

    def record_answer(self, eid, snapshot, latency_size):
        self.entries.append(JournalEntry("answer", eid, snapshot, latency_size))

    def length(self):
        return len(self.entries)

    def last_kind(self):
        if not self.entries:
            return "none"
        return self.entries[-1].kind

    def replay_rollback(self, registry, steps):
        """Pop `steps` records and restore the state captured before each."""
        for _ in range(steps):
            entry = self.entries.pop()
            if entry.kind == "create":
                registry.remove(entry.eid)
                continue
            registry.truncate_latency(entry.latency_size)
            restored = entry.snapshot.clone()
            registry.items[restored.eid] = restored
        return steps
