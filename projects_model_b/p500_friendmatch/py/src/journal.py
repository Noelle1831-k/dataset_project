"""Mutation journal and newest-first rollback support."""
from domain import clone_profile


class JournalLog:
    """Bounded history of reversible profile mutations."""

    def __init__(self):
        self.entries = []

    def record(self, kind, pid, before=None):
        """Append a mutation entry with its prior profile snapshot."""
        if len(self.entries) >= 10000:
            self.entries.pop(0)
        self.entries.append({
            "kind": kind,
            "pid": pid,
            "before": clone_profile(before),
        })

    def depth(self):
        return len(self.entries)

    def pop(self):
        """Remove and return the newest entry, or None."""
        if not self.entries:
            return None
        return self.entries.pop()

    def peek(self):
        if not self.entries:
            return None
        return self.entries[-1]

    def clear(self):
        self.entries = []


def replay_entry(entry, registry):
    """Apply one inverse journal action to a registry."""
    before = entry["before"]
    if before is None:
        registry.remove(entry["pid"])
    else:
        registry.replace(clone_profile(before))
