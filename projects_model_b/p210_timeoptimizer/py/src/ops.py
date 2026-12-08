"""Stateful task operations, dependency policy, and report orchestration."""

from domain import (DomainError, ERR_ARG, ERR_CYCLE, ERR_NOT_FOUND,
                    build_task, apply_update)
from lexer import decode_id
from registry import Registry, creates_cycle, restore_registry
import metrics
import search


class OperationEngine:
    """Applies validated mutations against a single live registry."""

    def __init__(self, registry=None):
        self.registry = registry if registry is not None else Registry()

    def _check_refs(self, deps):
        """Reject dangling dependency references before graph checks."""
        missing = self.registry.missing_deps(deps)
        if missing:
            raise DomainError(ERR_NOT_FOUND)

    def add(self, values):
        """Insert a task, enforcing uniqueness, references, and acyclicity."""
        task = build_task(values)
        self._check_refs(task.deps)
        if creates_cycle(self.registry.all_tasks(), task.ident, task.deps):
            raise DomainError(ERR_CYCLE)
        self.registry.insert(task)
        return task

    def update(self, values):
        """Patch one task and revalidate the resulting dependency graph."""
        ident = decode_id(values.get("id", ""))
        if ident is None:
            raise DomainError(ERR_ARG)
        current = self.registry.require(ident)
        candidate = apply_update(current, values)
        self._check_refs(candidate.deps)
        if creates_cycle(self.registry.all_tasks(), ident, candidate.deps):
            raise DomainError(ERR_CYCLE)
        self.registry.replace(candidate)
        return candidate

    def remove(self, values):
        """Delete an id and report how many dependants were detached."""
        if set(values) != {"id"}:
            raise DomainError(ERR_ARG)
        ident = decode_id(values["id"])
        if ident is None:
            raise DomainError(ERR_ARG)
        return self.registry.remove(ident)

    def schedule(self):
        """Return the canonical plan object for the current pending set."""
        return search.plan_pending(self.registry.all_tasks())

    def filter(self, values):
        """Return the selected, sorted ids for FILTER."""
        return [task.ident for task in search.filter_tasks(self.registry.all_tasks(), values)]

    def report(self, version):
        """Return the canonical report line for current state."""
        plan = self.schedule()
        return metrics.report_line(self.registry.all_tasks(), plan, version)

    def rollback(self, version, journal):
        """Restore a snapshot, then commit the rollback as a new version."""
        tasks = journal.restore(version)
        restore_registry(self.registry, tasks)
        return journal.record(self.registry.all_tasks())
