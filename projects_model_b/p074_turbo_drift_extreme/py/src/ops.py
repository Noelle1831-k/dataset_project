"""Stateful drift operations, validation policy and journaled mutations."""

from domain import (MIN_ATTR, MAX_ATTR, build_driver, normalize_car,
                    normalize_track, score_run, apply_run)
from lexer import LexError, is_ident, parse_int, require_keys


class OperationEngine:
    """Coordinates repository mutations with undo snapshots."""

    def __init__(self, repository, journal):
        self.repository = repository
        self.journal = journal

    def _ident(self, fields):
        value = fields.get("id")
        if not is_ident(value):
            raise LexError("bad identifier")
        return value.lower()

    def _attrs(self, fields, required=True):
        values = []
        for key in ("grip", "power", "style"):
            if key not in fields and not required:
                values.append(None)
                continue
            values.append(parse_int(fields.get(key), MIN_ATTR, MAX_ATTR))
        return values

    def register(self, fields):
        """Validate and insert a new competitor, journaling its prior absence."""
        require_keys(fields, ("id", "car", "grip", "power", "style"))
        ident = self._ident(fields)
        car = normalize_car(fields.get("car"))
        if car is None:
            raise LexError("bad car")
        grip, power, style = self._attrs(fields)
        if self.repository.has(ident):
            return ["ERR EXISTS"], False
        self.journal.record("REGISTER", ident, None)
        self.repository.add(build_driver(ident, car, grip, power, style))
        return ["OK REGISTER %s" % ident], False

    def tune(self, fields):
        """Replace setup attributes after capturing the previous driver state."""
        require_keys(fields, ("id", "grip", "power", "style"))
        ident = self._ident(fields)
        driver = self.repository.get(ident)
        if driver is None:
            return ["ERR NOT_FOUND"], False
        grip, power, style = self._attrs(fields)
        before = self.repository.snapshot_state(driver)
        self.journal.record("TUNE", ident, before)
        driver.grip, driver.power, driver.style = grip, power, style
        return ["OK TUNE %s grip=%d power=%d style=%d" %
                (ident, grip, power, style)], False

    def run(self, fields):
        """Judge a drift attempt atomically and update cumulative statistics."""
        require_keys(fields, ("id", "track", "entry", "angle", "combo", "clean"))
        ident = self._ident(fields)
        driver = self.repository.get(ident)
        if driver is None:
            return ["ERR NOT_FOUND"], False
        track = normalize_track(fields.get("track"))
        if track is None:
            raise LexError("bad track")
        entry = parse_int(fields.get("entry"), 10, 200)
        angle = parse_int(fields.get("angle"), 5, 90)
        combo = parse_int(fields.get("combo"), 0, 10)
        clean = parse_int(fields.get("clean"), 0, 1)
        before = self.repository.snapshot_state(driver)
        points = score_run(driver, track, entry, angle, combo, clean)
        self.journal.record("RUN", ident, before)
        apply_run(driver, points)
        return ["OK RUN %s score=%d best=%d runs=%d" %
                (ident, points, driver.best, driver.runs)], False

    def undo(self):
        """Roll back the latest journal entry and report its operation kind."""
        snap = self.journal.pop()
        if snap is None:
            return ["ERR EMPTY"], False
        if snap["state"] is None:
            self.repository.remove(snap["id"])
        else:
            self.repository.restore(self.repository.materialize(snap))
        self.journal.replayed += 1
        return ["OK UNDO %s %s" % (snap["kind"], snap["id"])], False
