"""Stateful registration, tuning and run-scoring operations."""

from lexer import decode_text, decode_int, require_keys, LexError
from domain import build_car, apply_tune, record_run, drift_score

class OperationError(Exception):
    """A domain policy rejection with a stable error code."""

    def __init__(self, code, detail=None):
        super().__init__(code)
        self.code = code
        self.detail = detail

class OperationEngine:
    """Coordinates validation, repository writes and journal capture."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, fields):
        """Create a unique car after validating every supplied field."""
        require_keys(fields, ("car", "name", "power", "grip", "weight"))
        try:
            car = build_car(fields)
        except LexError as exc:
            raise OperationError(exc.code) from exc
        if self.registry.has(car.car_id):
            raise OperationError("DUPLICATE", car.car_id)
        self.journal.capture()
        if self.registry.add(car) is None:
            raise OperationError("BAD_ARG")
        return {"car": car.car_id, "name": car.name}

    def tune(self, fields):
        """Apply a bounded setup delta to one existing car."""
        require_keys(fields, ("car", "power", "grip"))
        try:
            car_id = decode_text(fields["car"])
            power_delta = decode_int(fields["power"])
            grip_delta = decode_int(fields["grip"])
        except LexError as exc:
            raise OperationError(exc.code) from exc
        if power_delta < -40 or power_delta > 40 or grip_delta < -40 or grip_delta > 40:
            raise OperationError("BAD_ARG")
        car = self.registry.get(car_id)
        if car is None:
            raise OperationError("NOT_FOUND", car_id)
        self.journal.capture()
        apply_tune(car, power_delta, grip_delta)
        return {"car": car_id, "power": car.power, "grip": car.grip}

    def run(self, fields):
        """Validate one drift attempt, score it and persist the record."""
        require_keys(fields, ("car", "angle", "combo", "speed"))
        try:
            car_id = decode_text(fields["car"])
            angle = decode_int(fields["angle"])
            combo = decode_int(fields["combo"])
            speed = decode_int(fields["speed"])
        except LexError as exc:
            raise OperationError(exc.code) from exc
        if angle < 0 or angle > 90 or combo < 0 or combo > 10 or speed < 0 or speed > 200:
            raise OperationError("BAD_ARG")
        car = self.registry.get(car_id)
        if car is None:
            raise OperationError("NOT_FOUND", car_id)
        self.journal.capture()
        score = drift_score(car.power, car.grip, car.weight, angle, combo, speed)
        record_run(car, score)
        self.registry.note_run()
        return {"car": car_id, "score": score, "best": car.best, "runs": car.runs}

    def rollback(self, steps):
        """Delegate snapshot replay to the journal module."""
        return self.journal.rollback(steps)
