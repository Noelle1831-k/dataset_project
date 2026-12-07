"""Stateful mutations, policy thresholds and alert triggers."""

from lexer import ParseError, decode_id, decode_int, decode_name, require_keys
from domain import (
    DUR_MAX, MAX_HISTORY, SEV_MAX, SEV_MIN, is_high_severity, make_entry,
)
from journal import ADD, REMOVE, UPDATE


class OperationEngine:
    """Applies LOG / UPDATE / REMOVE / ROLLBACK against registry + journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def handle_log(self, fields):
        """Create an entry and emit a high-severity alert when warranted."""
        require_keys(fields, ("id", "patient", "symptom", "severity", "duration"))
        sid = decode_id(fields["id"])
        patient = decode_name(fields["patient"])
        symptom = decode_name(fields["symptom"])
        severity = decode_int(fields["severity"], SEV_MIN, SEV_MAX)
        duration = decode_int(fields["duration"], 0, DUR_MAX)
        if self.registry.has(sid):
            raise ParseError("DUP_ID")
        if self.registry.full():
            raise ParseError("LIMIT")
        entry = make_entry(sid, patient, symptom, severity, duration)
        self.journal.record(ADD, sid, None, None)
        self.registry.add(entry)
        lines = ["OK LOG %s %d %d" % (sid, severity, duration)]
        if is_high_severity(severity):
            lines.append("ALERT %s sev=%d" % (sid, severity))
        return lines

    def handle_update(self, fields):
        """Mutate severity and/or duration, bumping the revision counter."""
        require_keys(fields, ("id",), ("severity", "duration"))
        sid = decode_id(fields["id"])
        if "severity" not in fields and "duration" not in fields:
            raise ParseError("SYNTAX")
        prior = self.registry.lookup(sid)
        if prior is None:
            raise ParseError("NOT_FOUND")
        severity = prior.severity
        duration = prior.duration
        if "severity" in fields:
            severity = decode_int(fields["severity"], SEV_MIN, SEV_MAX)
        if "duration" in fields:
            duration = decode_int(fields["duration"], 0, DUR_MAX)
        updated = make_entry(
            prior.sid, prior.patient, prior.symptom, severity, duration,
        )
        updated.rev = prior.rev + 1
        self.journal.record(UPDATE, sid, prior.snapshot(), self.registry.seq_of(sid))
        self.registry.replace(updated, self.registry.seq_of(sid))
        lines = ["OK UPDATE %s %d %d %d" % (sid, severity, duration, updated.rev)]
        if is_high_severity(severity):
            lines.append("ALERT %s sev=%d" % (sid, severity))
        return lines

    def handle_remove(self, fields):
        """Delete an entry, keeping its snapshot for rollback."""
        require_keys(fields, ("id",))
        sid = decode_id(fields["id"])
        prior = self.registry.lookup(sid)
        if prior is None:
            raise ParseError("NOT_FOUND")
        self.journal.record(REMOVE, sid, prior.snapshot(), self.registry.seq_of(sid))
        self.registry.remove(sid)
        return ["OK REMOVE %s" % sid]

    def handle_rollback(self, fields):
        """Replay the journal backwards by n frames."""
        require_keys(fields, ("n",))
        count = decode_int(fields["n"], 1, MAX_HISTORY)
        if self.journal.size() == 0:
            raise ParseError("EMPTY")
        applied = self.journal.rollback(self.registry, count)
        return ["OK ROLLBACK %d" % applied]
