"""Stateful command operations and mutation policy."""
from domain import Record, clone_record, adjust_severity
from lexer import ascii_id, ascii_word, parse_int
from journal import Journal

class OperationEngine:
    def __init__(self, registry):
        self.registry = registry
        self.journal = Journal()
    def log(self, args):
        if len(args) != 4:
            return ["ERR SYNTAX"]
        rid = ascii_id(args[0])
        symptom = ascii_word(args[1])
        severity = parse_int(args[2], 0, 100)
        day = parse_int(args[3], 1, 366)
        if None in (rid, symptom, severity, day):
            return ["ERR ARG"]
        if self.registry.has(rid):
            return ["ERR DUP"]
        record = Record(rid, symptom, severity, day)
        self.registry.add(record)
        self.journal.record("LOG", rid, None)
        return [f"OK LOG id={rid} count={self.registry.count()}"]
    def update(self, args):
        if len(args) != 2:
            return ["ERR SYNTAX"]
        rid = ascii_id(args[0])
        severity = parse_int(args[1], 0, 100)
        if rid is None or severity is None:
            return ["ERR ARG"]
        old = self.registry.get(rid)
        if old is None:
            return ["ERR NOT_FOUND"]
        self.journal.record("UPDATE", rid, clone_record(old))
        adjust_severity(old, severity)
        return [f"OK UPDATE id={rid} severity={severity} revisions={old.revisions}"]
    def remove(self, args):
        if len(args) != 1:
            return ["ERR SYNTAX"]
        rid = ascii_id(args[0])
        if rid is None:
            return ["ERR ARG"]
        old = self.registry.get(rid)
        if old is None:
            return ["ERR NOT_FOUND"]
        self.journal.record("REMOVE", rid, clone_record(old))
        self.registry.remove(rid)
        return [f"OK REMOVE id={rid} count={self.registry.count()}"]
    def inspect(self, args):
        if len(args) != 1:
            return ["ERR SYNTAX"]
        rid = ascii_id(args[0])
        if rid is None:
            return ["ERR ARG"]
        record = self.registry.get(rid)
        if record is None:
            return ["ERR NOT_FOUND"]
        return [f"OK INSPECT id={record.rid} symptom={record.symptom} severity={record.severity} day={record.day} revisions={record.revisions}"]
    def rollback(self, args):
        if len(args) != 1:
            return ["ERR SYNTAX"]
        steps = parse_int(args[0], 1, 100)
        if steps is None:
            return ["ERR ARG"]
        undone = self.journal.undo(self.registry, steps)
        return [f"OK ROLLBACK undone={undone} count={self.registry.count()}"]
