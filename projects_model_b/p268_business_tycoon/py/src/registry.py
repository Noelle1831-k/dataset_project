"""Indexed employee repository and aggregate helpers."""

from domain import ROLES


class EmployeeRegistry:
    """A mutable id-indexed view over the company employee table."""

    def __init__(self, backing=None):
        self._items = backing if backing is not None else {}

    def find(self, employee_id):
        """Look up one employee or return None."""
        return self._items.get(employee_id)

    def add(self, employee):
        """Insert a fresh record; return False when the id is taken."""
        if employee.id in self._items:
            return False
        self._items[employee.id] = employee
        return True

    def remove(self, employee_id):
        """Delete a record and return it, or return None."""
        return self._items.pop(employee_id, None)

    def all(self):
        """Return all records in stable id order."""
        return sorted(self._items.values(), key=lambda item: item.id)

    def count(self):
        """Number of employees on the books."""
        return len(self._items)

    def role_count(self, role):
        """Count staff in one role."""
        total = 0
        for employee in self._items.values():
            if employee.role == role:
                total += 1
        return total

    def payroll(self):
        """Sum of all monthly salaries."""
        total = 0
        for employee in self._items.values():
            total += employee.salary
        return total

    def role_counts(self):
        """Expose every role count in canonical role order."""
        return {role: self.role_count(role) for role in ROLES}
