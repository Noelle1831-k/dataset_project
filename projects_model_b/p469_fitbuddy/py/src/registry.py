"""Indexed user repository and catalog counters."""

from domain import EXERCISES, InputError


class UserRegistry:
    """In-memory user index with explicit duplicate and lookup rules."""

    def __init__(self):
        self.users = {}

    def add(self, user):
        """Insert a new user or reject a duplicate identifier."""
        if user.uid in self.users:
            raise InputError("EXISTS", user.uid)
        self.users[user.uid] = user

    def put(self, user):
        """Replace a user record, primarily during snapshot replay."""
        self.users[user.uid] = user

    def get(self, uid):
        """Look up a user by id, reporting absence as NOT_FOUND."""
        if uid not in self.users:
            raise InputError("NOT_FOUND", uid)
        return self.users[uid]

    def has(self, uid):
        """Report identifier membership without raising an error."""
        return uid in self.users

    def remove(self, uid):
        """Delete a user when present and return whether anything changed."""
        if uid not in self.users:
            return False
        del self.users[uid]
        return True

    def count(self):
        """Return the current number of registered users."""
        return len(self.users)

    def ordered_uids(self):
        """Return user identifiers in stable lexical order."""
        return sorted(self.users.keys())

    def catalog_count(self):
        """Expose the immutable exercise catalog size to diagnostics."""
        return len(EXERCISES)
