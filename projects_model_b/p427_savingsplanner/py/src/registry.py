"""Indexed goal repository, transaction ledger and aggregate counters."""
from lexer import ProtocolError
from domain import Goal, gap_of, scale_bp, status_for

MAX_GOALS = 128
MAX_TXNS = 512
MAX_CATEGORIES = 48
KIND_INCOME = "INCOME"
KIND_EXPENSE = "EXPENSE"


class Registry:
    """Holds every goal, ledger entry and per-category rollup for one session."""

    def __init__(self):
        self.goals = {}
        self.order = []
        self.txns = {}
        self.income_cents = 0
        self.expense_cents = 0
        self.categories = {}
        self.next_seq = 1

    def find_goal(self, goal_id):
        goal = self.goals.get(goal_id)
        if goal is None:
            raise ProtocolError("NOT_FOUND")
        return goal

    def has_txn(self, txn_id):
        return txn_id in self.txns

    def check_goal_slot(self):
        if len(self.goals) >= MAX_GOALS:
            raise ProtocolError("RANGE")

    def check_txn_slot(self):
        if len(self.txns) >= MAX_TXNS:
            raise ProtocolError("RANGE")

    def check_category_slot(self, category):
        if category not in self.categories and len(self.categories) >= MAX_CATEGORIES:
            raise ProtocolError("RANGE")

    def add_goal(self, goal_id, target_cents, due_day, builder):
        self.check_goal_slot()
        goal = builder(goal_id, target_cents, due_day, self.next_seq)
        self.next_seq += 1
        self.goals[goal_id] = goal
        self.order.append(goal_id)
        return goal

    def add_txn(self, txn_id, amount, category, kind):
        self.txns[txn_id] = (kind, amount, category)
        if kind == KIND_INCOME:
            self.income_cents += amount
        else:
            self.expense_cents += amount
        slot = self.categories.get(category)
        if slot is None:
            slot = [0, 0]
            self.categories[category] = slot
        if kind == KIND_INCOME:
            slot[0] += amount
        else:
            slot[1] += amount

    def net_cents(self):
        return self.income_cents - self.expense_cents

    def goal_count(self):
        return len(self.goals)

    def goal_list(self):
        return [self.goals[gid] for gid in self.order if gid in self.goals]

    def totals(self):
        sum_target = 0
        sum_funded = 0
        for goal in self.goals.values():
            sum_target += goal.target_cents
            sum_funded += goal.funded_cents
        return sum_target, sum_funded

    def complete_count(self):
        count = 0
        for goal in self.goals.values():
            if status_for(goal.progress_bp()) == "COMPLETE":
                count += 1
        return count

    def top_expense_category(self):
        best_name = "none"
        best_amount = 0
        for name in self.categories:
            amount = self.categories[name][1]
            if amount > best_amount or (amount == best_amount and amount > 0
                                       and name < best_name):
                best_name = name
                best_amount = amount
        if best_amount == 0:
            return "none", 0
        return best_name, best_amount

    def snapshot(self):
        goals = {}
        for goal_id, goal in self.goals.items():
            goals[goal_id] = _clone_goal(goal)
        categories = {}
        for name, slot in self.categories.items():
            categories[name] = [slot[0], slot[1]]
        return {
            "goals": goals,
            "order": list(self.order),
            "txns": dict(self.txns),
            "income": self.income_cents,
            "expense": self.expense_cents,
            "categories": categories,
            "seq": self.next_seq,
        }

    def restore(self, snapshot):
        self.goals = {}
        for goal_id, goal in snapshot["goals"].items():
            self.goals[goal_id] = _clone_goal(goal)
        self.order = list(snapshot["order"])
        self.txns = dict(snapshot["txns"])
        self.income_cents = snapshot["income"]
        self.expense_cents = snapshot["expense"]
        self.categories = {}
        for name, slot in snapshot["categories"].items():
            self.categories[name] = [slot[0], slot[1]]
        self.next_seq = snapshot["seq"]


def _clone_goal(goal):
    clone = Goal(goal.goal_id, goal.target_cents, goal.due_day, goal.seq)
    clone.funded_cents = goal.funded_cents
    return clone


def summarize_goals(goals):
    """Returns (sum_target, sum_funded, sum_gap, bp_values) for a goal list."""
    sum_target = 0
    sum_funded = 0
    sum_gap = 0
    values = []
    for goal in goals:
        sum_target += goal.target_cents
        sum_funded += goal.funded_cents
        sum_gap += gap_of(goal.funded_cents, goal.target_cents)
        values.append(scale_bp(goal.funded_cents, goal.target_cents))
    return sum_target, sum_funded, sum_gap, values
