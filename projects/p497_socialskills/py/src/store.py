"""Entity containers, clone based snapshots and uid indexing."""

from parser import SKILL_COUNT

BASE_SCORE = 200
SCORE_MIN = 0
SCORE_MAX = 1000
SCORE_READY = 400
HISTORY_LIMIT = 400


class User:
    """One community member with three skill columns."""

    def __init__(self, uid, name):
        self.uid = uid
        self.name = name
        self.scores = [BASE_SCORE] * SKILL_COUNT
        self.goals = [0] * SKILL_COUNT
        self.xp = 0
        self.minutes = 0

    def clone(self):
        copy = User(self.uid, self.name)
        copy.scores = list(self.scores)
        copy.goals = list(self.goals)
        copy.xp = self.xp
        copy.minutes = self.minutes
        return copy

    def total_score(self):
        total = 0
        for value in self.scores:
            total += value
        return total


class Store:
    """Insertion ordered user table with an uid lookup index."""

    def __init__(self):
        self.users = []
        self.index = {}

    def count(self):
        return len(self.users)

    def find(self, uid):
        return self.index.get(uid)

    def insert(self, user):
        if self.index.get(user.uid) is not None:
            return False
        self.users.append(user)
        self.index[user.uid] = user
        return True

    def drop(self, uid):
        user = self.index.get(uid)
        if user is None:
            return None
        del self.index[uid]
        self.users.remove(user)
        return user

    def restore(self, uid, snapshot):
        """Re-materialise a previous state; None snapshot means absent."""
        self.drop(uid)
        if snapshot is not None:
            self.insert(snapshot)
