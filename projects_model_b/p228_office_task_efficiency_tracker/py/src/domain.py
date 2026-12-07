"""Task entity, status constants and the integer efficiency formula."""

STATUS_OPEN = "open"
STATUS_DONE = "done"
STATUS_VALUES = (STATUS_OPEN, STATUS_DONE)

CATEGORIES = ("DEEP", "MEET", "ADMIN", "REVIEW", "OPS")
CATEGORY_RANK = {name: rank for rank, name in enumerate(CATEGORIES)}

FOCUS_DEFAULT = 8000
TIME_CAP = 15000
SCORE_CAP = 10000
LATE_STEP = 500
ALERT_FLOOR = 4000
FIELD_COUNT = 9


class Task:
    """One tracked office task with deterministic integer counters."""

    __slots__ = ("tid", "cat", "est", "due", "spent", "weighted", "logs",
                 "status", "done_at")

    def __init__(self, tid, cat, est, due):
        self.tid = tid
        self.cat = cat
        self.est = est
        self.due = due
        self.spent = 0
        self.weighted = 0
        self.logs = 0
        self.status = STATUS_OPEN
        self.done_at = 0

    def add_time(self, minutes, focus):
        """Accumulate logged minutes and their focus weight."""
        self.spent += minutes
        self.weighted += minutes * focus
        self.logs += 1

    def focus_avg(self):
        """Average focus basis points, floored, 0 when nothing is logged."""
        if self.spent <= 0:
            return 0
        return self.weighted // self.spent

    def time_bps(self):
        """Planned-versus-actual time score in basis points."""
        if self.est <= 0 or self.spent <= 0:
            return 0
        ratio = (self.est * 10000) // self.spent
        return TIME_CAP if ratio > TIME_CAP else ratio

    def due_bps(self):
        """Deadline adherence score in basis points."""
        if self.status != STATUS_DONE:
            return 0
        late = self.done_at - self.due
        if late <= 0:
            return 10000
        penalty = LATE_STEP * late
        return 0 if penalty >= 10000 else 10000 - penalty

    def score(self):
        """Composite efficiency score, 0 for open tasks, capped at 10000."""
        if self.status != STATUS_DONE:
            return 0
        raw = (self.time_bps() * 5 + self.focus_avg() * 3
               + self.due_bps() * 2) // 10
        return SCORE_CAP if raw > SCORE_CAP else raw

    def capture(self):
        """Immutable field tuple used by the rollback journal."""
        return (self.tid, self.cat, self.est, self.due, self.spent,
                self.weighted, self.logs, self.status, self.done_at)

    def restore(self, state):
        """Re-apply a captured field tuple."""
        (self.tid, self.cat, self.est, self.due, self.spent,
         self.weighted, self.logs, self.status, self.done_at) = state


def category_of(text):
    """Normalise a category token, or None when it is not registered."""
    name = text.upper()
    return name if name in CATEGORY_RANK else None


def alert_for(task):
    """Return the single deterministic alert suffix for a finished task."""
    if task.score() < ALERT_FLOOR:
        return "ALERT LOW score=%d" % task.score()
    if task.spent > task.est * 2:
        return "ALERT OVERSPEND spent=%d" % task.spent
    return None
