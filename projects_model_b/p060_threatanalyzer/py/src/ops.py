"""Stateful threat operations and rollback policy."""
from domain import ALERT_RISK, apply_field, copy_threat, make_threat
from journal import JournalLog
from lexer import LexError, parse_int
from registry import Registry

class OperationEngine:
    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def register(self, fields):
        allowed = {"id", "severity", "confidence", "source", "category", "status"}
        if set(fields) - allowed:
            raise LexError("syntax")
        threat = make_threat(fields)
        self.registry.add(threat)
        self.journal.record("add", None, copy_threat(threat))
        return [f"OK register id={threat.id} risk={threat.risk()}"]

    def update(self, fields):
        if "id" not in fields:
            raise LexError("arg")
        threat_id = fields["id"]
        current = self.registry.get(threat_id)
        if current is None:
            raise LexError("not_found")
        if current.status == "closed":
            raise LexError("locked")
        changes = {key: value for key, value in fields.items() if key != "id"}
        if not changes:
            raise LexError("arg")
        updated = copy_threat(current)
        for key, value in changes.items():
            if key not in {"severity", "confidence", "status", "source", "category"}:
                raise LexError("syntax")
            apply_field(updated, key, value)
        self.registry.put(updated)
        if updated != current:
            self.journal.record("update", current, copy_threat(updated))
        return [f"OK update id={updated.id} risk={updated.risk()}"]

    def remove(self, fields):
        if set(fields) != {"id"}:
            raise LexError("arg")
        current = self.registry.get(fields["id"])
        if current is None:
            raise LexError("not_found")
        self.registry.remove(current.id)
        self.journal.record("remove", copy_threat(current), None)
        return [f"OK remove id={current.id}"]

    def rollback(self, fields):
        if set(fields) != {"steps"}:
            raise LexError("arg")
        steps = parse_int(fields["steps"], 1, 100000)
        if self.journal.count() == 0:
            raise LexError("empty")
        if steps > self.journal.count():
            raise LexError("range")
        for entry in self.journal.rewind(steps):
            if entry.kind == "add":
                self.registry.remove(entry.after.id)
            else:
                self.registry.put(copy_threat(entry.before))
        return [f"OK rollback undone={steps} threats={self.registry.count()} journal={self.journal.count()}"]
