"""Domain entities, status constants and invariant helpers."""

from dataclasses import dataclass

STATUS_OPEN = "OPEN"
STATUS_HOLD = "HOLD"
STATUS_DONE = "DONE"
STATUSES = (STATUS_OPEN, STATUS_HOLD, STATUS_DONE)

STALL_LIMIT = 25
MAX_PROGRESS = 100
MAX_BUDGET = 100000000
MAX_DUE = 100000
MAX_TASKS = 100000


@dataclass
class Project:
    """One tracked project; field values are already validated."""

    pid: str
    title: str
    owner: str
    status: str
    progress: int
    budget: int
    due: int
    tasks: int

    def clone(self):
        """Return a detached copy used by journal snapshots."""
        return Project(self.pid, self.title, self.owner, self.status,
                       self.progress, self.budget, self.due, self.tasks)

    def risk(self):
        """Non-negative integer risk points scaled from remaining budget."""
        remaining = MAX_PROGRESS - self.progress
        return (remaining * self.budget) // 1000

    def to_line(self):
        """Canonical single-line rendering shared by all projections."""
        return ("PROJECT id=%s owner=%s status=%s progress=%d budget=%d "
                "due=%d tasks=%d risk=%d" % (self.pid, self.owner, self.status,
                                             self.progress, self.budget,
                                             self.due, self.tasks, self.risk()))


def build_project(pid, title, owner, budget, due):
    """Create an OPEN project at progress zero."""
    return Project(pid, title, owner, STATUS_OPEN, 0, budget, due, 0)


def valid_status(value):
    """Return the canonical status token or None."""
    if value in STATUSES:
        return value
    return None


def is_stalled(project):
    """Open projects below the stall threshold raise a report alert."""
    return project.status == STATUS_OPEN and project.progress < STALL_LIMIT
