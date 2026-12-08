"""Stateful operations and budget/plan policy for the planning simulator."""
from domain import Plan, effective_gain, plan_status
from journal import JournalLog, Transaction
from registry import Registry


class OpsError(Exception):
    """Domain failure translated into an ERR line by the router."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class OperationEngine:
    """Holds the scenario counters plus the registry and journal."""

    def __init__(self):
        self.initialized = False
        self.name = ""
        self.budget = 0
        self.target = 0
        self.turn = 0
        self.registry = Registry()
        self.journal = JournalLog()

    def init(self, name, budget, target):
        if self.initialized:
            raise OpsError("STATE")
        self.initialized = True
        self.name = name
        self.budget = budget
        self.target = target
        self.turn = 0
        return f"INIT name={name} budget={budget} target={target} turn=0"

    def register(self, pid, sector, priority, cost):
        if not self.initialized:
            raise OpsError("STATE")
        if self.registry.contains(pid):
            raise OpsError("CONFLICT")
        self.registry.add(Plan(pid, sector, priority, cost))
        return f"REGISTERED id={pid} sector={sector} priority={priority} cost={cost}"

    def act(self, pid, amount):
        if not self.initialized:
            raise OpsError("STATE")
        plan = self.registry.get(pid)
        if plan is None:
            raise OpsError("NOT_FOUND")
        if plan_status(plan) == "complete":
            raise OpsError("CONFLICT")
        if amount > self.budget:
            raise OpsError("BUDGET")
        applied = effective_gain(amount, plan.sector)
        remaining = plan.cost - plan.progress
        if applied > remaining:
            applied = remaining
        self.journal.record(Transaction(pid, plan.progress, plan.spent,
                                        self.budget, self.turn, amount))
        plan.progress += applied
        plan.spent += amount
        self.budget -= amount
        self.turn += 1
        return (f"ACT id={pid} turn={self.turn} progress={plan.progress} "
                f"applied={applied} budget={self.budget} status={plan_status(plan)}")

    def undo(self, steps):
        if not self.initialized:
            raise OpsError("STATE")
        if steps < 1 or steps > self.journal.depth():
            raise OpsError("UNDO")
        for _ in range(steps):
            entry = self.journal.pop_last()
            plan = self.registry.get(entry.pid)
            plan.progress = entry.progress_before
            plan.spent = entry.spent_before
            self.budget = entry.budget_before
            self.turn = entry.turn_before
        return (f"UNDO steps={steps} budget={self.budget} "
                f"turn={self.turn} remaining={self.journal.depth()}")

    def summary(self):
        return (self.budget, self.target, self.turn, self.registry.size(),
                self.registry.completed_count())
