"""Mutation journal with snapshot replay for ROLLBACK."""

from domain import MAX_HISTORY, restore_entry

ADD = "ADD"
UPDATE = "UPDATE"
REMOVE = "REMOVE"


class JournalLog:
    """Append-only history of reversible mutations."""

    def __init__(self, limit=MAX_HISTORY):
        self.records = []
        self.limit = limit
        self.replayed = 0

    def record(self, kind, sid, prior, prior_seq):
        """Store one undo frame and trim the oldest when over capacity."""
        self.records.append({
            "kind": kind,
            "sid": sid,
            "prior": prior,
            "seq": prior_seq,
        })
        if len(self.records) > self.limit:
            self.records.pop(0)

    def size(self):
        """Number of undoable mutations."""
        return len(self.records)

    def peek(self):
        """Kind of the most recent mutation, or None."""
        if not self.records:
            return None
        return self.records[-1]["kind"]

    def rollback(self, registry, count):
        """Undo up to count frames; returns the number applied."""
        applied = 0
        while applied < count and self.records:
            frame = self.records.pop()
            kind = frame["kind"]
            sid = frame["sid"]
            if kind == ADD:
                registry.remove(sid)
            elif kind == UPDATE:
                registry.replace(restore_entry(frame["prior"]), frame["seq"])
            elif kind == REMOVE:
                registry.add(restore_entry(frame["prior"]), frame["seq"])
            applied += 1
        self.replayed += applied
        registry.counters["rollback"] = self.replayed
        return applied

    def summary(self):
        """One-line diagnostic describing retained history."""
        return "JOURNAL size=%d limit=%d last=%s" % (
            len(self.records), self.limit, self.peek() or "none",
        )
