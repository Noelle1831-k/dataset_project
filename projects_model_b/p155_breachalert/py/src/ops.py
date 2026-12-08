"""Stateful register, update, remove, and rollback operations."""
import domain
import lexer
from journal import JournalLog
from registry import Registry

UPDATE_FIELDS = ("asset", "category", "severity", "confidence", "status")


class OperationEngine:
    """Policy-bearing mutation facade over registry and journal modules."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def register(self, parts):
        if len(parts) != 6:
            return ("ERR", "SYNTAX")
        ident, asset, category, sev_text, conf_text = parts[1:]
        if not lexer.is_alnum_token(ident, 12):
            return ("ERR", "ID")
        if not lexer.is_alnum_token(asset, 16):
            return ("ERR", "ASSET")
        if not domain.valid_category(category):
            return ("ERR", "CATEGORY")
        severity = lexer.parse_int(sev_text)
        if severity is None or severity < 1 or severity > 5:
            return ("ERR", "SEVERITY")
        confidence = lexer.parse_int(conf_text)
        if confidence is None or confidence < 0 or confidence > 10000:
            return ("ERR", "CONFIDENCE")
        if self.registry.get(ident) is not None:
            return ("ERR", "DUP")
        finding = domain.build_finding(ident, asset, category, severity,
                                       confidence, 0)
        self.journal.record(self.registry)
        self.registry.add(finding)
        return ("OK", "REGISTER", finding)

    def update(self, parts):
        if len(parts) < 3:
            return ("ERR", "SYNTAX")
        ident = parts[1]
        finding = self.registry.get(ident)
        if finding is None:
            return ("ERR", "NOTFOUND")
        changes = {}
        for token in parts[2:]:
            pair = lexer.parse_assignment(token)
            if pair is None:
                return ("ERR", "ARG")
            key, value = pair
            if key not in UPDATE_FIELDS:
                return ("ERR", "FIELD")
            changes[key] = value
        updated = finding.copy()
        for key, value in changes.items():
            error = self._apply_field(updated, key, value)
            if error is not None:
                return ("ERR", error)
        if not domain.valid_transition(finding.status, updated.status):
            return ("ERR", "TRANSITION")
        updated.score = domain.compute_score(updated.severity, updated.confidence)
        updated.alert = domain.alert_active(updated.severity, updated.confidence)
        self.journal.record(self.registry)
        self.registry.replace(updated, finding.alert)
        return ("OK", "UPDATE", updated)

    def _apply_field(self, finding, key, value):
        if key == "asset":
            if not lexer.is_alnum_token(value, 16):
                return "ASSET"
            finding.asset = value
            return None
        if key == "category":
            if not domain.valid_category(value):
                return "CATEGORY"
            finding.category = value
            return None
        if key == "status":
            if not domain.valid_status(value):
                return "STATUS"
            finding.status = value
            return None
        parsed = lexer.parse_int(value)
        if key == "severity":
            if parsed is None or parsed < 1 or parsed > 5:
                return "SEVERITY"
            finding.severity = parsed
        else:
            if parsed is None or parsed < 0 or parsed > 10000:
                return "CONFIDENCE"
            finding.confidence = parsed
        return None

    def remove(self, parts):
        if len(parts) != 2:
            return ("ERR", "SYNTAX")
        ident = parts[1]
        finding = self.registry.get(ident)
        if finding is None:
            return ("ERR", "NOTFOUND")
        if finding.status not in (domain.STATUS_RESOLVED, domain.STATUS_SUPPRESSED):
            return ("ERR", "STATE")
        self.journal.record(self.registry)
        self.registry.remove(ident)
        return ("OK", "REMOVE", finding)

    def rollback(self, parts):
        if len(parts) != 2:
            return ("ERR", "SYNTAX")
        steps = lexer.parse_int(parts[1])
        if steps is None or steps < 0:
            return ("ERR", "ARG")
        if steps > len(self.journal):
            return ("ERR", "RANGE")
        self.journal.rollback(self.registry, steps)
        return ("OK", "ROLLBACK", steps)
