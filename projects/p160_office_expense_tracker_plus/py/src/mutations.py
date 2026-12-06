"""Create, update, delete and budget transitions with undo records."""

from store import MAX_BUDGETS, MAX_EXPENSES


def add_expense(store, history, expense_id, category, amount, day):
    if store.has(expense_id):
        return "DUP"
    if store.count() >= MAX_EXPENSES:
        return "FULL"
    expense = {"id": expense_id, "cat": category, "amount": amount, "day": day}
    store.insert(expense)
    history.push({"kind": "ADD", "id": expense_id})
    return None


def update_expense(store, history, expense_id, amount, category):
    expense = store.get(expense_id)
    if expense is None:
        return "MISSING"
    previous = dict(expense)
    expense["amount"] = amount
    expense["cat"] = category
    history.push({"kind": "UPD", "prev": previous})
    return None


def delete_expense(store, history, expense_id):
    expense = store.get(expense_id)
    if expense is None:
        return "MISSING"
    previous = dict(expense)
    store.remove(expense_id)
    history.push({"kind": "DEL", "prev": previous})
    return None


def set_budget(store, history, category, limit):
    if category not in store.budgets and len(store.budgets) >= MAX_BUDGETS:
        return "FULL"
    previous = store.budget_of(category)
    store.set_budget(category, limit)
    history.push({"kind": "BUDGET", "cat": category, "prev_limit": previous})
    return None


def undo(store, history):
    record = history.peek()
    if record is None:
        return None
    history.pop()
    kind = record["kind"]
    if kind == "ADD":
        store.remove(record["id"])
    elif kind == "UPD":
        store.insert(record["prev"])
    elif kind == "DEL":
        store.insert(record["prev"])
    elif kind == "BUDGET":
        category = record["cat"]
        previous = record["prev_limit"]
        if previous is None:
            store.drop_budget(category)
        else:
            store.set_budget(category, previous)
    return kind
