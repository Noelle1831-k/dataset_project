"""Indexed in-memory repository for registered SocialSkill members."""

from lexer import ProtocolError


class Registry:
    """Owns users by id and exposes deterministic aggregate lookup helpers."""

    def __init__(self):
        self._users = {}
        self._mutations = 0

    def has(self, uid):
        """Return whether an id is currently registered."""
        return uid in self._users

    def get(self, uid):
        """Return a user or raise the protocol's stable missing-user error."""
        if uid not in self._users:
            raise ProtocolError("NOUSER")
        return self._users[uid]

    def add(self, user):
        """Insert a validated user and advance the aggregate mutation counter."""
        self._users[user.uid] = user
        self._mutations += 1

    def all_users(self):
        """Return users in ascending id order."""
        return [self._users[key] for key in sorted(self._users)]

    def count(self):
        """Number of currently registered users."""
        return len(self._users)

    def total_points(self):
        """Community-wide sum across all skill lanes."""
        return sum(sum(u.points.values()) for u in self._users.values())

    def snapshot(self):
        """Deep-enough copy of all user records for journal capture."""
        return {uid: user.clone() for uid, user in self._users.items()}

    def restore(self, saved):
        """Replace state with an independent copy of a journal snapshot."""
        self._users = {uid: user.clone() for uid, user in saved.items()}
        self._mutations += 1
