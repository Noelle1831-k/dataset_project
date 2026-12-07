"""Domain constants, entity builders and shared integer arithmetic."""

ACCOUNT_TYPES = ("checking", "savings", "credit", "investment")
ENTRY_KINDS = ("expense", "income")
STATUS_OPEN = "OPEN"
STATUS_MET = "MET"
MAX_CENTS = 100000000
MAX_DAY = 100000


class DomainError(Exception):
    """Carries a stable machine-readable error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def make_account(account_id, name, kind, opened_day):
    """Build an account record from already validated fields."""
    return {"id": account_id, "name": name, "type": kind, "open": opened_day}


def make_budget(category, limit):
    """Build a category budget record."""
    return {"cat": category, "limit": limit}


def make_entry(entry_id, account, kind, category, amount, day):
    """Build a ledger entry record."""
    return {
        "id": entry_id,
        "acct": account,
        "kind": kind,
        "cat": category,
        "amt": amount,
        "day": day,
    }


def make_goal(goal_id, name, target, deadline):
    """Build a savings goal record with a zero starting balance."""
    return {"id": goal_id, "name": name, "target": target, "by": deadline, "funded": 0}


def goal_status(goal):
    """Return MET once the funded balance reaches the target."""
    return STATUS_MET if goal["funded"] >= goal["target"] else STATUS_OPEN


def util_bp(part, whole):
    """Non-negative floor basis points for part/whole."""
    if whole <= 0:
        return 0
    return part * 10000 // whole


def signed_bp(value, base):
    """Signed floor basis points, computed on magnitudes then re-signed."""
    if base <= 0:
        return 0
    magnitude = abs(value) * 10000 // base
    return -magnitude if value < 0 else magnitude


def clamp_top(requested, available):
    """Clamp a top-K request to the number of available rows."""
    return requested if requested < available else available
