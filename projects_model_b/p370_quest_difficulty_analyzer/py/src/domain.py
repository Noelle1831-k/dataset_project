"""Quest value objects, validation rules, and integer difficulty scoring."""

import re

ID_RE = re.compile(r"^[a-z][a-z0-9_-]{0,23}$")
LIMITS = {"tier": (1, 5), "enemy": (0, 1000), "skills": (0, 20), "time": (0, 600)}
STAT_FIELDS = ("tier", "enemy", "skills", "time")

class DomainError(Exception):
    """Domain rejection carrying a canonical error code."""

    def __init__(self, code, message):
        super().__init__(message)
        self.code = code

class Quest:
    """Immutable quest parameters plus derived difficulty values."""

    def __init__(self, values):
        self.values = dict(values)

    @property
    def qid(self):
        return self.values["id"]

    def score(self):
        """Compute exact basis-point difficulty; cap at 10000."""
        v = self.values
        raw = 1000 + (v["tier"] - 1) * 600 + v["enemy"] * 4
        raw += v["skills"] * 260 + v["time"] * 5
        return min(raw, 10000)

    def band(self):
        score = self.score()
        if score < 3500:
            return "easy"
        if score < 5500:
            return "moderate"
        if score < 7500:
            return "hard"
        return "brutal"

    def alert(self):
        return "yes" if self.score() >= 8000 else "no"

    def with_changes(self, changes):
        merged = dict(self.values)
        merged.update(changes)
        return Quest(merged)

    def line(self):
        v, score = self.values, self.score()
        return (f"QUEST id={self.qid} tier={v['tier']} enemy={v['enemy']} "
                f"skills={v['skills']} time={v['time']} score={score} "
                f"band={self.band()} alert={self.alert()}")

    def snapshot(self):
        return dict(self.values)

def valid_id(raw):
    """Accept short lowercase identifiers used by quest records."""
    return bool(ID_RE.fullmatch(raw))

def require_int(name, raw):
    """Decode a bounded stat, raising a domain error on bad input."""
    if isinstance(raw, int):
        value = raw
    elif raw.isdigit():
        value = int(raw)
    else:
        raise DomainError("BAD_ARG", f"{name} must be an integer")
    low, high = LIMITS[name]
    if value < low or value > high:
        raise DomainError("RANGE", f"{name} outside {low}..{high}")
    return value

def build_quest(raw_fields, changes=None):
    """Validate a complete quest field set and construct the entity."""
    qid = raw_fields.get("id")
    if qid is None or not valid_id(qid):
        raise DomainError("BAD_ARG", "invalid quest id")
    source = dict(raw_fields)
    source.update(changes or {})
    values = {"id": qid}
    for name in STAT_FIELDS:
        if name not in source:
            raise DomainError("BAD_ARG", f"missing {name}")
        values[name] = require_int(name, source[name])
    return Quest(values)
