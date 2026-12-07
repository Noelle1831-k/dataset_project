"""Domain entities and invariants for rehabilitation plans."""

from dataclasses import dataclass
from enum import IntEnum


class Status(IntEnum):
    OK = 0
    BAD_ARG = 1
    NOT_FOUND = 2
    EMPTY = 3
    STATE = 4


SORT_KEYS = ("id", "level", "impact")
ALERT_PAIN = "PAIN"
ALERT_ADHERENCE = "ADHERENCE"
ALERT_COMPLETION = "COMPLETION"


@dataclass
class Exercise:
    ex_id: str
    name: str
    condition: str
    level: int
    reps: int
    hold: int
    impact: int

    def clone(self):
        return Exercise(self.ex_id, self.name, self.condition, self.level,
                        self.reps, self.hold, self.impact)


@dataclass
class Enrollment:
    patient: str
    ex_id: str
    days: int
    goal: int

    def clone(self):
        return Enrollment(self.patient, self.ex_id, self.days, self.goal)


@dataclass
class Session:
    patient: str
    ex_id: str
    reps: int
    pain: int
    adherence: int

    def clone(self):
        return Session(self.patient, self.ex_id, self.reps, self.pain,
                       self.adherence)


def make_exercise(ex_id, name, condition, level, reps, hold, impact):
    """Build a validated catalog entity, or return None on a bad invariant."""
    if not ex_id or not condition or level < 1 or level > 5:
        return None
    if reps < 1 or reps > 50 or hold < 0 or hold > 60:
        return None
    if impact < 0 or impact > 100:
        return None
    return Exercise(ex_id, name or ex_id, condition, level, reps, hold, impact)


def session_status(reps, pain, adherence):
    """Classify one session for the state machine."""
    if reps < 0 or pain < 0 or adherence < 0:
        return Status.BAD_ARG
    if pain >= 7 or adherence < 60:
        return Status.STATE
    return Status.OK
