"""Stateful mutation operations, policy checks and overload alerts."""
from domain import Task, OVERLOAD_LIMIT, overlaps, range_ok, valid_state
from lexer import decode_int, is_valid_id, reject_unknown, require_keys

REGISTER_KEYS = ("id", "day", "start", "dur", "pri")
UPDATE_KEYS = ("id", "day", "start", "dur", "pri", "state")


def render_alert(registry, day):
    """Emit a single alert line when committed minutes pass the soft limit."""
    load = registry.day_load(day)
    if load <= OVERLOAD_LIMIT:
        return []
    return ["ALERT day=%d load=%d limit=%d" % (day, load, OVERLOAD_LIMIT)]


class OperationEngine:
    """Mutating commands bound to one registry and one journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _conflicts(self, candidate):
        for other in self.registry.day_tasks(candidate.day):
            if other.tid != candidate.tid and overlaps(candidate, other):
                return True
        return False

    def register(self, args):
        if reject_unknown(args, REGISTER_KEYS):
            return ["ERR ARG_SYNTAX"]
        if require_keys(args, REGISTER_KEYS) is not None:
            return ["ERR ARG_MISSING"]
        tid = args["id"]
        if not is_valid_id(tid):
            return ["ERR ARG_TYPE"]
        numbers = {}
        for key in ("day", "start", "dur", "pri"):
            value = decode_int(args[key])
            if value is None:
                return ["ERR ARG_TYPE"]
            numbers[key] = value
        for key in ("day", "start", "dur", "pri"):
            if not range_ok(key, numbers[key]):
                return ["ERR RANGE"]
        if self.registry.has(tid):
            return ["ERR DUP_ID"]
        task = Task(tid, numbers["day"], numbers["start"], numbers["dur"], numbers["pri"])
        if self._conflicts(task):
            return ["ERR CONFLICT"]
        self.journal.record("register", tid, None)
        self.registry.insert(task)
        head = "OK REGISTER %s day=%d start=%d end=%d pri=%d" % (
            tid, task.day, task.start, task.end(), task.pri)
        return [head] + render_alert(self.registry, task.day)

    def update(self, args):
        if reject_unknown(args, UPDATE_KEYS):
            return ["ERR ARG_SYNTAX"]
        if "id" not in args:
            return ["ERR ARG_MISSING"]
        touched = [key for key in UPDATE_KEYS[1:] if key in args]
        if not touched:
            return ["ERR ARG_MISSING"]
        tid = args["id"]
        if not is_valid_id(tid):
            return ["ERR ARG_TYPE"]
        current = self.registry.get(tid)
        if current is None:
            return ["ERR NOT_FOUND"]
        candidate = current.copy()
        for key in ("day", "start", "dur", "pri"):
            if key in args:
                value = decode_int(args[key])
                if value is None:
                    return ["ERR ARG_TYPE"]
                if not range_ok(key, value):
                    return ["ERR RANGE"]
                setattr(candidate, key, value)
        if "state" in args:
            if not valid_state(args["state"]):
                return ["ERR ARG_TYPE"]
            candidate.state = args["state"]
        if self._conflicts(candidate):
            return ["ERR CONFLICT"]
        self.journal.record("update", tid, current.snapshot())
        self.registry.replace(candidate)
        head = "OK UPDATE %s day=%d start=%d end=%d dur=%d pri=%d state=%s" % (
            tid, candidate.day, candidate.start, candidate.end(),
            candidate.dur, candidate.pri, candidate.state)
        return [head] + render_alert(self.registry, candidate.day)

    def remove(self, args):
        if reject_unknown(args, ("id",)):
            return ["ERR ARG_SYNTAX"]
        if "id" not in args:
            return ["ERR ARG_MISSING"]
        tid = args["id"]
        if not is_valid_id(tid):
            return ["ERR ARG_TYPE"]
        current = self.registry.get(tid)
        if current is None:
            return ["ERR NOT_FOUND"]
        self.journal.record("remove", tid, current.snapshot())
        self.registry.delete(tid)
        return ["OK REMOVE %s" % tid]
