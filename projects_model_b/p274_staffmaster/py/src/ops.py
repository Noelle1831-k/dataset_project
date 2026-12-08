"""Stateful workforce operations and policy thresholds."""
from domain import build_employee, clamp
from registry import Registry
from journal import JournalLog
import search
import metrics


class WorkforceState:
    def __init__(self):
        self.registry = Registry()
        self.budget = 0
        self.capacity = 0
        self.initialized = False

    def snapshot(self):
        return {"registry": self.registry.clone(), "budget": self.budget,
                "capacity": self.capacity, "initialized": self.initialized}

    def restore(self, snap):
        self.registry = snap["registry"].clone()
        self.budget = snap["budget"]
        self.capacity = snap["capacity"]
        self.initialized = snap["initialized"]


class OperationEngine:
    def __init__(self):
        self.state = WorkforceState()
        self.journal = JournalLog()

    def _fail(self, code):
        return {"ok": False, "code": code}

    def _ok(self, lines):
        return {"ok": True, "lines": lines}

    def initialize(self, budget, capacity):
        self.state = WorkforceState()
        self.state.budget = budget
        self.state.capacity = capacity
        self.state.initialized = True
        self.journal.clear()
        return self._ok(["OK INIT budget=%d capacity=%d" % (budget, capacity)])

    def hire(self, eid, role, skill, salary):
        if not self.state.initialized:
            return self._fail("STATE")
        if self.state.registry.contains(eid):
            return self._fail("DUP")
        if self.state.registry.count() >= self.state.capacity:
            return self._fail("CAPACITY")
        cost = salary * 2
        if cost > self.state.budget:
            return self._fail("BUDGET")
        emp = build_employee(eid, role, skill, salary)
        if emp is None:
            return self._fail("ARG")
        saved = self.state.snapshot()
        self.state.budget -= cost
        self.state.registry.add(emp)
        self.journal.record(saved)
        extras = []
        if emp.satisfaction < 60:
            extras.append("ALERT id=%s code=LOW_SAT" % eid)
        return self._ok(["OK HIRE id=%s role=%s skill=%d salary=%d cost=%d budget=%d" %
                         (eid, role, skill, salary, cost, self.state.budget)] + extras)

    def train(self, eid, points):
        if not self.state.initialized:
            return self._fail("STATE")
        emp = self.state.registry.get(eid)
        if emp is None:
            return self._fail("NOT_FOUND")
        cost = points * 10
        if cost > self.state.budget:
            return self._fail("BUDGET")
        saved = self.state.snapshot()
        self.state.budget -= cost
        emp.skill = clamp(emp.skill + points, 0, 100)
        emp.satisfaction = clamp(emp.satisfaction + points // 2, 0, 100)
        emp.trained += points
        self.journal.record(saved)
        lines = ["OK TRAIN id=%s skill=%d sat=%d cost=%d budget=%d" %
                 (eid, emp.skill, emp.satisfaction, cost, self.state.budget)]
        if emp.skill == 100:
            lines.append("ALERT id=%s code=SKILL_MAX" % eid)
        return self._ok(lines)

    def assign(self, eid, task, load):
        if not self.state.initialized:
            return self._fail("STATE")
        emp = self.state.registry.get(eid)
        if emp is None:
            return self._fail("NOT_FOUND")
        saved = self.state.snapshot()
        emp.task = task
        emp.load = load
        emp.assignments += 1
        self.journal.record(saved)
        lines = ["OK ASSIGN id=%s task=%s load=%d perf=%d status=%s" %
                 (eid, task, load, emp.performance(), emp.status())]
        if load > 80:
            lines.append("ALERT id=%s code=OVERLOAD" % eid)
        return self._ok(lines)

    def review(self, eid, rating):
        if not self.state.initialized:
            return self._fail("STATE")
        emp = self.state.registry.get(eid)
        if emp is None:
            return self._fail("NOT_FOUND")
        saved = self.state.snapshot()
        emp.rating = rating
        emp.satisfaction = (emp.satisfaction + rating) // 2
        self.journal.record(saved)
        return self._ok(["OK REVIEW id=%s rating=%d sat=%d perf=%d status=%s" %
                         (eid, rating, emp.satisfaction, emp.performance(), emp.status())])

    def rollback(self, steps):
        target = self.journal.rewind(steps)
        if target is None:
            return self._fail("JOURNAL")
        before = self.state.snapshot()
        self.state.restore(target)
        self.journal.record(before)
        return self._ok(["OK ROLLBACK steps=%d count=%d budget=%d" %
                         (steps, self.state.registry.count(), self.state.budget)])

    def report(self, mode, params):
        if not self.state.initialized:
            return self._fail("STATE")
        if mode == "summary":
            return self._ok(metrics.summary_lines(self.state))
        if mode == "employee":
            eid = params.get("id")
            emp = self.state.registry.get(eid) if eid else None
            if emp is None:
                return self._fail("NOT_FOUND")
            return self._ok(metrics.employee_lines(emp))
        if mode == "filter":
            rows = search.filter_employees(self.state.registry.all(), params)
            return self._ok(metrics.filter_lines(rows, params))
        if mode == "leader":
            rows = search.leaderboard(self.state.registry.all(), params)
            return self._ok(metrics.leader_lines(rows, params))
        return self._fail("ARG")
