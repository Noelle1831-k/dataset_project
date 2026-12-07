"""Threat lifecycle mutations and validation outcomes."""

from parser import STATUS_DETECTED, STATUS_QUARANTINED, STATUS_REMOVED


class Mutations:
    def __init__(self, store, history):
        self.store = store
        self.history = history

    def scan(self, ident, name, severity, size):
        if self.store.contains(ident):
            return "ERR EXISTS"
        self.store.add(ident, name, severity, size)
        self.history.record_create(ident)
        return "OK SCAN " + ident

    def update(self, ident, severity, size):
        threat = self.store.get(ident)
        if threat is None:
            return "ERR NOT_FOUND"
        if threat.status == STATUS_REMOVED:
            return "ERR TRANSITION"
        self.history.record_change(threat)
        threat.severity = severity
        threat.size = size
        return "OK UPDATE " + ident + " " + str(severity) + " " + str(size)

    def isolate(self, ident):
        threat = self.store.get(ident)
        if threat is None:
            return "ERR NOT_FOUND"
        if threat.status != STATUS_DETECTED:
            return "ERR TRANSITION"
        self.history.record_change(threat)
        threat.status = STATUS_QUARANTINED
        return "OK ISOLATE " + ident

    def purge(self, ident):
        threat = self.store.get(ident)
        if threat is None:
            return "ERR NOT_FOUND"
        if threat.status == STATUS_REMOVED:
            return "ERR TRANSITION"
        self.history.record_change(threat)
        threat.status = STATUS_REMOVED
        return "OK PURGE " + ident

    def undo(self, count):
        if not self.history.can_undo(count):
            return "ERR UNDO_RANGE"
        self.history.undo(self.store, count)
        return "OK UNDO " + str(count)
