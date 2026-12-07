"""Stateful command policies, validation gates and mutation operations."""
from lexer import decode_int, require, unknown_keys, valid_name, MAX_ID_LEN, MAX_TITLE_LEN
from domain import build_task, deadline_limit, MAX_DAY, MAX_MINUTES, STATUS_DONE
import search
import metrics

ERR_ARG = "ERR ARG"
ERR_CMD = "ERR CMD"
ERR_DUP = "ERR DUP"
ERR_NOT_FOUND = "ERR NOTFOUND"
ERR_CONFLICT = "ERR CONFLICT"
ERR_RANGE = "ERR RANGE"


class OperationEngine:
    """Applies a validated command to the shared registry and journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, fields):
        """Create one task after exact-argument and uniqueness checks."""
        wanted = ("id", "title", "priority", "est", "deadline")
        if unknown_keys(fields, wanted) or not require(fields, wanted):
            return [ERR_ARG]
        task = build_task(fields)
        if task is None:
            return [ERR_ARG]
        if self.registry.get(task.id) is not None:
            return [ERR_DUP]
        self.journal.capture(self.registry.snapshot())
        self.registry.add(task)
        return ["OK REGISTER id=%s priority=%d est=%d deadline=%d" %
                (task.id, task.priority, task.est, task.deadline)]

    def update(self, fields):
        """Change exactly one mutable scalar while preserving invariants."""
        allowed = ("id", "title", "priority", "est", "deadline")
        if unknown_keys(fields, allowed) or not require(fields, ("id",)):
            return [ERR_ARG]
        task = self.registry.get(fields["id"])
        if task is None:
            return [ERR_NOT_FOUND]
        changed = [key for key in allowed[1:] if key in fields]
        if len(changed) != 1:
            return [ERR_ARG]
        field = changed[0]
        value = fields[field]
        if field == "title":
            if not valid_name(value, MAX_TITLE_LEN):
                return [ERR_ARG]
            parsed = value
        elif field == "priority":
            parsed = decode_int(value, 1, 5)
        elif field == "est":
            parsed = decode_int(value, 1, 1440)
        else:
            parsed = decode_int(value, 0, MAX_DAY)
            if parsed is not None and task.length > 0 and task.start + task.length > (parsed + 1) * 1440:
                return [ERR_ARG]
        if parsed is None:
            return [ERR_ARG]
        self.journal.capture(self.registry.snapshot())
        setattr(task, field, parsed)
        return ["OK UPDATE id=%s field=%s value=%s" % (task.id, field, parsed)]

    def plan(self, fields):
        """Assign a non-overlapping slot within the remaining estimate."""
        wanted = ("id", "start", "len")
        if unknown_keys(fields, wanted) or not require(fields, wanted):
            return [ERR_ARG]
        task = self.registry.get(fields["id"])
        if task is None:
            return [ERR_NOT_FOUND]
        if task.status() == STATUS_DONE:
            return [ERR_ARG]
        start = decode_int(fields["start"], 0, MAX_MINUTES)
        length = decode_int(fields["len"], 1, 1440)
        if start is None or length is None or length > task.remaining():
            return [ERR_ARG]
        end = start + length
        if end > deadline_limit(task) or end > MAX_MINUTES:
            return [ERR_ARG]
        if self.registry.find_conflict(task.id, start, end) is not None:
            return [ERR_CONFLICT]
        self.journal.capture(self.registry.snapshot())
        task.start = start
        task.length = length
        return ["OK PLAN id=%s start=%d end=%d remaining=%d" %
                (task.id, start, end, task.remaining())]

    def log(self, fields):
        """Add progress minutes without exceeding the remaining estimate."""
        wanted = ("id", "minutes")
        if unknown_keys(fields, wanted) or not require(fields, wanted):
            return [ERR_ARG]
        task = self.registry.get(fields["id"])
        if task is None:
            return [ERR_NOT_FOUND]
        minutes = decode_int(fields["minutes"], 1, 1440)
        if minutes is None or task.status() == STATUS_DONE or minutes > task.remaining():
            return [ERR_ARG]
        self.journal.capture(self.registry.snapshot())
        task.spent += minutes
        return ["OK LOG id=%s spent=%d remaining=%d status=%s" %
                (task.id, task.spent, task.remaining(), task.status())]

    def remove(self, fields):
        """Delete a task after requiring exactly one id argument."""
        if unknown_keys(fields, ("id",)) or not require(fields, ("id",)):
            return [ERR_ARG]
        task = self.registry.get(fields["id"])
        if task is None:
            return [ERR_NOT_FOUND]
        self.journal.capture(self.registry.snapshot())
        self.registry.remove(task.id)
        return ["OK REMOVE id=%s" % task.id]

    def filter(self, fields):
        """Validate filter options, then emit a ranked task listing."""
        query = search.decode_filter(fields)
        if query is None:
            return [ERR_ARG]
        rows = search.select(self.registry.all(), query)
        lines = ["COUNT %d" % len(rows)]
        for task in rows:
            lines.append(metrics.render_task(task))
        return lines

    def rollback(self, fields):
        """Restore the snapshot taken n mutations ago."""
        if unknown_keys(fields, ("n",)) or not require(fields, ("n",)):
            return [ERR_ARG]
        steps = decode_int(fields["n"], 1, 100000)
        if steps is None:
            return [ERR_ARG]
        restored = self.journal.rollback(steps, self.registry)
        if restored is None:
            return [ERR_RANGE]
        return ["OK ROLLBACK n=%d tasks=%d" % (steps, restored)]
