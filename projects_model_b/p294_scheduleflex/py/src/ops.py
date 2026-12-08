"""Stateful domain operations, policy checks, and journal commits."""

from domain import (
    HORIZON_END,
    SCHEDULED,
    Task,
    fits_window,
    interval_conflicts,
    valid_values,
    valid_window,
)
from lexer import LexError, parse_id, parse_int, require_keys
from registry import Repository
from journal import JournalLog

INT_FIELDS = {"prio", "dur", "deadline"}
TASK_FIELDS = {"name", "prio", "dur", "deadline"}


class OperationEngine:
    """Applies validated mutations and emits protocol-level result records."""

    def __init__(self, repository=None, journal=None):
        self.repository = repository or Repository()
        self.journal = journal or JournalLog()

    def _commit(self, before, line):
        self.journal.push(before)
        return "OK", [line]

    def register(self, args):
        """Create a task after checking identifiers, bounds, and uniqueness."""
        require_keys(args, ("id", "name", "prio", "dur", "deadline"))
        task_id = parse_id(args["id"])
        name = parse_id(args["name"])
        prio = parse_int(args["prio"])
        dur = parse_int(args["dur"])
        deadline = parse_int(args["deadline"])
        if not valid_values(name, prio, dur, deadline):
            raise LexError("RANGE")
        if self.repository.contains(task_id):
            raise LexError("DUPLICATE")
        before = self.repository.snapshot()
        self.repository.add(Task(task_id, name, prio, dur, deadline))
        return self._commit(before, f"OK REGISTER {task_id}")

    def update(self, args):
        """Atomically change one field while preserving schedule invariants."""
        require_keys(args, ("id", "field", "value"))
        task_id = parse_id(args["id"])
        field = args["field"]
        if field not in TASK_FIELDS:
            raise LexError("SYNTAX")
        current = self.repository.get(task_id)
        if current is None:
            raise LexError("NOT_FOUND")
        if field == "name":
            value = parse_id(args["value"])
        else:
            value = parse_int(args["value"])
        candidate = current.clone()
        setattr(candidate, field, value)
        if not valid_values(candidate.name, candidate.prio, candidate.dur, candidate.deadline):
            raise LexError("RANGE")
        if candidate.scheduled:
            blocked = (
                not fits_window(
                    candidate.start, candidate.dur,
                    self.repository.window_begin, self.repository.window_end,
                )
                or candidate.end > candidate.deadline
                or interval_conflicts(
                    candidate.start, candidate.dur,
                    self.repository.reservations(exclude_id=task_id),
                )
            )
            if blocked:
                raise LexError("CONFLICT")
        before = self.repository.snapshot()
        self.repository.replace(candidate)
        return self._commit(before, f"OK UPDATE {task_id} {field}={value}")

    def remove(self, args):
        """Delete an existing task and its reservation."""
        require_keys(args, ("id",))
        task_id = parse_id(args["id"])
        if not self.repository.contains(task_id):
            raise LexError("NOT_FOUND")
        before = self.repository.snapshot()
        self.repository.remove(task_id)
        return self._commit(before, f"OK REMOVE {task_id}")

    def window(self, args):
        """Shrink or expand availability only if all reservations still fit."""
        require_keys(args, ("begin", "end"))
        begin = parse_int(args["begin"])
        end = parse_int(args["end"])
        if not valid_window(begin, end):
            raise LexError("RANGE")
        for task in self.repository.all_tasks():
            if task.scheduled and not fits_window(task.start, task.dur, begin, end):
                raise LexError("CONFLICT")
        before = self.repository.snapshot()
        self.repository.window_begin = begin
        self.repository.window_end = end
        return self._commit(before, f"OK WINDOW {begin} {end}")

    def schedule(self, args):
        """Place a task in the first validated, non-overlapping interval."""
        require_keys(args, ("id", "start"))
        task_id = parse_id(args["id"])
        task = self.repository.get(task_id)
        if task is None:
            raise LexError("NOT_FOUND")
        if task.scheduled:
            raise LexError("STATE")
        start = parse_int(args["start"])
        if start < 0 or start > HORIZON_END:
            raise LexError("RANGE")
        if not fits_window(
            start, task.dur, self.repository.window_begin, self.repository.window_end
        ):
            raise LexError("CONFLICT")
        if start + task.dur > task.deadline:
            raise LexError("CONFLICT")
        if interval_conflicts(start, task.dur, self.repository.reservations()):
            raise LexError("CONFLICT")
        before = self.repository.snapshot()
        task.start = start
        return self._commit(before, f"OK SCHEDULE {task_id} {start} {task.end}")

    def rollback(self, args):
        """Restore one or more pre-mutation snapshots without logging itself."""
        require_keys(args, (), ("steps",))
        steps = parse_int(args.get("steps", "1"))
        if steps < 1 or steps > 1000:
            raise LexError("RANGE")
        applied, restored = self.journal.rollback(steps)
        if applied == 0 or restored is None:
            raise LexError("EMPTY")
        self.repository.restore(restored)
        return "OK", [f"OK ROLLBACK {applied}"]
