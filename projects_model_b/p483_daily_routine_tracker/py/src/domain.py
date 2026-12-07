"""Routine entities, schedule constants, and invariant helpers."""
from dataclasses import dataclass, field
from typing import List

SLOTS = 28
DAYS_PER_CYCLE = 7
WEEKDAY_NAMES = ("MON", "TUE", "WED", "THU", "FRI", "SAT", "SUN")
STATUS_NO_DATA = "NO_DATA"
STATUS_ON_TRACK = "ON_TRACK"
STATUS_AT_RISK = "AT_RISK"
STATUS_OFF_TRACK = "OFF_TRACK"
METRIC_NAMES = ("score", "minutes", "adherence", "streak")

@dataclass
class Routine:
    """A tracked routine with one optional log per horizon slot."""
    id: str
    name: str
    target: int
    priority: int
    days_mask: int
    logs: List[int] = field(default_factory=lambda: [-1] * SLOTS)


def build_routine(rid, name, target, priority, days_mask):
    """Build a routine after enforcing the domain invariants."""
    if not 1 <= target <= 1440:
        raise ValueError("target")
    if not 1 <= priority <= 5:
        raise ValueError("priority")
    if not 0 < days_mask < 128:
        raise ValueError("days")
    return Routine(rid, name, target, priority, days_mask)


def clone_routine(routine):
    """Return a deep-enough copy for journal snapshots."""
    return Routine(routine.id, routine.name, routine.target,
                   routine.priority, routine.days_mask, list(routine.logs))


def weekday_mask(index):
    """Return the bit for a zero-based weekday index."""
    return 1 << index


def is_scheduled(days_mask, slot):
    """Check whether a horizon slot falls on a selected weekday."""
    return bool(days_mask & weekday_mask(slot % DAYS_PER_CYCLE))


def days_label(days_mask):
    """Render a bit mask as a canonical comma-separated weekday list."""
    names = [name for index, name in enumerate(WEEKDAY_NAMES)
             if days_mask & weekday_mask(index)]
    return ",".join(names)


def status_for(logged, adherence_bp):
    """Map integer adherence into the public status vocabulary."""
    if logged == 0:
        return STATUS_NO_DATA
    if adherence_bp >= 7000:
        return STATUS_ON_TRACK
    if adherence_bp >= 4000:
        return STATUS_AT_RISK
    return STATUS_OFF_TRACK


def scheduled_count(days_mask):
    """Count scheduled slots in the fixed four-week horizon."""
    return days_mask.bit_count() * 4
