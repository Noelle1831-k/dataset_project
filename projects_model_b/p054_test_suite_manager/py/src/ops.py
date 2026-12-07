"""Stateful domain operations with policy checks and journaling."""

import domain
import lexer


class OpsError(Exception):
    """Command-level failure carrying a stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class OperationEngine:
    """Applies validated mutations to a registry through a journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _require(self, case_id):
        case = self.registry.get(case_id)
        if case is None:
            raise OpsError("NOTFOUND")
        return case

    def create(self, args):
        """Register a new PENDING case after full validation."""
        if len(args) != 4:
            raise OpsError("SYNTAX")
        case = domain.build_case(args[0], args[1], args[2], args[3])
        if self.registry.get(case.case_id) is not None:
            raise OpsError("DUP")
        self.journal.push(self.registry.snapshot())
        self.registry.add(case)
        return ["OK CREATE %s %s p=%d dur=%d"
                % (case.case_id, case.suite, case.priority, case.duration_ms)]

    def update(self, args):
        """Record an execution result and bump the attempt counter."""
        if len(args) != 3:
            raise OpsError("SYNTAX")
        case = self._require(args[0])
        status = domain.decode_status(args[1])
        duration = lexer.decode_int(args[2], 0, domain.DURATION_MAX)
        self.journal.push(self.registry.snapshot())
        case.status = status
        case.duration_ms = duration
        case.attempts += 1
        return ["OK UPDATE %s %s dur=%d attempts=%d"
                % (case.case_id, case.status, case.duration_ms, case.attempts)]

    def remove(self, args):
        """Delete a case from the registry."""
        if len(args) != 1:
            raise OpsError("SYNTAX")
        case = self._require(args[0])
        self.journal.push(self.registry.snapshot())
        self.registry.remove(case.case_id)
        return ["OK REMOVE %s total=%d" % (case.case_id, self.registry.total())]

    def rollback(self, args):
        """Rewind the last `n` mutations, restoring exact prior state."""
        if len(args) != 1:
            raise OpsError("SYNTAX")
        steps = lexer.decode_int(args[0], 1, domain.JOURNAL_LIMIT)
        if self.journal.is_empty():
            raise OpsError("EMPTY")
        if steps > self.journal.length():
            raise OpsError("RANGE")
        state = self.journal.rewind(steps)
        self.registry.restore(state)
        return ["OK ROLLBACK %d total=%d" % (steps, self.registry.total())]
