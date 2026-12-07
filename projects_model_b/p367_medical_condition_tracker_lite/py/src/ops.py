"""Stateful mutation policies for conditions and symptom observations."""

from domain import MAX_SYMPTOMS, add_symptom, build_condition
from journal import JournalLog
from registry import Registry


class OperationEngine:
    """Applies validated domain mutations to a registry and journal."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def register(self, identifier, name, severity, duration):
        if self.registry.contains(identifier):
            return False, ["ERR CONFLICT"]
        if not self.journal.has_capacity():
            return False, ["ERR RANGE"]
        record = build_condition(identifier, name, severity, duration)
        if record is None:
            return False, ["ERR RANGE"]
        self.registry.insert(record)
        self.journal.record("REGISTER", identifier, None)
        lines = [
            "OK REGISTERED id=%s severity=%d duration=%d band=%s"
            % (record.id, record.severity, record.duration, record.band())
        ]
        if record.severity >= 7:
            lines.append("ALERT id=%s band=HIGH severity=%d" % (record.id, record.severity))
        return True, lines

    def update(self, identifier, severity, duration):
        current = self.registry.get(identifier)
        if current is None:
            return False, ["ERR NOT_FOUND"]
        if not self.journal.has_capacity():
            return False, ["ERR RANGE"]
        updated = current.clone()
        updated.severity = severity
        updated.duration = duration
        updated.updates += 1
        self.journal.record("UPDATE", identifier, current)
        self.registry.replace(updated)
        lines = [
            "OK UPDATED id=%s severity=%d duration=%d band=%s"
            % (updated.id, updated.severity, updated.duration, updated.band())
        ]
        if updated.severity >= 7:
            lines.append("ALERT id=%s band=HIGH severity=%d" % (updated.id, updated.severity))
        return True, lines

    def log(self, identifier, symptom, severity, minutes):
        current = self.registry.get(identifier)
        if current is None:
            return False, ["ERR NOT_FOUND"]
        if len(current.symptoms) >= MAX_SYMPTOMS:
            return False, ["ERR RANGE"]
        if not self.journal.has_capacity():
            return False, ["ERR RANGE"]
        updated = current.clone()
        add_symptom(updated, symptom, severity, minutes)
        self.journal.record("LOG", identifier, current)
        self.registry.replace(updated)
        return True, ["OK LOGGED id=%s symptom=%s logs=%d" % (identifier, symptom, len(updated.symptoms))]

    def remove(self, identifier):
        current = self.registry.get(identifier)
        if current is None:
            return False, ["ERR NOT_FOUND"]
        if not self.journal.has_capacity():
            return False, ["ERR RANGE"]
        self.journal.record("REMOVE", identifier, current)
        self.registry.remove(identifier)
        return True, ["OK REMOVED id=%s" % identifier]

    def rollback(self, steps):
        error = self.journal.rewind(self.registry, steps)
        if error is not None:
            return False, [error]
        return True, [
            "OK ROLLBACK steps=%d remaining=%d active=%d"
            % (steps, self.journal.count(), self.registry.count())
        ]
