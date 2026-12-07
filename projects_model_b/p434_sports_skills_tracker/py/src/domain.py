"""Domain entity and invariant definitions."""

MIN_LEVEL = 1
MAX_LEVEL = 5
MAX_TARGET = 100000
MAX_REPS = 10000
MAX_SCORE = 100


class Skill:
    """A single tracked sports skill record."""
    __slots__ = ("sid", "name", "sport", "level", "target", "reps", "sessions", "best", "last")

    def __init__(self, sid, name, sport, level, target):
        self.sid = sid
        self.name = name
        self.sport = sport
        self.level = level
        self.target = target
        self.reps = 0
        self.sessions = 0
        self.best = 0
        self.last = 0

    def copy(self):
        """Return an independent snapshot copy."""
        other = Skill(self.sid, self.name, self.sport, self.level, self.target)
        other.reps = self.reps
        other.sessions = self.sessions
        other.best = self.best
        other.last = self.last
        return other


def build_skill(sid, name, sport, level, target):
    """Validate primitives and construct a fresh skill, else raise ValueError."""
    if not (sid and name and sport):
        raise ValueError("atom")
    if level < MIN_LEVEL or level > MAX_LEVEL:
        raise ValueError("level")
    if target < 1 or target > MAX_TARGET:
        raise ValueError("target")
    return Skill(sid, name, sport, level, target)
