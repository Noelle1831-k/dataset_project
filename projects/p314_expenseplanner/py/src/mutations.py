"""State transitions for expenses and budgets."""

from store import Expense
import history


def add(store, command, undo_log):
    ident = command["id"]
    if store.contains(ident):
        return "ERR DUP_ID"
    expense = Expense(ident, command["category"], command["amount"], command["day"])
    history.record_add(undo_log, expense)
    store.add(expense)
    return "OK ADD %d" % ident


def update(store, command, undo_log):
    ident = command["id"]
    current = store.get(ident)
    if current is None:
        return "ERR NOT_FOUND"
    history.record_update(undo_log, current)
    replacement = Expense(ident, command["category"], command["amount"], command["day"])
    store.replace(replacement)
    return "OK UPDATE %d" % ident


def delete(store, command, undo_log):
    ident = command["id"]
    current = store.get(ident)
    if current is None:
        return "ERR NOT_FOUND"
    history.record_delete(undo_log, current)
    store.remove(ident)
    return "OK DELETE %d" % ident


def budget(store, command, undo_log):
    category = command["category"]
    limit = command["limit"]
    old_limit = store.get_budget(category)
    had_budget = store.has_budget(category)
    history.record_budget(undo_log, category, old_limit, had_budget)
    store.set_budget(category, limit)
    return "OK BUDGET %s %d" % (category, limit)
