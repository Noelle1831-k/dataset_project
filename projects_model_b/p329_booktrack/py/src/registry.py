"""Indexed in-memory repository for profiles and reading-list entries."""

from domain import STATUS_READ, STATUS_READING, STATUS_WANT


class Repository:
    """Owns both entity maps and exposes deterministic lookup helpers."""

    def __init__(self):
        self.profiles = {}
        self.entries = {}

    def get_profile(self, user):
        return self.profiles.get(user)

    def put_profile(self, profile):
        self.profiles[profile.user] = profile

    def remove_profile(self, user):
        self.profiles.pop(user, None)

    def get_entry(self, user, book):
        return self.entries.get((user, book))

    def put_entry(self, entry):
        self.entries[(entry.user, entry.book)] = entry

    def remove_entry(self, user, book):
        self.entries.pop((user, book), None)

    def entries_for(self, user):
        rows = [e for (owner, _), e in self.entries.items() if owner == user]
        return sorted(rows, key=lambda item: item.book)

    def all_profiles(self):
        return sorted(self.profiles.values(), key=lambda item: item.user)

    def counts(self):
        """Return aggregate counters used by reports and audits."""
        total = len(self.entries)
        read = sum(1 for e in self.entries.values() if e.status == STATUS_READ)
        reading = sum(1 for e in self.entries.values() if e.status == STATUS_READING)
        want = sum(1 for e in self.entries.values() if e.status == STATUS_WANT)
        return {"profiles": len(self.profiles), "books": total, "read": read,
                "reading": reading, "want": want}
