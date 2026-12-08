"""Stateful mutations, policy rules and rollback orchestration."""
from domain import CHECK, Habit, SKIP, Task, task_from_fields
from lexer import has_keys, to_int, valid_id, valid_title

FIELDS = ("mode", "id", "title", "priority", "estimate", "deadline")


class OperationEngine:
    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def task(self, pairs):
        """Create, update, or remove a task atomically."""
        if not has_keys(pairs, ("mode", "id"), FIELDS):
            return ["ERR SYNTAX"]
        mode = pairs["mode"]
        task_id = pairs["id"]
        if mode not in ("add", "update", "remove") or not valid_id(task_id):
            return ["ERR BAD_ARG"]
        if mode == "add":
            if not {"title", "priority", "estimate", "deadline"}.issubset(pairs):
                return ["ERR SYNTAX"]
            if task_id in self.registry.tasks:
                return ["ERR EXISTS"]
            title = pairs["title"]
            priority = to_int(pairs["priority"], 1, 5)
            estimate = to_int(pairs["estimate"], 1, 480)
            deadline = to_int(pairs["deadline"], 1, 365)
            if not valid_title(title) or priority is None or estimate is None or deadline is None:
                return ["ERR BAD_ARG"]
            self.journal.record(self.registry)
            self.registry.add_task(task_from_fields({"id": task_id, "title": title,
                "priority": priority, "estimate": estimate, "deadline": deadline}))
            return ["OK TASK ADD " + task_id]
        task = self.registry.get_task(task_id)
        if task is None:
            return ["ERR NOT_FOUND"]
        if mode == "remove":
            if len(pairs) != 2:
                return ["ERR SYNTAX"]
            self.journal.record(self.registry)
            self.registry.remove_task(task_id)
            return ["OK TASK REMOVE " + task_id]
        changes = set(pairs) - {"mode", "id"}
        if not changes:
            return ["ERR SYNTAX"]
        if "title" in changes and not valid_title(pairs["title"]):
            return ["ERR BAD_ARG"]
        if "priority" in changes and to_int(pairs["priority"], 1, 5) is None:
            return ["ERR BAD_ARG"]
        if "estimate" in changes and to_int(pairs["estimate"], 1, 480) is None:
            return ["ERR BAD_ARG"]
        if "deadline" in changes and to_int(pairs["deadline"], 1, 365) is None:
            return ["ERR BAD_ARG"]
        self.journal.record(self.registry)
        for key in changes:
            value = pairs[key] if key == "title" else int(pairs[key])
            setattr(task, key, value)
        return ["OK TASK UPDATE " + task_id]

    def slot(self, pairs):
        """Reserve a non-overlapping global time interval."""
        if not has_keys(pairs, ("id", "start", "minutes"), ("id", "start", "minutes")):
            return ["ERR SYNTAX"]
        task_id = pairs["id"]
        start = to_int(pairs["start"], 0, 1439)
        minutes = to_int(pairs["minutes"], 1, 240)
        if not valid_id(task_id) or start is None or minutes is None or start + minutes > 1440:
            return ["ERR BAD_ARG"]
        if self.registry.get_task(task_id) is None:
            return ["ERR NOT_FOUND"]
        if len(self.registry.slots) >= 32:
            return ["ERR CAPACITY"]
        other = self.registry.overlap(start, start + minutes)
        if other is not None:
            return ["ERR CONFLICT " + other.task_id]
        self.journal.record(self.registry)
        self.registry.add_slot(task_id, start, minutes)
        return ["OK SLOT %s start=%d end=%d" % (task_id, start, start + minutes)]

    def progress(self, pairs):
        """Accumulate completed minutes and derive DONE."""
        if not has_keys(pairs, ("id", "minutes"), ("id", "minutes")):
            return ["ERR SYNTAX"]
        task_id = pairs["id"]
        minutes = to_int(pairs["minutes"], 1, 480)
        task = self.registry.get_task(task_id)
        if not valid_id(task_id) or minutes is None:
            return ["ERR BAD_ARG"]
        if task is None:
            return ["ERR NOT_FOUND"]
        if task.status() == "DONE":
            return ["ERR STATE"]
        self.journal.record(self.registry)
        task.done += minutes
        return ["OK PROGRESS %s done=%d status=%s" % (task_id, task.done, task.status())]

    def habit(self, pairs):
        """Record a habit check or reset its current streak."""
        if not has_keys(pairs, ("id", "target", "action"), ("id", "target", "action")):
            return ["ERR SYNTAX"]
        habit_id = pairs["id"]
        target = to_int(pairs["target"], 1, 30)
        action = pairs["action"]
        if not valid_id(habit_id) or target is None or action not in (CHECK, SKIP):
            return ["ERR BAD_ARG"]
        self.journal.record(self.registry)
        entity = self.registry.habit(habit_id)
        if entity is None:
            entity = Habit(habit_id, target)
            self.registry.habits[habit_id] = entity
        entity.target = target
        entity.record(action)
        return ["OK HABIT %s checks=%d streak=%d best=%d" %
                (habit_id, entity.checks, entity.streak, entity.best)]

    def rollback(self, pairs):
        """Undo a bounded number of journaled mutations."""
        if not has_keys(pairs, ("steps",), ("steps",)):
            return ["ERR SYNTAX"]
        steps = to_int(pairs["steps"], 1, 50)
        if steps is None:
            return ["ERR BAD_ARG"]
        if not self.journal.undo(self.registry, steps):
            return ["ERR EMPTY"]
        return ["OK ROLLBACK %d history=%d" % (steps, self.journal.depth())]
