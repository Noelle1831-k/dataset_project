"""Indexed employee and vacation-request repository."""

from __future__ import annotations

from domain import DomainError, Employee, Request

MAX_EMPLOYEES = 128
MAX_REQUESTS = 512


class Registry:
    """Dictionary-backed entity store with copyable state snapshots."""

    def __init__(self) -> None:
        self.employees = {}
        self.requests = {}

    def add_employee(self, employee: Employee) -> None:
        """Insert an employee after uniqueness and capacity checks."""
        if employee.emp in self.employees:
            raise DomainError("DUP")
        if len(self.employees) >= MAX_EMPLOYEES:
            raise DomainError("LIMIT")
        self.employees[employee.emp] = employee

    def add_request(self, request: Request) -> None:
        """Insert a request after uniqueness and capacity checks."""
        if request.req in self.requests:
            raise DomainError("DUP")
        if len(self.requests) >= MAX_REQUESTS:
            raise DomainError("LIMIT")
        self.requests[request.req] = request

    def employee(self, emp: str) -> Employee:
        """Look up an employee or raise NOTFOUND."""
        found = self.employees.get(emp)
        if found is None:
            raise DomainError("NOTFOUND")
        return found

    def request(self, req: str) -> Request:
        """Look up a request or raise NOTFOUND."""
        found = self.requests.get(req)
        if found is None:
            raise DomainError("NOTFOUND")
        return found

    def clone_state(self):
        """Return independent copies of both entity maps."""
        employees = {
            key: Employee(value.emp, value.name, value.dept, value.balance, value.used)
            for key, value in self.employees.items()
        }
        requests = {
            key: Request(
                value.req,
                value.emp,
                value.start,
                value.start_ord,
                value.days,
                value.reason,
                value.status,
                value.manager,
                value.note,
            )
            for key, value in self.requests.items()
        }
        return employees, requests

    def restore_state(self, snapshot) -> None:
        """Replace live maps with fresh copies from a snapshot."""
        self.employees, self.requests = self.clone_state_from(snapshot)

    def clone_state_from(self, snapshot):
        """Copy a stored snapshot so restored records are detached."""
        employees, requests = snapshot
        return (
            {key: Employee(value.emp, value.name, value.dept, value.balance, value.used)
             for key, value in employees.items()},
            {key: Request(value.req, value.emp, value.start, value.start_ord,
                          value.days, value.reason, value.status, value.manager,
                          value.note)
             for key, value in requests.items()},
        )

    def counts_by_status(self) -> dict:
        """Aggregate request counts by current status."""
        counts = {"PENDING": 0, "APPROVED": 0, "REJECTED": 0, "CANCELLED": 0}
        for request in self.requests.values():
            counts[request.status] += 1
        return counts
