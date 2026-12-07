"""Indexed in-memory repository for users and their measurement records."""
from typing import Dict, List, Optional

from domain import MAX_USERS, User, Record, ERR_EXISTS, ERR_FULL, ERR_NOT_FOUND


class Registry:
    """Dictionary-backed repository with explicit capacity and counters."""

    def __init__(self) -> None:
        self.users: Dict[str, User] = {}

    def count(self) -> int:
        """Number of registered users."""
        return len(self.users)

    def total_records(self) -> int:
        """Aggregate measurement count across the repository."""
        return sum(len(user.records) for user in self.users.values())

    def has(self, uid: str) -> bool:
        """Return whether an ID is currently registered."""
        return uid in self.users

    def get(self, uid: str) -> Optional[User]:
        """Lookup by ID, or None when absent."""
        return self.users.get(uid)

    def add(self, user: User) -> Optional[str]:
        """Insert a new user, enforcing uniqueness and capacity."""
        if user.uid in self.users:
            return ERR_EXISTS
        if len(self.users) >= MAX_USERS:
            return ERR_FULL
        self.users[user.uid] = user
        return None

    def remove(self, uid: str) -> Optional[str]:
        """Delete a user, returning a domain error when missing."""
        if uid not in self.users:
            return ERR_NOT_FOUND
        del self.users[uid]
        return None

    def all_users(self) -> List[User]:
        """Stable ID-ordered view used by read-only queries."""
        return [self.users[key] for key in sorted(self.users)]

    def clone_users(self) -> Dict[str, User]:
        """Detach every user and record for journal snapshots."""
        cloned: Dict[str, User] = {}
        for uid, user in self.users.items():
            duplicate = User(user.uid, user.name, user.age, user.sex,
                             [], user.next_seq)
            duplicate.records = [Record(r.metric, r.value, r.seq)
                                 for r in user.records]
            cloned[uid] = duplicate
        return cloned

    def replace_users(self, snapshot: Dict[str, User]) -> None:
        """Restore a snapshot by cloning it before installation."""
        self.users = {}
        for uid, user in snapshot.items():
            duplicate = User(user.uid, user.name, user.age, user.sex,
                             [], user.next_seq)
            duplicate.records = [Record(r.metric, r.value, r.seq)
                                 for r in user.records]
            self.users[uid] = duplicate
