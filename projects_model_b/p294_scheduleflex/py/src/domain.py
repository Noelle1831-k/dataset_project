"""ScheduleFlex entities, constants, and pure invariant checks."""

from dataclasses import dataclass

MIN_PRIORITY = 0
MAX_PRIORITY = 100
MIN_DURATION = 1
MAX_DURATION = 480
HORIZON_END = 10080
UNSCHEDULED = "UNSCHEDULED"
SCHEDULED = "SCHEDULED"


@dataclass
class Task:
    """A schedulable unit; start is -1 while it remains unscheduled."""

    id: str
    name: str
    prio: int
    dur: int
    deadline: int
    start: int = -1

    @property
    def end(self):
        return -1 if self.start < 0 else self.start + self.dur

    @property
    def scheduled(self):
        return self.start >= 0

    @property
    def status(self):
        return SCHEDULED if self.scheduled else UNSCHEDULED

    def clone(self):
        """Copy a task so speculative updates cannot alter repository state."""
        return Task(self.id, self.name, self.prio, self.dur, self.deadline, self.start)

    def to_record(self):
        return (self.id, self.name, self.prio, self.dur, self.deadline, self.start)


def task_from_record(record):
    """Rebuild a task from the compact tuple used in rollback snapshots."""
    return Task(*record)


def valid_values(name, prio, dur, deadline):
    """Return True when a complete task value set satisfies domain bounds."""
    return (
        bool(name)
        and MIN_PRIORITY <= prio <= MAX_PRIORITY
        and MIN_DURATION <= dur <= MAX_DURATION
        and 0 <= deadline <= HORIZON_END
    )


def valid_window(begin, end):
    """Availability intervals must be positive and lie on the horizon."""
    return 0 <= begin < end <= HORIZON_END


def fits_window(start, dur, begin, end):
    """Check a half-open reservation against an availability interval."""
    return start >= begin and start + dur <= end


def overlaps(start, dur, other_start, other_dur):
    """Check whether two half-open reservations intersect."""
    return start < other_start + other_dur and other_start < start + dur


def interval_conflicts(start, dur, reservations):
    """Return True if a reservation collides with any existing interval."""
    for other_start, other_dur in reservations:
        if overlaps(start, dur, other_start, other_dur):
            return True
    return False
