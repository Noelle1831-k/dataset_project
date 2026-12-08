"""Stateful operations: registration, updates, containment, rollback."""
import domain
import lexer
import metrics
import search
from journal import JournalLog
from registry import Registry

ALLOWED = {
    "REGISTER": ("id", "channel", "severity", "confidence", "bytes"),
    "UPDATE": ("id", "severity", "confidence", "bytes"),
    "CONTAIN": ("id", "mode"),
    "FILTER": ("channel", "status", "min_score", "max_score", "sort", "limit"),
    "INSPECT": ("id",),
    "ROLLBACK": ("steps",),
    "REPORT": ("channel",),
}
MODE_WORDS = ("BLOCK", "QUARANTINE", "CLEAR")
SORT_WORDS = ("SCORE", "ID", "BYTES")


def accept_fields(command, fields):
    """Reject keys the command does not declare."""
    allowed = ALLOWED[command]
    for key, _ in fields:
        if key not in allowed:
            return "ERR UNKNOWN_FIELD"
    return None


class OperationEngine:
    """Coordinator binding the repository, journal and output rules."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def _ident(self, table):
        raw = table.get("id")
        if raw is None:
            return None, "ERR MISSING_FIELD"
        return lexer.check_id(raw)

    def _int(self, table, key, low, high, fallback=None):
        raw = table.get(key)
        if raw is None:
            if fallback is None:
                return None, "ERR MISSING_FIELD"
            return fallback, None
        return lexer.decode_int(raw, low, high)

    def register(self, fields):
        """Create one signal and apply automatic containment."""
        err = accept_fields("REGISTER", fields)
        if err:
            return [err]
        table = lexer.field_map(fields)
        ident, err = self._ident(table)
        if err:
            return [err]
        if self.registry.has(ident):
            return ["ERR DUPLICATE"]
        channel, err = self._enum(table, "channel", domain.CHANNELS)
        if err:
            return [err]
        severity, err = self._int(table, "severity", 0, domain.SEVERITY_MAX)
        if err:
            return [err]
        confidence, err = self._int(table, "confidence", 0, domain.CONFIDENCE_MAX)
        if err:
            return [err]
        nbytes, err = self._int(table, "bytes", 0, domain.BYTES_MAX, 0)
        if err:
            return [err]
        entity, err = domain.build_entity(ident, channel, severity, confidence, nbytes)
        if err:
            return [err]
        score = entity.score()
        entity.status, auto = domain.auto_status(score, entity.status)
        self.journal.record(self.registry.snapshot())
        self.registry.add(entity)
        if auto:
            self.registry.note_auto_block()
        return [f"OK REGISTER id={entity.ident} score={score} "
                f"status={entity.status} auto={auto}"]

    def _enum(self, table, key, allowed):
        raw = table.get(key)
        if raw is None:
            return None, "ERR MISSING_FIELD"
        return lexer.decode_enum(raw, allowed)

    def update(self, fields):
        """Revise mutable metrics and re-run the auto-block policy."""
        err = accept_fields("UPDATE", fields)
        if err:
            return [err]
        table = lexer.field_map(fields)
        ident, err = self._ident(table)
        if err:
            return [err]
        entity = self.registry.get(ident)
        if entity is None:
            return ["ERR NOT_FOUND"]
        if not any(key in table for key in ("severity", "confidence", "bytes")):
            return ["ERR MISSING_FIELD"]
        severity = entity.severity
        if "severity" in table:
            severity, err = lexer.decode_int(table["severity"], 0, domain.SEVERITY_MAX)
            if err:
                return [err]
        confidence = entity.confidence
        if "confidence" in table:
            confidence, err = lexer.decode_int(table["confidence"], 0, domain.CONFIDENCE_MAX)
            if err:
                return [err]
        nbytes = entity.nbytes
        if "bytes" in table:
            nbytes, err = lexer.decode_int(table["bytes"], 0, domain.BYTES_MAX)
            if err:
                return [err]
        self.journal.record(self.registry.snapshot())
        entity.severity = severity
        entity.confidence = confidence
        entity.nbytes = nbytes
        score = entity.score()
        entity.status, auto = domain.auto_status(score, entity.status)
        self.registry.total_updates += 1
        if auto:
            self.registry.note_auto_block()
        return [f"OK UPDATE id={entity.ident} score={score} "
                f"status={entity.status} auto={auto}"]

    def contain(self, fields):
        """Switch a signal between active, quarantine, blocked and cleared."""
        err = accept_fields("CONTAIN", fields)
        if err:
            return [err]
        table = lexer.field_map(fields)
        ident, err = self._ident(table)
        if err:
            return [err]
        entity = self.registry.get(ident)
        if entity is None:
            return ["ERR NOT_FOUND"]
        mode, err = self._enum(table, "mode", MODE_WORDS)
        if err:
            return [err]
        wanted = domain.target_status(mode)
        score = entity.score()
        if score < domain.policy_floor(wanted):
            return ["ERR POLICY_DENIED"]
        if entity.status == wanted:
            return ["ERR STATE_CONFLICT"]
        self.journal.record(self.registry.snapshot())
        entity.status = wanted
        return [f"OK CONTAIN id={entity.ident} status={wanted} score={score}"]

    def inspect(self, fields):
        """Render the full public view of a single signal."""
        err = accept_fields("INSPECT", fields)
        if err:
            return [err]
        table = lexer.field_map(fields)
        ident, err = self._ident(table)
        if err:
            return [err]
        entity = self.registry.get(ident)
        if entity is None:
            return ["ERR NOT_FOUND"]
        return [f"OK INSPECT id={entity.ident} channel={entity.channel} "
                f"severity={entity.severity} confidence={entity.confidence} "
                f"score={entity.score()} status={entity.status} bytes={entity.nbytes}"]

    def rollback(self, fields):
        """Restore the state that preceded the last N mutations."""
        err = accept_fields("ROLLBACK", fields)
        if err:
            return [err]
        table = lexer.field_map(fields)
        steps, err = self._int(table, "steps", 1, 64)
        if err:
            return [err]
        target = self.journal.rollback(steps)
        if target is None:
            return ["ERR INSUFFICIENT_HISTORY"]
        self.registry.restore(target)
        return [f"OK ROLLBACK steps={steps} entities={self.registry.size()}"]

    def filter(self, fields):
        """Predicate scan with deterministic multi-key ordering."""
        err = accept_fields("FILTER", fields)
        if err:
            return [err]
        table = lexer.field_map(fields)
        crit = {"channel": None, "status": None}
        if "channel" in table:
            crit["channel"], err = lexer.decode_enum(table["channel"], domain.CHANNELS)
            if err:
                return [err]
        if "status" in table:
            crit["status"], err = lexer.decode_enum(table["status"], domain.STATUSES)
            if err:
                return [err]
        crit["min_score"], err = self._int(table, "min_score", 0, 100, 0)
        if err:
            return [err]
        crit["max_score"], err = self._int(table, "max_score", 0, 100, 100)
        if err:
            return [err]
        if crit["min_score"] > crit["max_score"]:
            return ["ERR BAD_ARG"]
        sort_mode = "score"
        if "sort" in table:
            sort_mode, err = lexer.decode_enum(table["sort"], SORT_WORDS)
            if err:
                return [err]
            sort_mode = sort_mode.lower()
        limit, err = self._int(table, "limit", 0, 1000, 0)
        if err:
            return [err]
        rows = search.select_rows(self.registry.entities(), crit, sort_mode, limit)
        lines = [f"OK FILTER count={len(rows)}"]
        for entity in rows:
            lines.append(f"ROW id={entity.ident} channel={entity.channel} "
                         f"score={entity.score()} status={entity.status} "
                         f"bytes={entity.nbytes}")
        return lines

    def report(self, fields):
        """Aggregate statistics for one channel or the whole registry."""
        err = accept_fields("REPORT", fields)
        if err:
            return [err]
        table = lexer.field_map(fields)
        scope = "ALL"
        rows = self.registry.entities()
        if "channel" in table:
            channel, err = lexer.decode_enum(table["channel"], domain.CHANNELS)
            if err:
                return [err]
            scope = channel
            rows = [entity for entity in rows if entity.channel == channel]
        return [metrics.report_line(rows, scope)]
