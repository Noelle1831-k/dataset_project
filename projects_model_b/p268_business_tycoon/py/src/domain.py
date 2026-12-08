"""Company entities, invariants, and immutable-style state snapshots."""

from dataclasses import dataclass, field

from lexer import LexError, parse_choice, parse_id, parse_int

ROLES = ("ENG", "SALES", "OPS")
MAX_STAFF = 96
MAX_SKILL = 100
MAX_SALARY = 100000
MAX_CAPITAL = 1000000000


@dataclass
class Employee:
    """A single employee record with invariant-bounded fields."""

    id: str
    role: str
    skill: int
    salary: int

    def copy(self):
        """Return a detached value copy."""
        return Employee(self.id, self.role, self.skill, self.salary)

    def canonical(self):
        """Render the employee fields in protocol order."""
        return "id={} role={} skill={} salary={}".format(
            self.id, self.role, self.skill, self.salary
        )


@dataclass
class CompanyState:
    """Mutable company ledger; snapshots are detached copies."""

    capital: int = 0
    turn: int = 0
    initialized: bool = False
    total_revenue: int = 0
    total_cost: int = 0
    employees: dict = field(default_factory=dict)

    def reset(self, capital):
        """Reset all counters and staff for a fresh INIT."""
        self.capital = capital
        self.turn = 0
        self.initialized = True
        self.total_revenue = 0
        self.total_cost = 0
        self.employees.clear()

    def snapshot(self):
        """Capture a fully detached state for journal replay."""
        staff = {key: value.copy() for key, value in self.employees.items()}
        return CompanyState(
            self.capital,
            self.turn,
            self.initialized,
            self.total_revenue,
            self.total_cost,
            staff,
        )


def make_employee(identifier, role_text, skill_text, salary_text):
    """Build a validated employee from raw protocol values."""
    employee_id = parse_id(identifier)
    role = parse_choice(role_text, ROLES)
    skill = parse_int(skill_text, 0, MAX_SKILL)
    salary = parse_int(salary_text, 0, MAX_SALARY)
    return Employee(employee_id, role, skill, salary)


def validate_capital(text):
    """Decode an INIT capital value."""
    return parse_int(text, 0, MAX_CAPITAL)


def ensure_initialized(state):
    """Guard commands that need an active company."""
    if not state.initialized:
        raise LexError("UNINIT")
