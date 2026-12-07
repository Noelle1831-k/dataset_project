"""Stateful schedule mutations, validation policy and journal integration."""

from lexer import canonical_id, parse_int, split_kv, valid_title
from domain import (MAX_DURATION, MAX_PRIORITY, MIN_DURATION, MIN_PRIORITY,
                    STATUS_DONE, make_task, parse_status, valid_slot)
from journal import Journal
from registry import Registry


class OperationEngine:
    """Owns the repository and applies atomic CRUD/rollback commands."""

    def __init__(self):
        self.registry = Registry()
        self.journal = Journal()

    def register(self, args):
        """Validate and create one task with a canonical identifier."""
        if len(args) != 5:
            return "ERR SYNTAX", None
        task_id = canonical_id(args[0])
        if task_id is None or not valid_title(args[1]):
            return "ERR ARG", None
        priority, duration, start = (parse_int(args[2]), parse_int(args[3]),
                                     parse_int(args[4]))
        if None in (priority, duration, start):
            return "ERR ARG", None
        task = make_task(task_id, args[1], priority, duration, start)
        if task is None:
            return "ERR ARG", None
        if self.registry.find(task_id) is not None:
            return "ERR EXISTS", None
        self.journal.capture(self.registry)
        self.registry.add(task)
        return None, f"OK REGISTER {task_id}"

    def _read_changes(self, task, fields):
        """Parse update fields into a validated pending change dictionary."""
        changes = {}
        for field in fields:
            pair = split_kv(field)
            if pair is None:
                return None
            key, raw = pair
            if key == "title":
                if not valid_title(raw):
                    return None
                changes[key] = raw
            elif key == "priority":
                value = parse_int(raw)
                if value is None or not MIN_PRIORITY <= value <= MAX_PRIORITY:
                    return None
                changes[key] = value
            elif key == "duration":
                value = parse_int(raw)
                if value is None or not MIN_DURATION <= value <= MAX_DURATION:
                    return None
                changes[key] = value
            elif key == "start":
                value = parse_int(raw)
                if value is None or not 0 <= value < 1440:
                    return None
                changes[key] = value
            elif key == "progress":
                value = parse_int(raw)
                if value is None or not 0 <= value <= 100:
                    return None
                changes[key] = value
            elif key == "status":
                value = parse_status(raw)
                if value is None:
                    return None
                changes[key] = value
            else:
                return None
        duration = changes.get("duration", task.duration)
        start = changes.get("start", task.start)
        if not valid_slot(duration, start):
            return None
        return changes

    def update(self, args):
        """Apply a group of validated fields atomically to one task."""
        if len(args) < 2:
            return "ERR SYNTAX", None
        task_id = canonical_id(args[0])
        task = self.registry.find(task_id) if task_id is not None else None
        if task_id is None:
            return "ERR ARG", None
        if task is None:
            return "ERR NOT_FOUND", None
        changes = self._read_changes(task, args[1:])
        if changes is None:
            return "ERR ARG", None
        self.journal.capture(self.registry)
        for key, value in changes.items():
            setattr(task, key, value)
        if task.status == STATUS_DONE:
            task.progress = 100
        return None, f"OK UPDATE {task_id}"

    def remove(self, args):
        """Remove one live task after arity and identifier checks."""
        if len(args) != 1:
            return "ERR SYNTAX", None
        task_id = canonical_id(args[0])
        if task_id is None:
            return "ERR ARG", None
        if self.registry.find(task_id) is None:
            return "ERR NOT_FOUND", None
        self.journal.capture(self.registry)
        self.registry.remove(task_id)
        return None, f"OK REMOVE {task_id}"

    def rollback(self, args):
        """Undo a validated number of successful mutations."""
        if len(args) != 1:
            return "ERR SYNTAX", None
        count = parse_int(args[0])
        if count is None or count < 0:
            return "ERR ARG", None
        if count > self.journal.size():
            return "ERR RANGE", None
        self.journal.rollback(self.registry, count)
        return None, f"OK ROLLBACK n={count}"
