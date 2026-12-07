"""Stateful travel operations, policy checks, and journal triggers."""
from domain import apply_changes, build_trip, decode_word, decode_int


def _result(code, lines=None):
    return {"ok": not code, "code": code, "lines": lines or []}


class OperationEngine:
    """Coordinates validation, registry mutation, and undo recording."""
    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def add(self, fields):
        trip, error = build_trip(fields)
        if error:
            return _result(error)
        error = self.registry.add(trip)
        if error:
            return _result(error)
        self.journal.record_add(trip)
        return _result("", ["OK ADD id=" + trip.id])

    def update(self, fields):
        trip_id, error = decode_word(fields.get("id", ""), 24)
        if error:
            return _result("MISSING_ARG" if "id" not in fields else error)
        current = self.registry.get(trip_id)
        if current is None:
            return _result("NOT_FOUND")
        changes = {key: value for key, value in fields.items() if key != "id"}
        updated, error = apply_changes(current, changes)
        if error:
            return _result(error)
        self.journal.record_update(current)
        self.registry.replace(updated)
        return _result("", ["OK UPDATE id=%s changed=%d" % (trip_id, len(changes))])

    def remove(self, fields):
        if set(fields) != {"id"}:
            return _result("BAD_ARG" if "id" in fields else "MISSING_ARG")
        trip_id, error = decode_word(fields["id"], 24)
        if error:
            return _result(error)
        current = self.registry.get(trip_id)
        if current is None:
            return _result("NOT_FOUND")
        self.journal.record_remove(current)
        self.registry.remove(trip_id)
        return _result("", ["OK REMOVE id=" + trip_id])

    def rollback(self, fields):
        if any(key != "steps" for key in fields):
            return _result("BAD_ARG")
        raw = fields.get("steps", "1")
        steps, error = decode_int(raw, 1, 500)
        if error:
            return _result("MISSING_ARG" if "steps" not in fields else error)
        if steps > self.journal.depth():
            return _result("EMPTY")
        self.journal.rollback(self.registry, steps)
        return _result("", ["OK ROLLBACK steps=%d" % steps])
