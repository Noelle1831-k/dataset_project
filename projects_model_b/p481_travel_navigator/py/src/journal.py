"""Append-only mutation journal and deterministic snapshot replay."""
from domain import Route

OP_ADD = "ADD"
OP_UPDATE = "UPDATE"
OP_REMOVE = "REMOVE"


class JournalLog:
    """Stores compact operation snapshots and replays them on demand."""

    def __init__(self):
        self.entries = []

    def version(self):
        return len(self.entries)

    def record_add(self, route):
        self.entries.append((OP_ADD, route.clone()))

    def record_update(self, route):
        self.entries.append((OP_UPDATE, route.clone()))

    def record_remove(self, rid):
        self.entries.append((OP_REMOVE, rid))

    def restore(self, registry, target):
        """Rebuild the registry from the first target operation snapshots."""
        if target < 0 or target > len(self.entries):
            return "ERR VERSION"
        rebuilt = {}
        for operation, payload in self.entries[:target]:
            if operation == OP_REMOVE:
                rebuilt.pop(payload, None)
            else:
                if isinstance(payload, Route):
                    rebuilt[payload.rid] = payload.clone()
        registry.replace_all(rebuilt)
        self.entries = self.entries[:target]
        return None

    def last_operation(self):
        if not self.entries:
            return "EMPTY"
        return self.entries[-1][0]
