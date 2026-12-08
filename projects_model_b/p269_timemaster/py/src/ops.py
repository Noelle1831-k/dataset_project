"""Stateful task operations, policy checks, and transaction recording."""

from domain import DONE, PENDING, make_task
from lexer import decode_int, require_keys


class OpFault(Exception):
    """A recoverable domain or argument failure."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class OperationEngine:
    """Apply validated mutations to a registry and its journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def init(self, args):
        """Start a fresh day with a finite minute budget."""
        require_keys(args, {"budget"}, ("budget",))
        budget = decode_int(args["budget"])
        if not 1 <= budget <= 10000:
            raise OpFault("ARG")
        self.registry.reset(budget)
        self.journal.clear()
        return "OK INIT budget=%d" % budget

    def add(self, args):
        """Validate and register a pending task under capacity policy."""
        require_keys(args, {"id", "name", "duration", "priority", "deadline"},
                     ("id", "duration", "priority"))
        if not self.registry.initialized:
            raise OpFault("INIT")
        tid = args["id"]
        name = args.get("name", "task")
        duration = decode_int(args["duration"])
        priority = decode_int(args["priority"])
        deadline = decode_int(args.get("deadline", "0"))
        if self.registry.find(tid) is not None:
            raise OpFault("DUP")
        if len(self.registry.tasks) >= 1000:
            raise OpFault("FULL")
        _, _, _, planned, _ = self.registry.totals()
        if planned + duration > self.registry.budget:
            raise OpFault("CAPACITY")
        try:
            task = make_task(tid, name, duration, priority, deadline,
                             self.registry.seq)
        except ValueError:
            raise OpFault("ARG")
        self.registry.seq += 1
        self.registry.add(task)
        self.journal.record_add(tid)
        return "OK ADD id=%s" % tid

    def progress(self, args):
        """Advance effort after budget and completion guards."""
        require_keys(args, {"id", "delta"}, ("id", "delta"))
        if not self.registry.initialized:
            raise OpFault("INIT")
        task = self.registry.find(args["id"])
        if task is None:
            raise OpFault("NOT_FOUND")
        delta = decode_int(args["delta"])
        if not 1 <= delta <= 600:
            raise OpFault("ARG")
        if task.status == DONE:
            raise OpFault("DONE")
        _, _, _, _, used = self.registry.totals()
        if used + delta > self.registry.budget:
            raise OpFault("CAPACITY")
        old_progress = task.progress
        task.progress += delta
        self.journal.record_progress(task.tid, old_progress)
        return "OK PROGRESS id=%s progress=%d status=%s" % (
            task.tid, task.progress, task.status)

    def remove(self, args):
        """Delete only untouched pending work, retaining it for rollback."""
        require_keys(args, {"id"}, ("id",))
        if not self.registry.initialized:
            raise OpFault("INIT")
        task = self.registry.find(args["id"])
        if task is None:
            raise OpFault("NOT_FOUND")
        if task.status != PENDING:
            raise OpFault("STATE")
        index = self.registry.remove(task)
        self.journal.record_remove(task.copy(), index)
        return "OK REMOVE id=%s" % task.tid

    def rollback(self, args):
        """Reverse a bounded suffix of successful mutations."""
        require_keys(args, {"steps"}, ("steps",))
        if not self.registry.initialized:
            raise OpFault("INIT")
        steps = decode_int(args["steps"])
        if not 1 <= steps <= 200:
            raise OpFault("ARG")
        if steps > self.journal.length():
            raise OpFault("RANGE")
        self.journal.rollback(self.registry, steps)
        return "OK ROLLBACK steps=%d" % steps
