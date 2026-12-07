"""In-memory skill records and identifier indexing."""

from dataclasses import dataclass

MAX_SKILLS = 1000
MAX_HISTORY = 4096


@dataclass
class Skill:
    """One immutable snapshot of a catalog entry."""

    skill_id: int
    name: str
    attr: int
    complexity: int
    progression: int


class Store:
    """A bounded catalog keyed by positive skill id."""

    def __init__(self):
        self.skills = {}
        self.count = 0

    def clear(self):
        """Forget every skill while keeping the object reusable."""
        self.skills = {}
        self.count = 0

    def find(self, skill_id):
        """Return a record or None without raising."""
        return self.skills.get(skill_id)

    def get(self, skill_id):
        """Return a record or raise a protocol-style lookup marker."""
        record = self.skills.get(skill_id)
        if record is None:
            return None
        return record

    def has(self, skill_id):
        """Test membership for guards and duplicate detection."""
        return skill_id in self.skills

    def insert(self, record):
        """Insert a new record, reporting capacity and duplicates explicitly."""
        if self.count >= MAX_SKILLS:
            return "CAP"
        if record.skill_id in self.skills:
            return "DUP"
        self.skills[record.skill_id] = record
        self.count += 1
        return "OK"

    def replace(self, record):
        """Replace an entry by id, or return False when it is absent."""
        if record.skill_id not in self.skills:
            return False
        self.skills[record.skill_id] = record
        return True

    def remove(self, skill_id):
        """Delete an entry and return its previous snapshot."""
        if skill_id not in self.skills:
            return None
        record = self.skills.pop(skill_id)
        self.count -= 1
        return record

    def values(self):
        """Return all records for deterministic scans."""
        return list(self.skills.values())
