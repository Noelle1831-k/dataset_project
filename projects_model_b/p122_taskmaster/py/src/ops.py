"""Stateful mutation policy and threshold-aware task operations."""

from domain import MAX_TASKS, apply_update, build_task
from journal import JournalLog
from lexer import LexError, parse_uint, require_keys
from registry import Repository


class OperationEngine:
    """Coordinates validated mutations with snapshots and revision numbers."""

    def __init__(self, repo=None, journal=None):
        self.repo = repo if repo is not None else Repository()
        initial = self.repo.encode_state()
        self.journal = journal if journal is not None else JournalLog(initial)

    def _record(self, event):
        revision = self.journal.record(self.repo.encode_state(), event)
        return revision

    def add(self, args):
        """Create a task atomically and journal the resulting state."""
        require_keys(args, {"title", "pri", "dur", "slot", "tag"}, 4)
        if self.repo.size() >= MAX_TASKS:
            raise LexError("LIMIT")
        task = build_task(self.repo.next_id, args)
        self.repo.insert(task)
        self.repo.next_id += 1
        rev = self._record(f"ADD {task.task_id}")
        return f"OK ADD id={task.task_id} rev={rev}"

    def update(self, args):
        """Update one task atomically, never consuming id space on failure."""
        allowed = {"id", "title", "pri", "dur", "slot", "tag", "status"}
        require_keys(args, allowed, 2)
        task_id = parse_uint(args["id"], 1, 999999)
        task = self.repo.get(task_id)
        fields = dict(args)
        del fields["id"]
        if not fields:
            raise LexError("ARG")
        changed = apply_update(task, fields)
        rev = self._record(f"UPDATE {task_id} fields={changed}")
        return f"OK UPDATE id={task_id} rev={rev}"

    def remove(self, args):
        """Remove an existing task and preserve the prior state in the journal."""
        require_keys(args, {"id"}, 1)
        task_id = parse_uint(args["id"], 1, 999999)
        self.repo.remove(task_id)
        rev = self._record(f"REMOVE {task_id}")
        return f"OK REMOVE id={task_id} rev={rev}"

    def rollback(self, args):
        """Undo a contiguous suffix of successful mutations."""
        require_keys(args, {"steps"}, 1)
        steps = parse_uint(args["steps"], 1, 999999)
        snapshot, revision = self.journal.rollback(steps)
        self.repo.restore_state(snapshot)
        return f"OK ROLLBACK steps={steps} rev={revision}"
