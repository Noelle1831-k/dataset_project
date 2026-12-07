"""Domain entities, constants and exact integer efficiency rules."""

from dataclasses import dataclass

ROLES = ("eng", "sales", "support", "design")
INITIAL_MORALE = 70
INITIAL_LOAD = 0
MAX_STAT = 100
BANDS = ((8000, "ELITE"), (6000, "STRONG"), (4000, "STEADY"), (0, "RISK"))


@dataclass
class Employee:
    """One staff member with deterministic integer attributes."""

    ident: str
    role: str
    skill: int
    morale: int = INITIAL_MORALE
    load: int = INITIAL_LOAD


def clamp(value, low, high):
    """Clamp an integer to an inclusive range."""
    if value < low:
        return low
    if value > high:
        return high
    return value


def make_employee(ident, role, skill):
    """Build a new employee after the caller has validated its arguments."""
    return Employee(ident=ident, role=role, skill=skill,
                    morale=INITIAL_MORALE, load=INITIAL_LOAD)


def efficiency(employee):
    """Compute efficiency basis points using only exact integers."""
    raw = employee.skill * 60 + employee.morale * 40 - employee.load * 25
    return clamp(raw, 0, 10000)


def load_status(employee):
    """Classify workload for mutation responses."""
    if employee.load >= MAX_STAT:
        return "OVERLOADED"
    if employee.load >= 80:
        return "HIGH_LOAD"
    return "ACTIVE"


def band_for(eff_bp):
    """Map efficiency to a stable descriptive band."""
    for threshold, label in BANDS:
        if eff_bp >= threshold:
            return label
    return "RISK"


def copy_employee(employee):
    """Return an independent copy suitable for a rollback snapshot."""
    return Employee(employee.ident, employee.role, employee.skill,
                    employee.morale, employee.load)
