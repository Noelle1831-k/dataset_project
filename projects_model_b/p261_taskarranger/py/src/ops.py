"""Stateful task operations, scheduling policy, and rollback orchestration."""
from lexer import CliError, parse_int
from domain import build_task, decode_update, assign_field, parse_category


class OperationEngine:
    """Coordinates the repository, journal, and domain invariants."""

    def __init__(self, repository, journal):
        self.repository = repository
        self.journal = journal

    def register(self, fields):
        task = build_task(fields)
        if self.repository.get(task.id) is not None:
            raise CliError("DUPLICATE")
        self.journal.capture(self.repository)
        self.repository.add(task)
        return ["OK REGISTER id=%d total=%d" % (task.id, self.repository.count())]

    def update(self, fields):
        task_id = parse_int(fields.get("id", ""), 1, 999999)
        key = fields.get("key", "")
        value = fields.get("value", "")
        task = self.repository.get(task_id)
        if task is None:
            raise CliError("NOT_FOUND")
        decoded = decode_update(key, value)
        self.journal.capture(self.repository)
        assign_field(task, key, decoded)
        return ["OK UPDATE id=%d key=%s total=%d" %
                (task_id, key, self.repository.count())]

    def remove(self, fields):
        task_id = parse_int(fields.get("id", ""), 1, 999999)
        task = self.repository.get(task_id)
        if task is None:
            raise CliError("NOT_FOUND")
        self.journal.capture(self.repository)
        self.repository.remove(task_id)
        return ["OK REMOVE id=%d total=%d" % (task_id, self.repository.count())]

    def schedule(self, fields):
        capacity = parse_int(fields.get("capacity", ""), 1, 10080)
        category = None
        if "category" in fields:
            category = parse_category(fields["category"])
        candidates = self.repository.tasks()
        if category is not None:
            candidates = [task for task in candidates if task.category == category]
            candidates = [task for task in candidates if task.status == "PENDING"]
        else:
            candidates = [task for task in candidates if task.status == "PENDING"]
        candidates.sort(key=lambda task: (-task.priority, task.deadline,
                                           task.duration, task.id))
        chosen = []
        cursor = 0
        for task in candidates:
            if task.duration > capacity - cursor:
                continue
            chosen.append((task, cursor))
            cursor += task.duration
        if chosen:
            self.journal.capture(self.repository)
            for task, start in chosen:
                task.status = "PLANNED"
                task.start = start
        lines = ["OK SCHEDULE count=%d used=%d remaining=%d" %
                 (len(chosen), cursor, capacity - cursor)]
        for task, start in chosen:
            lines.append("PLAN id=%d start=%d end=%d priority=%d" %
                         (task.id, start, start + task.duration, task.priority))
        return lines

    def rollback(self, fields):
        steps = parse_int(fields.get("steps", ""), 1, 64)
        total = self.journal.rollback(self.repository, steps)
        return ["OK ROLLBACK steps=%d total=%d" % (steps, total)]
