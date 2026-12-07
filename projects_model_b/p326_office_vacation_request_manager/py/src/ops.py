"""Stateful vacation operations, balance policy, and journal integration."""

from __future__ import annotations

from domain import (
    ACTIVE_STATES, APPROVED, CANCELLED, PENDING, DomainError, make_employee,
    make_request, parse_decision,
)
from lexer import parse_i64, parse_text, require_keys
from journal import JournalLog
from registry import MAX_EMPLOYEES, MAX_REQUESTS, Registry


class OperationEngine:
    """Applies mutating commands while preserving rollback history."""

    def __init__(self, registry: Registry | None = None, journal: JournalLog | None = None):
        self.registry = registry or Registry()
        self.journal = journal or JournalLog()

    def register(self, args: dict):
        """Create an employee with an opening vacation balance."""
        require_keys(args, ("emp", "name", "dept", "balance"))
        employee = make_employee(
            args["emp"], args["name"], args["dept"],
            parse_i64(args["balance"], 0, 365),
        )
        if employee.emp in self.registry.employees:
            raise DomainError("DUP")
        if len(self.registry.employees) >= MAX_EMPLOYEES:
            raise DomainError("LIMIT")
        self.journal.record(self.registry)
        self.registry.add_employee(employee)
        return [f"OK REGISTER emp={employee.emp} name={employee.name} "
                f"dept={employee.dept} balance={employee.balance}"]

    def request(self, args: dict):
        """Submit a non-overlapping pending vacation request."""
        require_keys(args, ("req", "emp", "start", "days"), ("reason",))
        days = parse_i64(args["days"], 1, 60)
        reason = parse_text(args.get("reason", "PTO"), 20)
        request = make_request(args["req"], args["emp"], args["start"], days, reason)
        self.registry.employee(request.emp)
        if request.req in self.registry.requests:
            raise DomainError("DUP")
        if len(self.registry.requests) >= MAX_REQUESTS:
            raise DomainError("LIMIT")
        for existing in self.registry.requests.values():
            if existing.emp != request.emp or existing.status not in ACTIVE_STATES:
                continue
            if request.start_ord <= existing.end_ord() and existing.start_ord <= request.end_ord():
                raise DomainError("OVERLAP")
        self.journal.record(self.registry)
        self.registry.add_request(request)
        return [f"OK REQUEST req={request.req} emp={request.emp} "
                f"start={request.start} days={request.days} reason={request.reason} "
                "status=PENDING"]

    def decide(self, args: dict):
        """Approve or reject a pending request under balance policy."""
        require_keys(args, ("req", "decision", "manager"), ("note",))
        manager = parse_text(args["manager"], 16)
        note = parse_text(args.get("note", "-"), 20)
        status = parse_decision(args["decision"])
        request = self.registry.request(args["req"])
        if request.status != PENDING:
            raise DomainError("STATE")
        employee = self.registry.employee(request.emp)
        if status == APPROVED and employee.balance < request.days:
            raise DomainError("BALANCE")
        self.journal.record(self.registry)
        request.status = status
        request.manager = manager
        request.note = note
        if status == APPROVED:
            employee.balance -= request.days
            employee.used += request.days
        return [f"OK DECIDE req={request.req} status={request.status} "
                f"manager={manager} note={note} balance={employee.balance} "
                f"used={employee.used}"]

    def cancel(self, args: dict):
        """Cancel an owner's pending or approved request and refund usage."""
        require_keys(args, ("req", "actor"))
        actor = parse_text(args["actor"], 16)
        request = self.registry.request(args["req"])
        if request.status not in ACTIVE_STATES:
            raise DomainError("STATE")
        if actor != request.emp:
            raise DomainError("STATE")
        employee = self.registry.employee(request.emp)
        refunded = request.days if request.status == APPROVED else 0
        self.journal.record(self.registry)
        request.status = CANCELLED
        if refunded:
            employee.balance += refunded
            employee.used -= refunded
        return [f"OK CANCEL req={request.req} status=CANCELLED refunded={refunded} "
                f"balance={employee.balance} used={employee.used}"]

    def rollback(self, args: dict):
        """Restore the state preceding the most recent successful mutations."""
        require_keys(args, (), ("steps",))
        steps = parse_i64(args.get("steps", "1"), 1, 1000)
        remaining = self.journal.rollback(steps, self.registry)
        return [f"OK ROLLBACK steps={steps} journal={remaining}"]
