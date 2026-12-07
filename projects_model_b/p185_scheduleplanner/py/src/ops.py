"""Stateful schedule mutations, policy checks, and rollback operations."""

from lexer import ParseIssue, decode_int, require_keys
from domain import changed_task, task_from_args

REGISTER_KEYS = {"id", "priority", "effort", "deadline", "category"}
UPDATE_KEYS = {"id", "priority", "effort", "deadline", "category"}


class OperationEngine:
    """Coordinates mutations across the registry and journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, args):
        """Create a task and return its protocol response."""
        require_keys(args, REGISTER_KEYS, REGISTER_KEYS)
        if self.registry.contains(args["id"]):
            raise ParseIssue("CONFLICT")
        task = task_from_args(args)
        self.journal.record(self.registry.snapshot())
        self.registry.insert(task)
        self.registry.advance()
        return "OK REGISTER id={} score={}".format(task.task_id, task.score)

    def update(self, args):
        """Replace supplied fields on an existing task."""
        require_keys(args, UPDATE_KEYS, {"id"})
        if len(args) == 1:
            raise ParseIssue("ARG")
        task = self.registry.get(args["id"])
        if task is None:
            raise ParseIssue("NOT_FOUND")
        revised = changed_task(task, args)
        self.journal.record(self.registry.snapshot())
        self.registry.replace(revised)
        self.registry.advance()
        return "OK UPDATE id={} score={}".format(revised.task_id, revised.score)

    def remove(self, args):
        """Delete one existing task."""
        require_keys(args, {"id"}, {"id"})
        task = self.registry.get(args["id"])
        if task is None:
            raise ParseIssue("NOT_FOUND")
        self.journal.record(self.registry.snapshot())
        self.registry.remove(task.task_id)
        self.registry.advance()
        return "OK REMOVE id={}".format(task.task_id)

    def rollback(self, args):
        """Restore an earlier snapshot and report its coordinates."""
        require_keys(args, {"steps"}, set())
        steps = decode_int(args, "steps") if "steps" in args else 1
        snapshot = self.journal.rewind(steps)
        self.registry.restore(snapshot)
        return "OK ROLLBACK steps={} version={} count={}".format(
            steps, snapshot["version"], len(snapshot["tasks"])
        )
