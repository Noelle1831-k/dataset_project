"""Stateful register/update/remove/rollback operations and policy output."""

from domain import (BUDGET_MAX, DEADLINE_MAX, build_project, apply_update,
                    derive_status, risk_score)
from journal import JournalLog
from lexer import CliError, decode_id, decode_int


class OperationEngine:
    """Coordinates validated mutations, journaling and status reporting."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, tokens):
        """Create a project with zero progress and spend."""
        if len(tokens) != 3:
            raise CliError("SYNTAX")
        ident = decode_id(tokens[0])
        budget = decode_int(tokens[1], 1, BUDGET_MAX)
        deadline = decode_int(tokens[2], 0, DEADLINE_MAX)
        if self.registry.contains(ident):
            raise CliError("EXISTS")
        project = build_project(ident, budget, deadline)
        self.registry.add(project)
        self.journal.record_register(ident)
        return ["OK REGISTER id=%s status=%s" % (ident, derive_status(project))]

    def update(self, tokens):
        """Apply bounded integer deltas and journal the prior image."""
        if len(tokens) != 3:
            raise CliError("SYNTAX")
        ident = decode_id(tokens[0])
        progress_delta = decode_int(tokens[1], -10000, 10000)
        spend_delta = decode_int(tokens[2], -BUDGET_MAX, BUDGET_MAX)
        project = self.registry.get(ident)
        self.journal.record_snapshot("update", project)
        updated = apply_update(project, progress_delta, spend_delta)
        self.registry.replace(updated)
        return ["OK UPDATE id=%s progress=%d spent=%d status=%s risk=%d" %
                (ident, updated.progress, updated.spent, derive_status(updated),
                 risk_score(updated))]

    def remove(self, tokens):
        """Delete a live project while retaining its image for undo."""
        if len(tokens) != 1:
            raise CliError("SYNTAX")
        ident = decode_id(tokens[0])
        project = self.registry.get(ident)
        self.journal.record_snapshot("remove", project)
        self.registry.remove(ident)
        return ["OK REMOVE id=%s" % ident]

    def rollback(self, tokens):
        """Undo the requested number of successful mutations in LIFO order."""
        if len(tokens) != 1:
            raise CliError("SYNTAX")
        steps = decode_int(tokens[0], 1, 100000)
        if steps > self.journal.remaining():
            raise CliError("HISTORY")
        for _ in range(steps):
            entry = self.journal.pop()
            if entry.kind == "register":
                if self.registry.contains(entry.ident):
                    self.registry.remove(entry.ident)
            else:
                self.registry.restore(entry.project)
        return ["OK ROLLBACK steps=%d journal=%d count=%d" %
                (steps, self.journal.remaining(), self.registry.count())]

    def render_project(self, project):
        """Render one canonical project inspection line."""
        return ("PROJECT id=%s status=%s budget=%d deadline=%d progress=%d "
                "spent=%d risk=%d" %
                (project.ident, derive_status(project), project.budget,
                 project.deadline, project.progress, project.spent,
                 risk_score(project)))
