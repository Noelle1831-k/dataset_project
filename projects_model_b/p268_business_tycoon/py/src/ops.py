"""Stateful company actions, capacity policy, and threshold alerts."""

from domain import MAX_STAFF, ensure_initialized


class OperationError(Exception):
    """Operation failure with a protocol-safe code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class OperationEngine:
    """Applies hiring, editing, removal, and turn simulation rules."""

    CAPACITY_BASE = 30

    def __init__(self, journal):
        self.journal = journal

    @classmethod
    def capacity(cls, employees):
        """Compute deterministic production capacity from role skills."""
        total = cls.CAPACITY_BASE
        weights = {"ENG": 2, "OPS": 3, "SALES": 4}
        for employee in employees:
            total += weights[employee.role] * employee.skill
        return total

    def hire(self, state, registry, employee):
        """Add staff while enforcing unique ids and the headcount cap."""
        ensure_initialized(state)
        if registry.find(employee.id) is not None:
            raise OperationError("EXISTS")
        if registry.count() >= MAX_STAFF:
            raise OperationError("LIMIT")
        self.journal.record(state)
        registry.add(employee)
        return "OK HIRED {} staff={}".format(employee.canonical(), registry.count())

    def update(self, state, registry, employee_id, skill, salary):
        """Patch one or both editable staff fields."""
        ensure_initialized(state)
        employee = registry.find(employee_id)
        if employee is None:
            raise OperationError("NOT_FOUND")
        if skill is None and salary is None:
            raise OperationError("ARG")
        self.journal.record(state)
        if skill is not None:
            employee.skill = skill
        if salary is not None:
            employee.salary = salary
        return "OK UPDATED {} staff={}".format(employee.canonical(), registry.count())

    def remove(self, state, registry, employee_id):
        """Remove an existing employee."""
        ensure_initialized(state)
        if registry.find(employee_id) is None:
            raise OperationError("NOT_FOUND")
        self.journal.record(state)
        registry.remove(employee_id)
        return "OK REMOVED id={} staff={}".format(employee_id, registry.count())

    def step(self, state, registry, demand, price, marketing):
        """Advance one turn using the documented integer simulation."""
        ensure_initialized(state)
        self.journal.record(state)
        capacity = self.capacity(registry.all())
        reach = demand + marketing // 25
        sold = min(reach, capacity)
        if price > 50:
            sold = sold * 50 // price
        revenue = sold * price
        cost = registry.payroll() + marketing
        state.capital += revenue - cost
        state.total_revenue += revenue
        state.total_cost += cost
        state.turn += 1
        lines = [
            "OK STEP turn={} sold={} revenue={} cost={} capital={}".format(
                state.turn, sold, revenue, cost, state.capital
            )
        ]
        if registry.count() == 0:
            lines.append("ALERT NO_STAFF")
        if state.capital < 0:
            lines.append("ALERT LOW_CAPITAL")
        if reach > capacity and sold == capacity:
            lines.append("ALERT CAPACITY_LIMIT")
        return lines
