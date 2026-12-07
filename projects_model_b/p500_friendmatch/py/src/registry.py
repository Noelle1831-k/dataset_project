"""Indexed repository for FriendMatch profiles."""
from domain import clone_profile, STATUS_ACTIVE


class Registry:
    """Dictionary-backed profile store with aggregate helpers."""

    def __init__(self):
        self.profiles = {}

    def add(self, profile):
        """Insert a profile, returning False when the id already exists."""
        if profile.pid in self.profiles:
            return False
        self.profiles[profile.pid] = profile
        return True

    def get(self, pid):
        """Look up a profile or return None."""
        return self.profiles.get(pid)

    def replace(self, profile):
        """Put a profile back during rollback replay."""
        self.profiles[profile.pid] = profile

    def remove(self, pid):
        """Delete a profile when present."""
        if pid not in self.profiles:
            return False
        del self.profiles[pid]
        return True

    def all_active(self):
        """Return active profiles in identifier order."""
        values = []
        for profile in self.profiles.values():
            if profile.status == STATUS_ACTIVE:
                values.append(profile)
        return sorted(values, key=lambda item: item.pid)

    def count(self):
        return len(self.profiles)

    def active_count(self):
        return len(self.all_active())

    def distinct_cities(self):
        values = set()
        for profile in self.all_active():
            values.add(profile.city)
        return len(values)

    def snapshot(self, pid):
        """Clone a stored profile for the mutation journal."""
        return clone_profile(self.get(pid))
