"""Vacation domain entities, status constants, and invariant checks."""

from __future__ import annotations

from dataclasses import dataclass

from lexer import parse_date, parse_text

PENDING = "PENDING"
APPROVED = "APPROVED"
REJECTED = "REJECTED"
CANCELLED = "CANCELLED"
ACTIVE_STATES = (PENDING, APPROVED)
ALL_STATES = (PENDING, APPROVED, REJECTED, CANCELLED)


class DomainError(Exception):
    """Signals a domain rule violation with a canonical error code."""

    def __init__(self, code: str):
        super().__init__(code)
        self.code = code


@dataclass
class Employee:
    emp: str
    name: str
    dept: str
    balance: int
    used: int = 0

    def capacity(self) -> int:
        """Total annual entitlement represented by this record."""
        return self.balance + self.used


@dataclass
class Request:
    req: str
    emp: str
    start: int
    start_ord: int
    days: int
    reason: str
    status: str = PENDING
    manager: str = "-"
    note: str = "-"

    def end_ord(self) -> int:
        """Inclusive final day ordinal of the request."""
        return self.start_ord + self.days - 1


def make_employee(emp: str, name: str, dept: str, balance: int) -> Employee:
    """Build a validated employee record."""
    return Employee(
        parse_text(emp, 16), parse_text(name, 20), parse_text(dept, 8), balance
    )


def make_request(req: str, emp: str, start_text: str, days: int, reason: str) -> Request:
    """Build a validated request in its initial pending state."""
    request_id = parse_text(req, 16)
    employee_id = parse_text(emp, 16)
    start_ord = parse_date(start_text)
    return Request(
        request_id,
        employee_id,
        int(start_text, 10),
        start_ord,
        days,
        parse_text(reason, 20),
    )


def parse_status(value: str) -> str:
    """Normalize a filter status or reject an unknown value."""
    status = value.upper()
    if status not in ALL_STATES:
        raise DomainError("ARG")
    return status


def parse_decision(value: str) -> str:
    """Map a manager decision to an approval or rejection action."""
    choice = value.lower()
    if choice == "approve":
        return APPROVED
    if choice == "reject":
        return REJECTED
    raise DomainError("ARG")


def assert_employee_invariants(employee: Employee) -> None:
    """Check balance and usage counters remain non-negative."""
    if employee.balance < 0 or employee.used < 0:
        raise DomainError("STATE")
