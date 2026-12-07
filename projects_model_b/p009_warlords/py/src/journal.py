"""Mutation journal storing entity snapshots for reverse replay."""
from domain import restore_warlord

JOURNAL_LIMIT = 1024


class Journal:
    def __init__(self, limit=JOURNAL_LIMIT):
        self.entries = []
        self.limit = limit

    def _push(self, entry):
        if len(self.entries) >= self.limit:
            self.entries.pop(0)
        self.entries.append(entry)

    def record_register(self, ident):
        self._push({"kind": "REGISTER", "ident": ident})

    def record_single(self, entity):
        self._push({"kind": "SINGLE", "before": entity.snapshot()})

    def record_pair(self, first, second):
        self._push({
            "kind": "PAIR",
            "first": first.snapshot(),
            "second": second.snapshot(),
        })

    def size(self):
        return len(self.entries)

    def replay(self, registry, steps):
        """Undo snapshots in strict LIFO order."""
        for _ in range(steps):
            entry = self.entries.pop()
            if entry["kind"] == "REGISTER":
                registry.remove(entry["ident"])
            elif entry["kind"] == "SINGLE":
                registry.replace(restore_warlord(entry["before"]))
            else:
                registry.replace(restore_warlord(entry["first"]))
                registry.replace(restore_warlord(entry["second"]))
        return steps
