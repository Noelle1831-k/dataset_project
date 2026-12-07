"""Indexed in-memory repository with lookup helpers and counters."""

from lexer import CliError
from domain import STATUS_ACTIVE, STATUS_COMPLETE, STATUS_OPEN


class Repository:
    """Key-indexed employee/task store; all access goes through here."""

    def __init__(self):
        self.employees = {}
        self.tasks = {}

    def add_employee(self, employee):
        """Insert an employee, rejecting duplicate identifiers."""
        if employee.ident in self.employees:
            raise CliError("DUPLICATE")
        self.employees[employee.ident] = employee

    def add_task(self, task):
        """Insert a task, rejecting duplicate identifiers."""
        if task.ident in self.tasks:
            raise CliError("DUPLICATE")
        self.tasks[task.ident] = task

    def employee(self, ident):
        """Look up an employee or raise NOT_FOUND."""
        found = self.employees.get(ident)
        if found is None:
            raise CliError("NOT_FOUND")
        return found

    def task(self, ident):
        """Look up a task or raise NOT_FOUND."""
        found = self.tasks.get(ident)
        if found is None:
            raise CliError("NOT_FOUND")
        return found

    def drop_employee(self, ident):
        """Remove an employee without raising when absent."""
        self.employees.pop(ident, None)

    def drop_task(self, ident):
        """Remove a task without raising when absent."""
        self.tasks.pop(ident, None)

    def counts(self):
        """Return status bucket sizes plus entity totals."""
        open_count = 0
        active_count = 0
        complete_count = 0
        for task in self.tasks.values():
            if task.status == STATUS_OPEN:
                open_count += 1
            elif task.status == STATUS_ACTIVE:
                active_count += 1
            elif task.status == STATUS_COMPLETE:
                complete_count += 1
        return {
            "employees": len(self.employees),
            "tasks": len(self.tasks),
            "open": open_count,
            "active": active_count,
            "complete": complete_count,
        }

    def assigned_effort(self):
        """Total effort currently occupying employee capacity."""
        total = 0
        for task in self.tasks.values():
            if task.status == STATUS_ACTIVE:
                total += task.effort
        return total

    def total_capacity(self):
        """Sum of every employee capacity ceiling."""
        total = 0
        for employee in self.employees.values():
            total += employee.capacity
        return total

    def ordered_tasks(self):
        """Tasks sorted by identifier for stable scan order."""
        return sorted(self.tasks.values(), key=lambda item: item.ident)
