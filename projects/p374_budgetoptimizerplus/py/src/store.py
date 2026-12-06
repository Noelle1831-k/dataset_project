"""Entity containers, indexes and aggregate lookups for the budget engine."""

class Expense:
    def __init__(self, eid, category, amount, day):
        self.eid = eid
        self.category = category
        self.amount = amount
        self.day = day

class Goal:
    def __init__(self, gid, target, monthly):
        self.gid = gid
        self.target = target
        self.monthly = monthly
        self.saved = 0

class State:
    def __init__(self):
        self.initialized = False
        self.balance = 0
        self.expenses = {}
        self.budgets = {}
        self.goals = {}

    def activate(self, balance):
        self.initialized = True
        self.balance = balance

    def add_expense(self, expense):
        self.expenses[expense.eid] = expense

    def get_expense(self, eid):
        return self.expenses.get(eid)

    def drop_expense(self, eid):
        return self.expenses.pop(eid, None)

    def add_goal(self, goal):
        self.goals[goal.gid] = goal

    def get_goal(self, gid):
        return self.goals.get(gid)

    def drop_goal(self, gid):
        return self.goals.pop(gid, None)

    def category_spend(self, category):
        total = 0
        for expense in self.expenses.values():
            if expense.category == category:
                total += expense.amount
        return total

    def category_count(self, category):
        count = 0
        for expense in self.expenses.values():
            if expense.category == category:
                count += 1
        return count

    def total_spend(self):
        total = 0
        for expense in self.expenses.values():
            total += expense.amount
        return total

    def remaining(self):
        return self.balance - self.total_spend()

    def categories(self):
        seen = {}
        for expense in self.expenses.values():
            seen[expense.category] = True
        return list(seen.keys())
