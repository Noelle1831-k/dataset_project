"""Stateful command operations, policy checks, and threshold triggers."""
import domain
import lexer
import metrics
import search


class OperationEngine:
    """Coordinates repository mutations, validation, and journal snapshots."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _describe(self, project):
        total = domain.estimate(project)[3]
        return f"total={total} status={domain.status_for(total)}"

    def register(self, tokens):
        """Create one project after full field and identifier validation."""
        if not tokens:
            return None, "BAD_SYNTAX"
        ident, error = lexer.decode_id(tokens[0])
        if error is not None:
            return None, error
        fields, error = lexer.decode_assignments(tokens[1:])
        if error is not None:
            return None, error
        if not fields:
            return None, "MISSING_FIELD"
        error = lexer.validate_build_fields(fields, required=True)
        if error is not None:
            return None, error
        project = domain.build_project(ident, fields)
        error = domain.check_invariants(project)
        if error is not None:
            return None, error
        if self.registry.get(ident) is not None:
            return None, "EXISTS"
        self.journal.record("REGISTER", ident, self.registry.snapshot())
        if not self.registry.add(project):
            return None, "EXISTS"
        return [f"OK REGISTER id={ident} {self._describe(project)}"], None

    def update(self, tokens):
        """Apply one or more validated field changes to an existing project."""
        if not tokens:
            return None, "BAD_SYNTAX"
        ident, error = lexer.decode_id(tokens[0])
        if error is not None:
            return None, error
        fields, error = lexer.decode_assignments(tokens[1:])
        if error is not None:
            return None, error
        if not fields:
            return None, "MISSING_FIELD"
        error = lexer.validate_build_fields(fields, required=False)
        if error is not None:
            return None, error
        project = self.registry.get(ident)
        if project is None:
            return None, "NOT_FOUND"
        changed = domain.apply_changes(project, fields)
        error = domain.check_invariants(changed)
        if error is not None:
            return None, error
        self.journal.record("UPDATE", ident, self.registry.snapshot())
        self.registry.put(changed)
        return [f"OK UPDATE id={ident} {self._describe(changed)}"], None

    def remove(self, tokens):
        """Remove one project and journal its prior registry snapshot."""
        if len(tokens) != 1:
            return None, "BAD_SYNTAX"
        ident, error = lexer.decode_id(tokens[0])
        if error is not None:
            return None, error
        if self.registry.get(ident) is None:
            return None, "NOT_FOUND"
        self.journal.record("REMOVE", ident, self.registry.snapshot())
        self.registry.remove(ident)
        return [f"OK REMOVE id={ident} count={self.registry.count()}"], None

    def rollback(self, tokens):
        """Revert a default one or an explicit number of mutations."""
        if len(tokens) > 1:
            return None, "BAD_SYNTAX"
        steps = 1
        if tokens:
            steps, error = lexer.decode_uint(tokens[0])
            if error is not None:
                return None, error
        if steps == 0:
            return None, "BAD_ARG"
        if self.journal.depth() == 0:
            return None, "NO_HISTORY"
        state, error = self.journal.revert(steps)
        if error is not None:
            return None, error
        self.registry.restore(state)
        return [
            f"OK ROLLBACK reverted={steps} count={self.registry.count()}"
        ], None

    def filter(self, tokens):
        """Validate predicates, then delegate ordered scanning to search."""
        fields, error = lexer.decode_assignments(tokens)
        if error is not None:
            return None, error
        error = lexer.validate_filter_fields(fields)
        if error is not None:
            return None, error
        return search.filter_projects(self.registry.all_projects(), fields), None

    def leaderboard(self, tokens):
        """Parse optional top-K and delegate deterministic ranking."""
        if len(tokens) > 1:
            return None, "BAD_SYNTAX"
        limit = 5
        if tokens:
            limit, error = lexer.decode_uint(tokens[0])
            if error is not None:
                return None, error
            if limit == 0 or limit > 1000:
                return None, "BAD_VALUE"
        return search.leaderboard(self.registry.all_projects(), limit), None

    def report(self, tokens):
        """Produce aggregate statistics for the current registry."""
        if tokens:
            return None, "BAD_SYNTAX"
        return metrics.report_lines(self.registry.all_projects()), None
