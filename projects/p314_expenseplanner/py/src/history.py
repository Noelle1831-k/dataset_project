"""Reversible action log for the expense ledger."""

from store import Expense

MAX_HISTORY = 10000


class HistoryEntry:
    """One successful mutation with enough data to invert it."""

    __slots__ = ("action", "expense", "category", "old_limit", "had_budget")

    def __init__(self, action, expense=None, category="", old_limit=-1, had_budget=False):
        self.action = action
        self.expense = expense.copy() if expense is not None else None
        self.category = category
        self.old_limit = old_limit
        self.had_budget = had_budget


class History:
    def __init__(self):
        self.entries = []

    def push(self, entry):
        if len(self.entries) < MAX_HISTORY:
            self.entries.append(entry)

    def pop(self):
        if not self.entries:
            return None
        return self.entries.pop()

    def empty(self):
        return not self.entries


def record_add(undo_log, expense):
    undo_log.push(HistoryEntry("ADD", expense=expense))


def record_update(undo_log, expense):
    undo_log.push(HistoryEntry("UPDATE", expense=expense))


def record_delete(undo_log, expense):
    undo_log.push(HistoryEntry("DELETE", expense=expense))


def record_budget(undo_log, category, old_limit, had_budget):
    undo_log.push(HistoryEntry("BUDGET", category=category,
                               old_limit=old_limit, had_budget=had_budget))


def undo(store, undo_log):
    entry = undo_log.pop()
    if entry is None:
        return None
    if entry.action == "ADD":
        store.remove(entry.expense.ident)
        return ("ADD", str(entry.expense.ident))
    if entry.action == "UPDATE":
        store.replace(entry.expense)
        return ("UPDATE", str(entry.expense.ident))
    if entry.action == "DELETE":
        store.add(entry.expense.copy())
        return ("DELETE", str(entry.expense.ident))
    if entry.had_budget:
        store.set_budget(entry.category, entry.old_limit)
    else:
        store.remove_budget(entry.category)
    return ("BUDGET", entry.category)
