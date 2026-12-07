"""Stateful race operations and policy guards."""

from domain import BAN_LIMIT, award_points, make_racer, race_time


class OperationError(Exception):
    """Operation failure with a stable CLI error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class OperationEngine:
    """Applies commands that mutate racers and the championship table."""

    def __init__(self, repository, journal):
        self.repository = repository
        self.journal = journal

    def register(self, racer_id, car, pace, grip):
        """Create a READY racer after duplicate and invariant checks."""
        if self.repository.get(racer_id) is not None:
            raise OperationError("DUPLICATE")
        racer = make_racer(racer_id, car, pace, grip)
        self.journal.record(self.repository)
        self.repository.add(racer)
        return racer

    def sprint(self, racer_id, laps, traffic, weather):
        """Run one deterministic sprint and update points and best time."""
        racer = self.repository.get(racer_id)
        if racer is None:
            raise OperationError("NOT_FOUND")
        if racer.penalty >= BAN_LIMIT or racer.status == "BANNED":
            raise OperationError("BANNED")
        total = race_time(racer, laps, traffic, weather)
        points = award_points(total)
        self.journal.record(self.repository)
        racer.score += points
        racer.runs += 1
        racer.best_ms = total if racer.best_ms < 0 else min(racer.best_ms, total)
        racer.status = "RACED"
        return {"time": total, "points": points, "racer": racer}

    def penalty(self, racer_id, points):
        """Add penalty points and escalate a racer to PENALTY or BANNED."""
        racer = self.repository.get(racer_id)
        if racer is None:
            raise OperationError("NOT_FOUND")
        self.journal.record(self.repository)
        racer.penalty += points
        racer.status = "BANNED" if racer.penalty >= BAN_LIMIT else "PENALTY"
        return racer
