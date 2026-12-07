"""Stateful mutation engine enforcing catalog policy before each write."""

from domain import (OK, ERR_DUP, ERR_NOTFOUND, ERR_EMPTY, ERR_FULL,
                    Summary, restore)


class OperationEngine:
    """Coordinator between the registry, journal and undo policy."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def apply_add(self, summary):
        """Register a brand-new summary."""
        if self.registry.contains(summary.sid):
            return ERR_DUP
        if not self.journal.push("ADD", summary.snapshot()):
            return ERR_FULL
        self.registry.insert(summary)
        return OK

    def apply_update(self, sid, updates):
        """Patch mutable fields, journaling the whole previous snapshot."""
        current = self.registry.get(sid)
        if current is None:
            return ERR_NOTFOUND
        previous = current.snapshot()
        if not self.journal.push("UPDATE", previous):
            return ERR_FULL
        self.registry.insert(current.changed(updates))
        self.registry.updates += 1
        return OK

    def apply_remove(self, sid):
        """Remove one summary and keep an inverse snapshot."""
        current = self.registry.get(sid)
        if current is None:
            return ERR_NOTFOUND
        if not self.journal.push("REMOVE", current.snapshot()):
            return ERR_FULL
        self.registry.remove(sid)
        return OK

    def apply_rollback(self):
        """Undo the newest mutation; returns (code, sid, op)."""
        entry = self.journal.pop()
        if entry is None:
            return (ERR_EMPTY, "", "")
        op, payload = entry
        if op == "ADD":
            if not self.registry.remove(payload[0]):
                return (ERR_NOTFOUND, payload[0], op)
        elif op == "UPDATE":
            if self.registry.get(payload[0]) is None:
                return (ERR_NOTFOUND, payload[0], op)
            self.registry.insert(restore(payload))
        else:
            if self.registry.contains(payload[0]):
                return (ERR_DUP, payload[0], op)
            self.registry.insert(restore(payload))
        return (OK, payload[0], op)
