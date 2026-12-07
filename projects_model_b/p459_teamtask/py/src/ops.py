"""Transactional task operations with policy enforcement."""
from domain import UPDATE_FIELDS, build_task, valid_status, valid_transition
from lexer import bounded_integer, split_assignment, valid_identifier

FIELD_RANGES = {"priority": (1, 5), "points": (0, 1000), "due": (0, 365)}


class OperationEngine:
    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def create(self, args):
        if len(args) != 5:
            return ["ERR ARGS"]
        task_id, owner = args[0], args[1]
        if not valid_identifier(task_id) or not valid_identifier(owner):
            return ["ERR NAME"]
        priority, error = bounded_integer(args[2], 1, 5)
        if error:
            return ["ERR " + error]
        points, error = bounded_integer(args[3], 0, 1000)
        if error:
            return ["ERR " + error]
        due, error = bounded_integer(args[4], 0, 365)
        if error:
            return ["ERR " + error]
        if self.registry.exists(task_id):
            return ["ERR EXISTS"]
        snapshot = self.registry.snapshot()
        self.registry.insert(build_task(task_id, owner, priority, points, due))
        self.journal.record(snapshot)
        return ["OK CREATE " + task_id]

    def update(self, args):
        if len(args) < 2:
            return ["ERR ARGS"]
        task_id = args[0]
        if not valid_identifier(task_id):
            return ["ERR NAME"]
        task = self.registry.fetch(task_id)
        if task is None:
            return ["ERR NOTFOUND"]
        staged = {}
        for token in args[1:]:
            key, value = split_assignment(token)
            if key not in UPDATE_FIELDS or key in staged:
                return ["ERR ARGS"]
            if key == "owner":
                if not valid_identifier(value):
                    return ["ERR NAME"]
                staged[key] = value
            elif key == "status":
                if not valid_status(value):
                    return ["ERR STATUS"]
                if not valid_transition(task.status, value):
                    return ["ERR STATE"]
                staged[key] = value
            else:
                low, high = FIELD_RANGES[key]
                number, error = bounded_integer(value, low, high)
                if error:
                    return ["ERR " + error]
                staged[key] = number
        snapshot = self.registry.snapshot()
        for key, value in staged.items():
            setattr(task, key, value)
        self.journal.record(snapshot)
        return ["OK UPDATE " + task_id]

    def remove(self, args):
        if len(args) != 1:
            return ["ERR ARGS"]
        task_id = args[0]
        if not valid_identifier(task_id):
            return ["ERR NAME"]
        if not self.registry.exists(task_id):
            return ["ERR NOTFOUND"]
        snapshot = self.registry.snapshot()
        self.registry.delete(task_id)
        self.journal.record(snapshot)
        return ["OK REMOVE " + task_id]

    def rollback(self, args):
        if len(args) != 1:
            return ["ERR ARGS"]
        count, error = bounded_integer(args[0], 1, 50)
        if error:
            return ["ERR " + error]
        if self.journal.empty():
            return ["ERR EMPTY"]
        actual, snapshot = self.journal.rewind(count)
        self.registry.restore(snapshot)
        return ["OK ROLLBACK %d" % actual]
