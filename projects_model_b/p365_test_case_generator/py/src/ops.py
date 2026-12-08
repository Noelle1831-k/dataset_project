import lexer
import domain
from registry import Registry
from journal import JournalLog


class OperationEngine:
    """Stateful mutation policy with snapshot-before-change semantics."""

    def __init__(self):
        self.reg = Registry()
        self.journal = JournalLog()

    def define(self, fields):
        lexer.require_fields(fields, ("suite", "kind", "cases", "coverage"))
        sid = lexer.parse_id(fields["suite"])
        if self.reg.has(sid):
            raise domain.DomainError("ARG")
        suite = domain.build_suite(
            sid, fields["kind"],
            lexer.parse_int(fields["cases"], 1, 100000),
            lexer.parse_int(fields["coverage"], 0, 10000))
        self.journal.record(self.reg.snapshot(), "DEFINE " + sid)
        self.reg.add(suite)
        return ["OK DEFINE %s total=%d" % (sid, self.reg.count())]

    def update(self, fields):
        lexer.require_subset(fields, ("suite", "cases", "coverage"))
        if "suite" not in fields or len(fields) == 1:
            raise lexer.LexError("SYNTAX")
        sid = lexer.parse_id(fields["suite"])
        suite = self.reg.get(sid)
        if suite is None:
            raise domain.DomainError("NOT_FOUND")
        cases = lexer.parse_int(fields["cases"], 1, 100000) if "cases" in fields else None
        coverage = lexer.parse_int(fields["coverage"], 0, 10000) if "coverage" in fields else None
        self.journal.record(self.reg.snapshot(), "UPDATE " + sid)
        domain.update_suite(suite, cases, coverage)
        return ["OK UPDATE %s cases=%d coverage=%d" % (sid, suite.cases, suite.coverage)]

    def remove(self, fields):
        lexer.require_fields(fields, ("suite",))
        sid = lexer.parse_id(fields["suite"])
        if not self.reg.has(sid):
            raise domain.DomainError("NOT_FOUND")
        self.journal.record(self.reg.snapshot(), "REMOVE " + sid)
        self.reg.remove(sid)
        return ["OK REMOVE %s total=%d" % (sid, self.reg.count())]

    def rollback(self, fields):
        lexer.require_fields(fields, ("steps",))
        steps = lexer.parse_int(fields["steps"], 1, 64)
        if self.journal.is_empty():
            raise domain.DomainError("EMPTY")
        actual, rows = self.journal.rewind(steps)
        self.reg.restore(rows)
        return ["OK ROLLBACK steps=%d total=%d" % (actual, self.reg.count())]
