"""Domain entities, fixed ranges and invariant checks for schedule tasks."""
from dataclasses import dataclass

PRI_MIN = 1
PRI_MAX = 5
DUR_MIN = 5
DUR_MAX = 480
DUE_MIN = 0
DUE_MAX = 365
TAG_MAX = 12
ID_MAX = 16

BAND_NOW = "NOW"
BAND_SOON = "SOON"
BAND_NEAR = "NEAR"
BAND_LATER = "LATER"


@dataclass
class Task:
    """Immutable-by-convention task record with integer-only scoring."""

    tid: str
    pri: int
    dur: int
    due: int
    tag: str

    def score(self):
        """Total order score: priority plus urgency and short-task bonuses."""
        urgency = max(0, 50 - self.due) * 4
        compact = max(0, 60 - self.dur)
        return self.pri * 200 + urgency + compact

    def band(self):
        """Coarse deadline band used by reports and rankings."""
        if self.due <= 0:
            return BAND_NOW
        if self.due <= 3:
            return BAND_SOON
        if self.due <= 10:
            return BAND_NEAR
        return BAND_LATER

    def key(self):
        """Multi-key sort tuple: score desc, due asc, dur asc, id asc."""
        return (-self.score(), self.due, self.dur, self.tid)

    def clone(self):
        """Return an independent copy for journal snapshots."""
        return Task(self.tid, self.pri, self.dur, self.due, self.tag)


def in_range(name, value, lo, hi):
    """Validate one integer field, returning an error detail or ''."""
    if not isinstance(value, int) or isinstance(value, bool):
        return "type " + name
    if value < lo or value > hi:
        return "range " + name
    return ""


def check_invariants(task):
    """Re-check every field domain on a constructed task."""
    for name, value, lo, hi in (
        ("pri", task.pri, PRI_MIN, PRI_MAX),
        ("dur", task.dur, DUR_MIN, DUR_MAX),
        ("due", task.due, DUE_MIN, DUE_MAX),
    ):
        detail = in_range(name, value, lo, hi)
        if detail:
            return detail
    if not task.tid or len(task.tid) > ID_MAX or not task.tid.isalnum():
        return "word id"
    if not task.tag or len(task.tag) > TAG_MAX or not task.tag.isalnum():
        return "word tag"
    return ""


def build_task(tid, pri, dur, due, tag):
    """Construct a validated task, returning (task, error-detail)."""
    task = Task(tid, pri, dur, due, tag)
    detail = check_invariants(task)
    if detail:
        return None, detail
    return task, ""


def band_counts(tasks):
    """Count deadline bands in registry order."""
    counts = {BAND_NOW: 0, BAND_SOON: 0, BAND_NEAR: 0, BAND_LATER: 0}
    for task in tasks:
        counts[task.band()] += 1
    return counts
