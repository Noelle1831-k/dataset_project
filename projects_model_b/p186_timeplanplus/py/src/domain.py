"""Domain entities, constants and invariant helpers."""
from dataclasses import dataclass

OPEN = "OPEN"
DONE = "DONE"
CHECK = "check"
SKIP = "skip"


@dataclass
class Task:
    id: str
    title: str
    priority: int
    estimate: int
    deadline: int
    done: int = 0

    def status(self):
        """Return the derived completion state."""
        return DONE if self.done >= self.estimate else OPEN

    def ratio_bp(self):
        """Return capped completion basis points without float arithmetic."""
        raw = 10000 if self.estimate == 0 else self.done * 10000 // self.estimate
        return min(10000, raw)


@dataclass
class Habit:
    id: str
    target: int
    checks: int = 0
    streak: int = 0
    best: int = 0

    def record(self, action):
        """Apply one habit check or skip and keep the best streak."""
        if action == CHECK:
            self.checks += 1
            self.streak += 1
            if self.streak > self.best:
                self.best = self.streak
        else:
            self.streak = 0


@dataclass
class Slot:
    task_id: str
    start: int
    minutes: int

    def end(self):
        """Exclusive end minute of the reserved interval."""
        return self.start + self.minutes


def task_from_fields(values):
    """Build a task from already validated scalar values."""
    return Task(values["id"], values["title"], values["priority"],
                values["estimate"], values["deadline"], 0)
