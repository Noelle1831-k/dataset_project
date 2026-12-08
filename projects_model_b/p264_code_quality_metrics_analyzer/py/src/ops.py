"""Stateful quality-registry mutations and rollback policy."""
from dataclasses import dataclass, field
from typing import Optional

import domain
import metrics
from journal import JournalLog
from registry import Registry


@dataclass
class Outcome:
    """Uniform operation result consumed by the CLI router."""
    ok: bool
    code: Optional[str] = None
    lines: list[str] = field(default_factory=list)


def failure(code: str) -> Outcome:
    """Build a deterministic error outcome."""
    return Outcome(False, code, [])


class OperationEngine:
    """Coordinates repository changes with the snapshot journal."""

    def __init__(self, registry: Registry, journal: JournalLog) -> None:
        self.registry = registry
        self.journal = journal

    def register(self, project: domain.Project) -> Outcome:
        """Register a new project after journaling the previous state."""
        if self.registry.get(project.project_id) is not None:
            return failure("ERR EXISTS")
        self.journal.record(self.registry.all())
        self.registry.add(project)
        return Outcome(True, None, [metrics.mutation_line("REGISTER", project)])

    def update(self, project_id: str, field_name: str, value: int) -> Outcome:
        """Update one metric and refresh the derived score."""
        current = self.registry.get(project_id)
        if current is None:
            return failure("ERR NOT_FOUND")
        updated = domain.set_field(current, field_name, value)
        self.journal.record(self.registry.all())
        self.registry.replace(updated)
        line = metrics.mutation_line("UPDATE", updated, field_name, value)
        return Outcome(True, None, [line])

    def remove(self, project_id: str) -> Outcome:
        """Remove a project while preserving its prior state for rollback."""
        if self.registry.get(project_id) is None:
            return failure("ERR NOT_FOUND")
        self.journal.record(self.registry.all())
        self.registry.remove(project_id)
        return Outcome(True, None, [f"OK REMOVE id={project_id}"])

    def rollback(self, steps: int) -> Outcome:
        """Restore the snapshot preceding each unwound mutation."""
        restore, applied = self.journal.undo(steps)
        if restore is None or applied == 0:
            return failure("ERR EMPTY")
        self.registry.replace_all(restore)
        return Outcome(True, None, [metrics.rollback_line(applied, self.journal.depth())])
