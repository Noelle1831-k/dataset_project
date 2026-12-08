"""Schedule entities, shared constants and interval invariants."""

CATEGORIES = {"WORK", "LEARN", "HEALTH", "PERSONAL"}
STATUSES = {"ACTIVE", "DONE"}
DAY_MINUTES = 1440


class Task:
    """A requested availability window plus its committed schedule slot."""

    def __init__(self, task_id, title, priority, duration, window_start, window_end,
                 category, status, slot_start=-1):
        self.id = task_id
        self.title = title
        self.priority = priority
        self.duration = duration
        self.window_start = window_start
        self.window_end = window_end
        self.category = category
        self.status = status
        self.slot_start = slot_start

    @property
    def slot_end(self):
        """End minute of the reservation, or -1 when unallocated."""
        return -1 if self.slot_start < 0 else self.slot_start + self.duration

    @property
    def slack(self):
        """Minutes of unused room in the requested availability window."""
        return self.window_end - self.window_start - self.duration

    def occupies(self):
        """Whether this entity currently reserves an ACTIVE timeline interval."""
        return self.status == "ACTIVE" and self.slot_start >= 0

    def clone(self):
        """Return an independent value copy used for transactional updates."""
        return Task(self.id, self.title, self.priority, self.duration,
                    self.window_start, self.window_end, self.category,
                    self.status, self.slot_start)

    def to_dict(self):
        """Serialize into a snapshot-friendly plain dictionary."""
        return {"id": self.id, "title": self.title, "priority": self.priority,
                "duration": self.duration, "window_start": self.window_start,
                "window_end": self.window_end, "category": self.category,
                "status": self.status, "slot_start": self.slot_start}

    @classmethod
    def from_dict(cls, data):
        """Rebuild an entity from a journal snapshot dictionary."""
        return cls(data["id"], data["title"], data["priority"], data["duration"],
                   data["window_start"], data["window_end"], data["category"],
                   data["status"], data["slot_start"])


def overlaps(start_a, end_a, start_b, end_b):
    """Half-open interval intersection predicate."""
    return start_a < end_b and start_b < end_a


def make_task(task_id, title, priority, duration, window, category, status="ACTIVE"):
    """Validate cross-field invariants and build a detached task entity."""
    if duration > window[1] - window[0]:
        raise ValueError("E_VALUE")
    if category not in CATEGORIES or status not in STATUSES:
        raise ValueError("E_VALUE")
    return Task(task_id, title, priority, duration, window[0], window[1], category, status)
