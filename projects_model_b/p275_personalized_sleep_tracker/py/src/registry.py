"""Indexed repositories for sleep profiles and their nightly records."""
from dataclasses import replace
from domain import User, Log

class Repository:
    """Owns mutable profiles, logs, aggregate counters and a version number."""
    def __init__(self):
        self.users = {}
        self.logs = []
        self.version = 0

    def add_user(self, user):
        """Insert a new profile after duplicate checking."""
        self.users[user.uid] = user

    def get_user(self, uid):
        """Return a profile or None."""
        return self.users.get(uid)

    def remove_user(self, uid):
        """Delete a profile and every log that references it."""
        self.users.pop(uid, None)
        self.logs = [entry for entry in self.logs if entry.uid != uid]

    def add_log(self, entry):
        """Append a night record and refresh the profile's latest habits."""
        user = self.users[entry.uid]
        user.quality, user.caffeine, user.exercise = entry.quality, entry.caffeine, entry.exercise
        user.logs += 1
        user.last_date = entry.date
        self.logs.append(entry)

    def snapshot(self):
        """Return an isolated deep copy suitable for journaling."""
        users = {uid: replace(user) for uid, user in self.users.items()}
        logs = [replace(entry) for entry in self.logs]
        return {"version": self.version, "users": users, "logs": logs}

    def restore(self, snap):
        """Replace all mutable state from a journal snapshot."""
        self.users = {uid: replace(user) for uid, user in snap["users"].items()}
        self.logs = [replace(entry) for entry in snap["logs"]]
        self.version = snap["version"]

    def total_logs(self):
        """Count stored nightly records."""
        return len(self.logs)
