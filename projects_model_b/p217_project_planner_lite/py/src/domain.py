"""Domain entities, status vocabulary, scoring and transition invariants."""
from dataclasses import dataclass

TODO = "TODO"
DOING = "DOING"
DONE = "DONE"
BLOCKED = "BLOCKED"
STATUSES = (TODO, DOING, DONE, BLOCKED)

STATUS_BONUS = {TODO: 0, DOING: 40, DONE: 120, BLOCKED: -60}
TRANSITIONS = {
    TODO: (DOING, BLOCKED),
    DOING: (DONE, BLOCKED, TODO),
    BLOCKED: (TODO, DOING),
    DONE: (TODO,),
}
FIELDS = {"prio": (0, 10), "est": (1, 100), "due": (0, 10000)}
MAX_TASKS = 256
MAX_JOURNAL = 128


@dataclass
class Task:
    """One planned task; rev increments on every accepted mutation."""

    tid: str
    title: str
    prio: int
    est: int
    due: int
    status: str = TODO
    rev: int = 1

    def score(self):
        """Integer priority score, deterministic across all ports."""
        return self.prio * 100 + self.est * 3 + STATUS_BONUS[self.status] - self.due // 10

    def clone(self):
        """Return an independent copy for journal snapshots."""
        return Task(self.tid, self.title, self.prio, self.est, self.due, self.status, self.rev)


def is_status(raw):
    """True when raw is one of the four canonical statuses."""
    return raw in STATUSES


def can_move(src, dst):
    """True when the workflow permits src -> dst."""
    return dst in TRANSITIONS[src]


def is_late(task, tick):
    """True when the task misses its deadline and is not finished."""
    return task.due <= tick and task.status != DONE


def trunc_div(total, count):
    """Divide toward zero so negative sums agree with C/C++/JS."""
    if count <= 0:
        return 0
    quotient = abs(total) // count
    return quotient if total >= 0 else -quotient
