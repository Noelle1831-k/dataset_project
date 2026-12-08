"""State-mutating commands, policy validation, and rollback coordination."""

import domain
import lexer
import journal
import registry


class OperationEngine:
    """Apply INDEX, UPDATE, REMOVE and ROLLBACK with snapshot history."""

    def __init__(self):
        self.repo = registry.Repository()
        self.journal = journal.JournalLog()

    def apply(self, command, fields):
        """Dispatch one mutating command and return output lines."""
        if command == "INDEX":
            return self._index(fields)
        if command == "UPDATE":
            return self._update(fields)
        if command == "REMOVE":
            return self._remove(fields)
        if command == "ROLLBACK":
            return self._rollback(fields)
        raise lexer.TokenError(domain.ST_SYNTAX)

    def _index(self, fields):
        lexer.require_only(fields, {"id", "name", "size", "hash", "path"})
        record = domain.create_record(fields)
        if self.repo.contains(record.id):
            raise lexer.TokenError(domain.ST_DUPLICATE)
        if len(self.repo) >= domain.MAX_ACTIVE:
            raise lexer.TokenError(domain.ST_RANGE)
        self.journal.record("INDEX", self.repo.snapshot())
        self.repo.add(record)
        return ["OK INDEX id=%s active=%d" % (record.id, len(self.repo))]

    def _update(self, fields):
        lexer.require_only(fields, {"id", "name", "size", "hash", "path"})
        ident = domain.validate_update_id(fields)
        if not domain.has_update_value(fields):
            raise lexer.TokenError(domain.ST_BAD_ARG)
        current = self.repo.get(ident)
        if current is None:
            raise lexer.TokenError(domain.ST_NOT_FOUND)
        replacement = current.changed(fields)
        self.journal.record("UPDATE", self.repo.snapshot())
        self.repo.replace(replacement)
        return ["OK UPDATE id=%s active=%d" % (ident, len(self.repo))]

    def _remove(self, fields):
        lexer.require_only(fields, {"id"})
        ident = domain.validate_update_id(fields)
        if not self.repo.contains(ident):
            raise lexer.TokenError(domain.ST_NOT_FOUND)
        self.journal.record("REMOVE", self.repo.snapshot())
        self.repo.remove(ident)
        return ["OK REMOVE id=%s active=%d" % (ident, len(self.repo))]

    def _rollback(self, fields):
        lexer.require_only(fields, {"steps"})
        if "steps" not in fields:
            raise lexer.TokenError(domain.ST_BAD_ARG)
        steps = lexer.parse_uint(fields["steps"], 0, domain.MAX_ROLLBACK)
        if steps > 0 and self.journal.empty():
            raise lexer.TokenError(domain.ST_EMPTY)
        restored = self.journal.rollback(steps, self.repo.restore)
        return ["OK ROLLBACK applied=%d active=%d history=%d" % (
            restored, len(self.repo), self.journal.size())]
