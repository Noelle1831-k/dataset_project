"""Indexed entity repository, lookups and aggregate counters."""

from domain import DomainError


class Registry:
    """Holds accounts, budgets, ledger entries and goals by primary key."""

    def __init__(self):
        self.accounts = {}
        self.budgets = {}
        self.entries = {}
        self.goals = {}
        self.entry_count = 0

    def add_account(self, account):
        """Insert an account, rejecting duplicate identifiers."""
        key = account["id"]
        if key in self.accounts:
            raise DomainError("DUPLICATE")
        self.accounts[key] = account
        return account

    def put_budget(self, budget):
        """Insert or replace a category budget."""
        self.budgets[budget["cat"]] = budget
        return budget

    def add_entry(self, entry):
        """Append a ledger entry, rejecting duplicate identifiers."""
        key = entry["id"]
        if key in self.entries:
            raise DomainError("DUPLICATE")
        self.entries[key] = entry
        self.entry_count += 1
        return entry

    def add_goal(self, goal):
        """Insert a goal, rejecting duplicate identifiers."""
        key = goal["id"]
        if key in self.goals:
            raise DomainError("DUPLICATE")
        self.goals[key] = goal
        return goal

    def account(self, key):
        """Look up an account or raise NOT_FOUND."""
        found = self.accounts.get(key)
        if found is None:
            raise DomainError("NOT_FOUND")
        return found

    def goal(self, key):
        """Look up a goal or raise NOT_FOUND."""
        found = self.goals.get(key)
        if found is None:
            raise DomainError("NOT_FOUND")
        return found

    def category_spend(self, category):
        """Total expense cents recorded against one category."""
        total = 0
        for entry in self.entries.values():
            if entry["kind"] == "expense" and entry["cat"] == category:
                total += entry["amt"]
        return total

    def lookup(self, collection, key):
        """Return a stored record or None for one collection slot."""
        return getattr(self, collection).get(key)

    def drop(self, collection, key):
        """Delete an existing record and refresh derived counters."""
        table = getattr(self, collection)
        if key not in table:
            raise DomainError("NOT_FOUND")
        del table[key]
        if collection == "entries":
            self.entry_count = len(self.entries)

    def restore(self, collection, key, snapshot):
        """Restore one journal slot: overwrite, or delete when snapshot is None."""
        table = getattr(self, collection)
        if snapshot is None:
            if key in table:
                del table[key]
        else:
            table[key] = snapshot
        if collection == "entries":
            self.entry_count = len(self.entries)
