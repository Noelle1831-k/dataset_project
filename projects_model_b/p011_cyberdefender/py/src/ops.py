"""Stateful mutation handlers, transition policy and alert triggers."""
from typing import List

import domain
from journal import JournalLog
from lexer import LexError, parse_id, parse_pairs, parse_source, parse_uint, require_fields
from registry import Registry

class OperationEngine:
    """Owns the live registry and the undo journal."""

    def __init__(self) -> None:
        self.registry = Registry()
        self.journal = JournalLog()

    def _status(self, token: str) -> str:
        try:
            return domain.parse_status(token)
        except ValueError:
            raise LexError("ARG")

    def handle_register(self, args: List[str]) -> List[str]:
        """Create a new OPEN threat from four required key=value fields."""
        pairs = parse_pairs(args, {"id", "severity", "confidence", "source"})
        require_fields(pairs, ("id", "severity", "confidence", "source"))
        tid = parse_id(pairs["id"])
        if self.registry.has(tid):
            raise LexError("EXISTS")
        severity = parse_uint(pairs["severity"], 1, 5)
        confidence = parse_uint(pairs["confidence"], 0, 10000)
        source = parse_source(pairs["source"])
        threat = domain.make_threat(tid, severity, confidence, source)
        self.registry.add(threat)
        lines = ["OK REGISTERED id=%s risk=%d status=%s"
                 % (tid, threat.risk(), threat.status)]
        if domain.should_alert(threat):
            lines.append(domain.alert_line(threat))
        return lines

    def handle_update(self, args: List[str]) -> List[str]:
        """Patch one record; reject illegal status transitions."""
        if not args:
            raise LexError("ARG")
        tid = parse_id(args[0])
        pairs = parse_pairs(args[1:], {"status", "severity", "confidence", "source"})
        if not pairs:
            raise LexError("ARG")
        old = self.registry.get(tid)
        if old is None:
            raise LexError("NOTFOUND")
        fresh = old.copy()
        if "status" in pairs:
            wanted = self._status(pairs["status"])
            if not domain.transition_allowed(old.status, wanted):
                raise LexError("TRANSITION")
            fresh.status = wanted
        if "severity" in pairs:
            fresh.severity = parse_uint(pairs["severity"], 1, 5)
        if "confidence" in pairs:
            fresh.confidence = parse_uint(pairs["confidence"], 0, 10000)
        if "source" in pairs:
            fresh.source = parse_source(pairs["source"])
        if (fresh.status == old.status and fresh.severity == old.severity
                and fresh.confidence == old.confidence and fresh.source == old.source):
            return ["OK UNCHANGED id=%s risk=%d status=%s revision=%d"
                    % (tid, fresh.risk(), fresh.status, old.revision)]
        self.journal.record_restore(old)
        fresh.revision = old.revision + 1
        self.registry.put(fresh)
        lines = ["OK UPDATED id=%s risk=%d status=%s revision=%d"
                 % (tid, fresh.risk(), fresh.status, fresh.revision)]
        if domain.should_alert(fresh):
            lines.append(domain.alert_line(fresh))
        return lines

    def handle_remove(self, args: List[str]) -> List[str]:
        """Delete a record after journaling its final image."""
        if not args:
            raise LexError("ARG")
        if len(args) > 1:
            raise LexError("SYNTAX")
        tid = parse_id(args[0])
        old = self.registry.get(tid)
        if old is None:
            raise LexError("NOTFOUND")
        self.journal.record_delete(old)
        self.registry.remove(tid)
        return ["OK REMOVED id=%s" % tid]

    def handle_rollback(self, args: List[str]) -> List[str]:
        """Replay inverse operations, newest first."""
        if len(args) > 1:
            raise LexError("SYNTAX")
        steps = 1 if not args else parse_uint(args[0], 1, 50)
        if self.journal.depth() == 0:
            raise LexError("EMPTY")
        applied, remaining = self.journal.rollback(self.registry, steps)
        return ["OK ROLLBACK applied=%d remaining=%d" % (applied, remaining)]
