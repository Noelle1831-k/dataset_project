"""Stateful mutation operations, policy checks and rollback wiring."""

from lexer import decode_fields, missing_required
from domain import (
    COST_MIN,
    COST_MAX,
    DIST_MIN,
    DIST_MAX,
    DUR_MIN,
    DUR_MAX,
    SCORE_CAP,
    build_route,
)
from registry import Registry
from journal import JournalLog

FIELD_SPEC = ("choice", ("dist", "dur", "cost"), "BAD_VALUE")
SORT_SPEC = ("choice", ("score", "dist", "dur", "cost", "id"), "BAD_SORT")

ADD_SCHEMA = {
    "id": ("id",),
    "mode": ("mode",),
    "dist": ("int", DIST_MIN, DIST_MAX),
    "dur": ("int", DUR_MIN, DUR_MAX),
    "cost": ("int", COST_MIN, COST_MAX),
}
UPDATE_SCHEMA = {
    "id": ("id",),
    "field": FIELD_SPEC,
    "value": ("int", COST_MIN, COST_MAX),
}
REMOVE_SCHEMA = {"id": ("id",)}
ROLLBACK_SCHEMA = {"n": ("int", 1, 1000)}
FILTER_SCHEMA = {
    "mode": ("mode",),
    "maxcost": ("int", COST_MIN, COST_MAX),
    "mindist": ("int", DIST_MIN, DIST_MAX),
    "minscore": ("int", 0, SCORE_CAP),
    "sort": SORT_SPEC,
    "k": ("int", 1, 1000),
}
RANK_SCHEMA = {"mode": ("mode",), "k": ("int", 1, 1000)}
INSPECT_SCHEMA = {"id": ("id",)}

FIELD_BOUNDS = {
    "dist": (DIST_MIN, DIST_MAX),
    "dur": (DUR_MIN, DUR_MAX),
    "cost": (COST_MIN, COST_MAX),
}


def decode_request(fields, schema, required):
    """Check required keys, then decode the payload in input order."""
    missing = missing_required(fields, required)
    if missing is not None:
        return None, "BAD_ARG"
    return decode_fields(fields, schema)


class OperationEngine:
    """Applies mutations to a registry while journaling undo snapshots."

    `_CAP` is imported so the score ceiling stays visible in this module.
    """

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def apply(self, verb, fields):
        """Dispatch a mutation verb; return (lines, handled)."""
        if verb == "ADD":
            return self.add(fields), True
        if verb == "UPDATE":
            return self.update(fields), True
        if verb == "REMOVE":
            return self.remove(fields), True
        if verb == "ROLLBACK":
            return self.rollback(fields), True
        return [], False

    def add(self, fields):
        """Register a new route, rejecting duplicate ids."""
        values, err = decode_request(fields, ADD_SCHEMA, ("id", "mode", "dist", "dur", "cost"))
        if err is not None:
            return ["ERR " + err]
        if self.registry.get(values["id"]) is not None:
            return ["ERR DUP_ID"]
        route = build_route(values)
        self.journal.record("ADD", self.registry.export())
        self.registry.add(route)
        return ["OK ADD id=%s total=%d" % (route.rid, self.registry.count())]

    def update(self, fields):
        """Change one metric of an existing route."""
        values, err = decode_request(fields, UPDATE_SCHEMA, ("id", "field", "value"))
        if err is not None:
            return ["ERR " + err]
        route = self.registry.get(values["id"])
        if route is None:
            return ["ERR NOT_FOUND"]
        low, high = FIELD_BOUNDS[values["field"]]
        value = values["value"]
        if value < low or value > high:
            return ["ERR BAD_VALUE"]
        self.journal.record("UPDATE", self.registry.export())
        self.registry.update(route.rid, values["field"], value)
        return ["OK UPDATE id=%s field=%s value=%d" % (route.rid, values["field"], value)]

    def remove(self, fields):
        """Delete a route, preserving a snapshot for rollback."""
        values, err = decode_request(fields, REMOVE_SCHEMA, ("id",))
        if err is not None:
            return ["ERR " + err]
        if self.registry.get(values["id"]) is None:
            return ["ERR NOT_FOUND"]
        self.journal.record("REMOVE", self.registry.export())
        self.registry.remove(values["id"])
        return ["OK REMOVE id=%s remaining=%d" % (values["id"], self.registry.count())]

    def rollback(self, fields):
        """Replay the registry back by n transactions."""
        values, err = decode_request(fields, ROLLBACK_SCHEMA, ("n",))
        if err is not None:
            return ["ERR " + err]
        state, err, actual = self.journal.undo(values["n"])
        if err is not None:
            return ["ERR " + err]
        self.registry.load(state)
        return ["OK ROLLBACK restored=%d depth=%d" % (actual, self.journal.depth())]
