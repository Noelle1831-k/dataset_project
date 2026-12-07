"""Indexed entity repository with clone-safe snapshot helpers."""
from lexer import LexError


class Registry:
    """Insertion-ordered user store keyed by canonical id."""

    def __init__(self):
        self.users = {}

    def add(self, user):
        if user["id"] in self.users:
            raise LexError("EXISTS")
        self.users[user["id"]] = user

    def get(self, uid):
        if uid not in self.users:
            raise LexError("NOT_FOUND")
        return self.users[uid]

    def snapshot(self, uid):
        """Clone all nested maps so later mutations cannot alter history."""
        user = self.get(uid)
        return {
            "id": user["id"], "name": user["name"], "income": user["income"],
            "savings": user["savings"], "status": user["status"],
            "budgets": dict(user["budgets"]), "spends": dict(user["spends"]),
        }

    def restore(self, uid, snapshot):
        self.users[uid] = snapshot

    def total_spent(self, user):
        total = 0
        for value in user["spends"].values():
            total += value
        return total

    def total_limit(self, user):
        total = 0
        for value in user["budgets"].values():
            total += value
        return total

    def ids(self):
        return list(self.users.keys())
