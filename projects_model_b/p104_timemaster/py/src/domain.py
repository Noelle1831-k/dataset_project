"""Task entities, status vocabulary and numeric invariants."""
from dataclasses import dataclass

STATES = ("pending", "done", "skipped")
DAY_MIN, DAY_MAX = 0, 6
START_MIN, START_MAX = 0, 1439
DUR_MIN, DUR_MAX = 1, 720
PRI_MIN, PRI_MAX = 1, 5
CAPACITY_PER_DAY = 480
OVERLOAD_LIMIT = 600

FIELD_BOUNDS = {
    "day": (DAY_MIN, DAY_MAX),
    "start": (START_MIN, START_MAX),
    "dur": (DUR_MIN, DUR_MAX),
    "pri": (PRI_MIN, PRI_MAX),
}


@dataclass
class Task:
    """One scheduled block of work."""

    tid: str
    day: int
    start: int
    dur: int
    pri: int
    state: str = "pending"

    def end(self):
        """Exclusive minute-of-day where the block stops."""
        return self.start + self.dur

    def snapshot(self):
        """Immutable before-image used by the journal."""
        return (self.tid, self.day, self.start, self.dur, self.pri, self.state)

    def copy(self):
        """Deep copy so updates can be validated before commit."""
        return Task(self.tid, self.day, self.start, self.dur, self.pri, self.state)


def in_range(value, lo, hi):
    return lo <= value <= hi


def range_ok(field, value):
    """Check one integer field against its declared inclusive bounds."""
    bounds = FIELD_BOUNDS.get(field)
    return bounds is not None and in_range(value, bounds[0], bounds[1])


def valid_state(token):
    return token in STATES


def overlaps(a, b):
    """Half-open interval intersection on the same day."""
    return a.day == b.day and a.start < b.end() and b.start < a.end()


def task_from_snapshot(snap):
    """Rebuild a Task from its journal before-image tuple."""
    return Task(snap[0], snap[1], snap[2], snap[3], snap[4], snap[5])
