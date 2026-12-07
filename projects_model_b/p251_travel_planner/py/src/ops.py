"""Stateful trip operations: registration, mutation, deletion and rollback."""
from domain import (MAX_BUDGET, MAX_DISTANCE, MAX_PRIORITY, DomainError, build,
                    describe)
from journal import HISTORY_CAP, JournalLog
from lexer import (allow_only, has_all, parse_code, parse_id, parse_int,
                   parse_mode, parse_optional_text)
from registry import Registry

CREATE_KEYS = ("id", "from", "to", "mode", "distance", "budget", "priority")
UPDATE_KEYS = ("id", "from", "to", "mode", "distance", "budget", "priority")


class OperationEngine:
    """Couples the route repository with its rollback journal."""

    __slots__ = ("reg", "journal")

    def __init__(self):
        self.reg = Registry()
        self.journal = JournalLog()


def apply_create(engine, fields):
    """ROUTE: validate, snapshot, then insert a brand new journey."""
    allow_only(fields, CREATE_KEYS)
    has_all(fields, ("id", "from", "to", "mode", "distance", "budget"))
    rid = parse_id(fields, "id")
    origin = parse_code(fields, "from")
    dest = parse_code(fields, "to")
    mode = parse_mode(fields, "mode")
    distance = parse_int(fields, "distance", 0, MAX_DISTANCE)
    budget = parse_int(fields, "budget", 0, MAX_BUDGET)
    priority = parse_int(fields, "priority", 0, MAX_PRIORITY, 50)
    route = build(rid, origin, dest, mode, distance, budget, priority)
    if rid in engine.reg.items:
        raise DomainError("DUPLICATE")
    engine.journal.push(engine.reg)
    engine.reg.add(route)
    return ["OK ROUTE " + describe(route)]


def apply_update(engine, fields):
    """UPDATE: merge supplied fields onto a copy and recompute derived values."""
    allow_only(fields, UPDATE_KEYS)
    rid = parse_id(fields, "id")
    current = engine.reg.get(rid)
    if len(fields) == 1:
        raise DomainError("ARG")
    origin = parse_optional_text(fields, "from")
    if origin is None:
        origin = current.origin
    dest = parse_optional_text(fields, "to")
    if dest is None:
        dest = current.dest
    mode = parse_mode(fields, "mode", current.mode)
    distance = parse_int(fields, "distance", 0, MAX_DISTANCE, current.distance)
    budget = parse_int(fields, "budget", 0, MAX_BUDGET, current.budget)
    priority = parse_int(fields, "priority", 0, MAX_PRIORITY, current.priority)
    candidate = build(rid, origin, dest, mode, distance, budget, priority)
    engine.journal.push(engine.reg)
    engine.reg.replace(candidate)
    return ["OK UPDATE " + describe(candidate)]


def apply_remove(engine, fields):
    """REMOVE: delete one route after journaling its pre-state."""
    allow_only(fields, ("id",))
    rid = parse_id(fields, "id")
    engine.reg.get(rid)
    engine.journal.push(engine.reg)
    engine.reg.remove(rid)
    return ["OK REMOVE id=" + rid]


def apply_rollback(engine, fields):
    """ROLLBACK: restore the snapshot captured before the last k mutations."""
    allow_only(fields, ("steps",))
    steps = parse_int(fields, "steps", 1, HISTORY_CAP, 1)
    undone = engine.journal.restore(engine.reg, steps)
    return ["OK ROLLBACK steps=%d restored=%d" % (undone, len(engine.reg))]
