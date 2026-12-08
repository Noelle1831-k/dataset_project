"""Stateful operations, validation policy, and rollback orchestration."""

from domain import (ST_BAD_ARG, ST_BAD_ID, ST_EMPTY, ST_LIMIT, ST_NOT_FOUND,
                    ST_OK, ST_RANGE, MAX_POINTS, append_value, make_series,
                    valid_id)
from lexer import parse_int, parse_steps, parse_value, require


class OperationEngine:
    """Mutation service coordinating registry and journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, args):
        require(args, ("id", "label"), ("id", "label"))
        series = make_series(args["id"], args["label"])
        if series is None:
            return ST_BAD_ID
        status = self.registry.add(series)
        if status == ST_OK:
            self.journal.record_register(series.series_id)
        return status

    def ingest(self, args):
        require(args, ("id", "value"), ("id", "value"))
        series_id = args["id"]
        if not valid_id(series_id):
            return ST_BAD_ID
        series = self.registry.find(series_id)
        if series is None:
            return ST_NOT_FOUND
        value = parse_value(args["value"])
        if not append_value(series, value):
            return ST_LIMIT
        self.journal.record_ingest(series_id)
        return ST_OK

    def revise(self, args):
        require(args, ("id", "point", "value"), ("id", "point", "value"))
        series_id = args["id"]
        if not valid_id(series_id):
            return ST_BAD_ID
        series = self.registry.find(series_id)
        if series is None:
            return ST_NOT_FOUND
        if not series.values:
            return ST_EMPTY
        point = parse_int(args["point"], 1, MAX_POINTS)
        if point > len(series.values):
            return ST_RANGE
        value = parse_value(args["value"])
        old_value = series.values[point - 1]
        series.values[point - 1] = value
        self.journal.record_revise(series_id, point - 1, old_value)
        return ST_OK

    def rollback(self, args):
        require(args, ("steps",), ("steps",))
        if len(self.journal) == 0:
            return ST_EMPTY
        steps = parse_steps(args["steps"])
        if steps > len(self.journal):
            return ST_RANGE
        self.journal.undo(self.registry, steps)
        return ST_OK

    def note_bad_arg(self):
        return ST_BAD_ARG
