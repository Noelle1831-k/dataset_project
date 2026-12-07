"""Stateful formatter operations and recovery policy."""

from journal import JournalLog
from registry import Registry
from lexer import ProtocolError, parse_int, parse_lang
from domain import build_document, update_document
from metrics import format_source, summarize, render_format, render_leaderboard
from search import select_documents, rank_documents, take_top


class OperationEngine:
    """Coordinates registry state, snapshots and domain formatting."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def register(self, ident, lang, indent, code):
        """Create revision-one raw document and reset any tombstone history."""
        try:
            document = build_document(ident, lang, indent, code)
            self.registry.add(document)
        except ValueError as error:
            if str(error) == "exists":
                raise ProtocolError("EXISTS") from error
            raise ProtocolError("ARG") from error
        except KeyError as error:
            raise ProtocolError("ARG") from error
        self.journal.forget(ident)
        return document

    def update(self, ident, code=None, indent=None):
        """Copy, validate, snapshot and atomically swap an updated document."""
        current = self._required(ident)
        candidate = current.clone()
        try:
            update_document(candidate, code, indent)
        except ValueError as error:
            raise ProtocolError("ARG") from error
        self.journal.record(current)
        self.registry.put(candidate)
        return candidate

    def format_document(self, ident):
        """Render compact source and store the score/grade metadata."""
        current = self._required(ident)
        candidate = current.clone()
        rendered, depth, score = format_source(candidate.code, candidate.indent)
        candidate.lines = len(rendered)
        candidate.depth = depth
        candidate.score = score
        candidate.status = "FORMATTED"
        from domain import classify
        candidate.grade = classify(score)
        candidate.revision += 1
        self.journal.record(current)
        self.registry.put(candidate)
        return candidate, rendered

    def remove(self, ident):
        """Remove a live record after preserving a recoverable snapshot."""
        current = self._required(ident)
        removed = current.clone()
        removed.revision += 1
        self.journal.record(current)
        self.registry.remove(ident)
        return removed

    def rollback(self, ident, steps):
        """Restore a prior snapshot while advancing from the current revision."""
        target = None
        try:
            target = self.journal.rewind(ident, steps)
        except ValueError as error:
            raise ProtocolError("RANGE") from error
        current = self.registry.find(ident)
        target.revision = (current.revision + 1) if current is not None else target.revision + 1
        self.registry.put(target)
        return target, steps

    def leaderboard(self, limit, lang=None, grade=None):
        """Filter, rank and summarize live records in one deterministic pass."""
        rows = select_documents(self.registry.all(), lang, grade)
        stats = summarize(rows)
        shown = take_top(rank_documents(rows), limit)
        return render_leaderboard(shown, stats)

    def _required(self, ident):
        """Translate a missing primary key into the public error code."""
        try:
            return self.registry.get(ident)
        except KeyError as error:
            raise ProtocolError("NOT_FOUND") from error


def parse_steps(value):
    """Decode the optional rollback depth."""
    return parse_int(value, 1, 8)
