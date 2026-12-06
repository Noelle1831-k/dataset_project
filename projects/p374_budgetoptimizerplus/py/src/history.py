"""Undo stack and inverse replay for every state-changing command."""

class History:
    def __init__(self):
        self.records = []

    def push(self, record):
        self.records.append(record)

    def empty(self):
        return len(self.records) == 0

    def pop(self):
        if self.empty():
            return None
        return self.records.pop()

def undo_label(record):
    """Build the protocol label for the reverted mutation."""
    kind = record["kind"]
    if kind == "BUDGET":
        return "BUDGET 0"
    return kind + " " + str(record["id"])

def apply_undo(record, state):
    """Apply the inverse of a recorded mutation exactly once."""
    kind = record["kind"]
    if kind == "ADD":
        state.drop_expense(record["id"])
    elif kind == "UPD":
        expense = state.get_expense(record["id"])
        if expense is not None:
            expense.amount = record["amount"]
            expense.day = record["day"]
    elif kind == "DEL":
        state.add_expense(record["expense"])
    elif kind == "BUDGET":
        category = record["category"]
        previous = record["prev"]
        if previous is None:
            state.budgets.pop(category, None)
        else:
            state.budgets[category] = previous
    elif kind == "GOAL":
        state.drop_goal(record["id"])
    elif kind == "SAVE":
        goal = state.get_goal(record["id"])
        if goal is not None and goal.saved >= record["amount"]:
            goal.saved -= record["amount"]
    return undo_label(record)
