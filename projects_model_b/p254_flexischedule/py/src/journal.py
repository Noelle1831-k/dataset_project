"""Mutation journal: pre-state snapshots and deterministic rollback."""

from registry import Repository


def ok(line):
    return {"ok": True, "lines": [line]}


def err(code):
    return {"ok": False, "lines": ["ERR " + code]}


class JournalLog:
    """A stack of complete pre-mutation snapshots."""

    def __init__(self, registry):
        self.registry = registry
        self.entries = []

    def record(self, snapshot):
        self.entries.append(snapshot)

    def depth(self):
        return len(self.entries)

    def rollback(self, steps):
        if steps < 1 or steps > len(self.entries):
            return err("E_RANGE")
        target = self.entries[-steps]
        self.registry.restore(target)
        del self.entries[-steps:]
        return ok("OK ROLLBACK steps=%d remaining=%d" % (steps, self.registry.size()))
