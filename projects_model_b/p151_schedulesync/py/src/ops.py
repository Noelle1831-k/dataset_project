"""Stateful command operations and schedule policy enforcement."""
from domain import build_task, update_task
from journal import JournalLog
from lexer import parse_uint, valid_token
from registry import Registry
from search import run_filter
from metrics import run_report


class OperationEngine:
    """Coordinates registry, journal, filtering, and reporting services."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def handle(self, command, pairs):
        """Dispatch one already-tokenized command to an operation handler."""
        if command == "REGISTER":
            return self._register(pairs)
        if command == "UPDATE":
            return self._update(pairs)
        if command == "REMOVE":
            return self._remove(pairs)
        if command == "ROLLBACK":
            return self._rollback(pairs)
        if command == "FILTER":
            return run_filter(self.registry.all_tasks(), pairs)
        if command == "REPORT":
            return run_report(self.registry.all_tasks(), pairs)
        return ["ERR UNKNOWN_CMD"]

    def _register(self, pairs):
        task, error = build_task(pairs)
        if error is not None:
            return ["ERR " + error]
        if self.registry.get(task.id) is not None:
            return ["ERR EXISTS"]
        if self.registry.find_conflict(task) is not None:
            return ["ERR CONFLICT"]
        self.journal.capture(self.registry)
        self.registry.register(task)
        return ["OK REGISTER id={} rev={} count={}".format(
            task.id, self.registry.revision, self.registry.count())]

    def _update(self, pairs):
        task_id = pairs.get("id")
        if task_id is None or not valid_token(task_id, 20):
            return ["ERR ARG"]
        changes = {key: value for key, value in pairs.items()
                   if key != "id"}
        current = self.registry.get(task_id)
        if current is None:
            return ["ERR NOT_FOUND"]
        updated, error = update_task(current, changes)
        if error is not None:
            return ["ERR " + error]
        if self.registry.find_conflict(updated, task_id) is not None:
            return ["ERR CONFLICT"]
        self.journal.capture(self.registry)
        self.registry.replace(updated)
        return ["OK UPDATE id={} rev={} count={}".format(
            updated.id, self.registry.revision, self.registry.count())]

    def _remove(self, pairs):
        if len(pairs) != 1 or "id" not in pairs:
            return ["ERR ARG"]
        task_id = pairs["id"]
        if not valid_token(task_id, 20):
            return ["ERR ARG"]
        if self.registry.get(task_id) is None:
            return ["ERR NOT_FOUND"]
        self.journal.capture(self.registry)
        self.registry.delete(task_id)
        return ["OK REMOVE id={} rev={} count={}".format(
            task_id, self.registry.revision, self.registry.count())]

    def _rollback(self, pairs):
        for key in pairs:
            if key != "steps":
                return ["ERR ARG"]
        steps = 1
        if "steps" in pairs:
            steps = parse_uint(pairs["steps"])
            if steps is None:
                return ["ERR FORMAT"]
            if steps < 1 or steps > 100000:
                return ["ERR RANGE"]
        if not self.journal.rollback(self.registry, steps):
            return ["ERR EMPTY"]
        return ["OK ROLLBACK steps={} rev={} count={}".format(
            steps, self.registry.revision, self.registry.count())]
