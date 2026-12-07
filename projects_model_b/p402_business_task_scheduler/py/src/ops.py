"""Transactional command operations and their policy-level validation."""

from domain import make_task, update_fields, valid_changes
from lexer import parse_id, parse_owner, parse_int, require_keys


class OperationEngine:
    """Applies mutations only after all arguments have been validated."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, values):
        """Create a pending task and journal the prior state."""
        required = ("id", "owner", "priority", "effort", "due")
        allowed = required
        err = require_keys(values, required, allowed)
        if err:
            return err, ""
        task_id = parse_id(values["id"])
        owner = parse_owner(values["owner"])
        priority = parse_int(values["priority"], 1, 5)
        effort = parse_int(values["effort"], 15, 480)
        due = parse_int(values["due"], 1, 365)
        if None in (task_id, owner, priority, effort, due):
            return "RANGE", ""
        if self.registry.get(task_id) is not None:
            return "DUPLICATE", ""
        self.journal.record("REGISTER", self.registry)
        task = make_task(task_id, owner, priority, effort, due)
        self.registry.add(task)
        return "", f"OK REGISTER id={task_id} status=PENDING"

    def update(self, values):
        """Validate a complete update batch, then commit it atomically."""
        err = require_keys(values, ("id",), ("id", "priority", "effort", "due", "progress"))
        if err:
            return err, ""
        task_id = parse_id(values["id"])
        if task_id is None:
            return "RANGE", ""
        changes = {}
        if "priority" in values:
            changes["priority"] = parse_int(values["priority"], 1, 5)
        if "effort" in values:
            changes["effort"] = parse_int(values["effort"], 15, 480)
        if "due" in values:
            changes["due"] = parse_int(values["due"], 1, 365)
        if "progress" in values:
            changes["progress"] = parse_int(values["progress"], 0, 100)
        if not valid_changes(changes) or None in changes.values():
            return "ARG" if not changes else "RANGE", ""
        task = self.registry.get(task_id)
        if task is None:
            return "NOT_FOUND", ""
        self.journal.record("UPDATE", self.registry)
        task = update_fields(task, changes)
        self.registry.tasks[task_id] = task
        return "", f"OK UPDATE id={task_id} status={task.status} progress={task.progress}"

    def assign(self, values):
        """Move one task to another owner bucket."""
        err = require_keys(values, ("id", "owner"), ("id", "owner"))
        if err:
            return err, ""
        task_id = parse_id(values["id"])
        owner = parse_owner(values["owner"])
        if task_id is None or owner is None:
            return "RANGE", ""
        task = self.registry.get(task_id)
        if task is None:
            return "NOT_FOUND", ""
        self.journal.record("ASSIGN", self.registry)
        old_owner = task.owner
        old_bucket = self.registry.owners[old_owner]
        old_bucket.discard(task_id)
        if not old_bucket:
            del self.registry.owners[old_owner]
        task.owner = owner
        bucket = self.registry.owners.get(owner)
        if bucket is None:
            bucket = set()
            self.registry.owners[owner] = bucket
        bucket.add(task_id)
        return "", f"OK ASSIGN id={task_id} owner={owner}"

    def progress(self, values):
        """Advance or rewind progress by a signed delta with clamping."""
        err = require_keys(values, ("id", "delta"), ("id", "delta"))
        if err:
            return err, ""
        task_id = parse_id(values["id"])
        delta = parse_int(values["delta"], -100, 100)
        if task_id is None or delta is None:
            return "RANGE", ""
        task = self.registry.get(task_id)
        if task is None:
            return "NOT_FOUND", ""
        self.journal.record("PROGRESS", self.registry)
        old = task.progress
        task.progress = max(0, min(100, old + delta))
        change = task.progress - old
        return "", (f"OK PROGRESS id={task_id} progress={task.progress} "
                    f"status={task.status} applied={change}")
