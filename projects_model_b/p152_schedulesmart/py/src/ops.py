"""Stateful CRUD operations, policy validation, and journaled mutations."""

from domain import DomainError, make_task, updated_task
from lexer import decode_int, only_keys, parse_nonneg
from journal import JournalLog

REGISTER_KEYS = {"id", "name", "duration", "priority", "deadline"}
UPDATE_KEYS = {"id", "name", "duration", "priority", "deadline"}


def _register_task(args):
    if not only_keys(args, REGISTER_KEYS) or set(args) != REGISTER_KEYS:
        return None
    duration = parse_nonneg(args.get("duration"), 1, 100000)
    priority = parse_nonneg(args.get("priority"), 0, 100)
    deadline = parse_nonneg(args.get("deadline"), 0, 1000000)
    if duration is None or priority is None or deadline is None:
        return None
    try:
        return make_task(args["id"], args["name"], duration, priority, deadline)
    except DomainError:
        return None


class OperationEngine:
    """Coordinates repository mutations with the rollback journal."""

    def __init__(self, registry):
        self.registry = registry
        self.journal = JournalLog()

    def register(self, args):
        task = _register_task(args)
        if task is None:
            return ["ERR BAD_ARG"]
        if not self.registry.add(task):
            return ["ERR EXISTS"]
        self.journal.record(self.registry.all())
        return ["OK REGISTER id=%s" % task.task_id]

    def update(self, args):
        if not only_keys(args, UPDATE_KEYS) or "id" not in args:
            return ["ERR BAD_ARG"]
        if len(args) < 2:
            return ["ERR BAD_ARG"]
        task = self.registry.get(args["id"])
        if task is None:
            return ["ERR NOT_FOUND"]
        fields = {}
        if "name" in args:
            fields["name"] = args["name"]
        for key, low, high in (("duration", 1, 100000), ("priority", 0, 100),
                               ("deadline", 0, 1000000)):
            if key in args:
                value = decode_int(args, key, True, 0, low, high)
                if value is None:
                    return ["ERR BAD_ARG"]
                fields[key] = value
        try:
            revised = updated_task(task, fields)
        except DomainError:
            return ["ERR BAD_ARG"]
        self.registry.replace(revised)
        self.journal.record(self.registry.all())
        return ["OK UPDATE id=%s" % revised.task_id]

    def remove(self, args):
        if only_keys(args, {"id"}) and set(args) == {"id"}:
            task_id = args["id"]
        else:
            return ["ERR BAD_ARG"]
        if not self.registry.remove(task_id):
            return ["ERR NOT_FOUND"]
        self.journal.record(self.registry.all())
        return ["OK REMOVE id=%s" % task_id]

    def rollback(self, args):
        if not only_keys(args, {"steps"}) or set(args) != {"steps"}:
            return ["ERR BAD_ARG"]
        steps = decode_int(args, "steps", True, 0, 1, 100000)
        if steps is None:
            return ["ERR BAD_ARG"]
        try:
            restored = self.journal.rollback(steps)
        except DomainError:
            return ["ERR EMPTY"]
        count = self.registry.restore(restored)
        return ["OK ROLLBACK steps=%d restored=%d" % (steps, count)]
