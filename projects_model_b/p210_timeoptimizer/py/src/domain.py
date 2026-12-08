"""Domain entities, protocol codes, and invariant-preserving task builders."""

from dataclasses import dataclass, field
from lexer import decode_id, decode_deps, decode_flag, decode_int

ERR_SYNTAX = "SYNTAX"
ERR_COMMAND = "COMMAND"
ERR_ARG = "ARG"
ERR_NOT_FOUND = "NOT_FOUND"
ERR_CONFLICT = "CONFLICT"
ERR_CYCLE = "CYCLE"
ERR_LIMIT = "LIMIT"

MAX_TASKS = 64
MAX_DEPS = 8
DUR_MIN, DUR_MAX = 1, 480
PRIO_MIN, PRIO_MAX = 1, 5
DUE_MAX = 100000
LIMIT_MAX = 1000


class DomainError(Exception):
    """Carries a stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class Task:
    """A schedulable unit with an integer duration, priority, and deadline."""
    ident: str
    dur: int
    prio: int
    due: int
    deps: list = field(default_factory=list)
    done: int = 0

    def clone(self):
        """Deep-copy the mutable dependency vector."""
        return Task(self.ident, self.dur, self.prio, self.due, list(self.deps), self.done)


TASK_FIELDS = {"id", "dur", "prio", "due", "deps", "done"}


def require_fields(values, allowed):
    """Reject unknown keys or missing required keys."""
    if any(key not in allowed for key in values):
        raise DomainError(ERR_ARG)
    if "id" not in values:
        raise DomainError(ERR_ARG)


def build_task(values):
    """Validate and construct a fresh task from ADD arguments."""
    require_fields(values, TASK_FIELDS)
    ident = decode_id(values.get("id", ""))
    dur = decode_int(values.get("dur", ""), DUR_MIN, DUR_MAX)
    prio = decode_int(values.get("prio", ""), PRIO_MIN, PRIO_MAX)
    due = decode_int(values.get("due", ""), 0, DUE_MAX)
    deps = decode_deps(values["deps"]) if "deps" in values else []
    done = decode_flag(values["done"]) if "done" in values else 0
    if None in (ident, dur, prio, due, deps, done) or len(deps) > MAX_DEPS:
        raise DomainError(ERR_ARG)
    return Task(ident, dur, prio, due, deps, done)


def apply_update(task, values):
    """Return a validated copy with only the supplied writable fields changed."""
    require_fields(values, TASK_FIELDS)
    updates = {key: value for key, value in values.items() if key != "id"}
    if not updates:
        raise DomainError(ERR_ARG)
    result = task.clone()
    if "dur" in updates:
        result.dur = decode_int(updates["dur"], DUR_MIN, DUR_MAX)
    if "prio" in updates:
        result.prio = decode_int(updates["prio"], PRIO_MIN, PRIO_MAX)
    if "due" in updates:
        result.due = decode_int(updates["due"], 0, DUE_MAX)
    if "done" in updates:
        result.done = decode_flag(updates["done"])
    if "deps" in updates:
        result.deps = decode_deps(updates["deps"])
    if None in (result.dur, result.prio, result.due, result.done, result.deps):
        raise DomainError(ERR_ARG)
    if len(result.deps) > MAX_DEPS or result.ident in result.deps:
        raise DomainError(ERR_ARG)
    return result
