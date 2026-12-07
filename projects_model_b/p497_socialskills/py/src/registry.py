"""Indexed member repository and aggregate counters."""
import copy
from domain import MAX_SCORE


class Repository:
    """Primary keyed storage for all learners."""

    def __init__(self):
        self.members = {}

    def add(self, member):
        """Insert a unique learner and report whether insertion succeeded."""
        if member.member_id in self.members:
            return False
        self.members[member.member_id] = member
        return True

    def get(self, member_id):
        """Return a learner or None without raising key errors."""
        return self.members.get(member_id)

    def size(self):
        """Expose the number of registered learners."""
        return len(self.members)

    def all(self):
        """Return stable registration-order values for scans."""
        return list(self.members.values())

    def snapshot(self):
        """Capture a fully detached state for journal replay."""
        return copy.deepcopy(self.members)

    def restore(self, snapshot):
        """Replace live state with a previously captured snapshot."""
        self.members = copy.deepcopy(snapshot)

    def totals(self):
        """Aggregate sessions and score points across the community."""
        sessions = sum(member.sessions for member in self.members.values())
        points = sum(member.total() for member in self.members.values())
        return sessions, points

    def bounded(self, index):
        """Bounds-check a skill array position at the repository boundary."""
        return 0 <= index < len(self.members)
