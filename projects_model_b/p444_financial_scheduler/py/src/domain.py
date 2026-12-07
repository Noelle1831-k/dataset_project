"""Domain entities, enumerations and invariant validation for the scheduler."""

from dataclasses import dataclass, replace

KIND_INCOME = "income"
KIND_EXPENSE = "expense"
KINDS = (KIND_INCOME, KIND_EXPENSE)

CYCLE_MONTHLY = "monthly"
CYCLE_ONCE = "once"
CYCLES = (CYCLE_MONTHLY, CYCLE_ONCE)

STATUS_ACTIVE = "active"
STATUS_SUSPENDED = "suspended"
STATUSES = (STATUS_ACTIVE, STATUS_SUSPENDED)

AMOUNT_MIN = 1
AMOUNT_MAX = 100000000
DAY_MIN = 1
DAY_MAX = 31
MONTH_MIN = 0
MONTH_MAX = 12

FIELDS = ("name", "amount", "day", "cycle", "month", "status")
REQUIRED = ("id", "kind", "name", "amount", "day", "cycle")
OPTIONAL = ("month", "status")


@dataclass
class Entry:
    """One scheduled income or expense obligation."""

    entry_id: str
    kind: str
    name: str
    amount: int
    day: int
    cycle: str
    month: int
    status: str


def check_fields(kind, name, amount, day, cycle, month, status):
    """Validate the complete field set and return an error code or OK."""
    if kind not in KINDS or cycle not in CYCLES or status not in STATUSES:
        return "E_ARG"
    if not isinstance(name, str) or not name:
        return "E_ARG"
    if not AMOUNT_MIN <= amount <= AMOUNT_MAX:
        return "E_RANGE"
    if not DAY_MIN <= day <= DAY_MAX:
        return "E_RANGE"
    if cycle == CYCLE_MONTHLY and month != 0:
        return "E_RANGE"
    if cycle == CYCLE_ONCE and not 1 <= month <= MONTH_MAX:
        return "E_RANGE"
    return "OK"


def build_entry(values):
    """Build a validated Entry from already-decoded field values."""
    code = check_fields(
        values["kind"], values["name"], values["amount"], values["day"],
        values["cycle"], values["month"], values["status"],
    )
    if code != "OK":
        return code, None
    entry = Entry(
        values["id"], values["kind"], values["name"], values["amount"],
        values["day"], values["cycle"], values["month"], values["status"],
    )
    return "OK", entry


def apply_patch(entry, field, value):
    """Return a validated copy of entry with one field replaced."""
    if field not in FIELDS:
        return "E_ARG", None
    patched = replace(entry, **{field: value})
    code = check_fields(
        patched.kind, patched.name, patched.amount, patched.day,
        patched.cycle, patched.month, patched.status,
    )
    if code != "OK":
        return code, None
    return "OK", patched


def in_month_scope(entry, month):
    """Monthly entries recur every month; once entries bind to one month."""
    if entry.cycle == CYCLE_MONTHLY:
        return True
    return entry.month == month


def render_entry(entry):
    """Render the canonical single-line row for an entity."""
    return (
        "id={} kind={} name={} amount={} day={} cycle={} month={} status={}".format(
            entry.entry_id, entry.kind, entry.name, entry.amount,
            entry.day, entry.cycle, entry.month, entry.status,
        )
    )


def copy_entry(entry):
    """Deep-copy a flat entry so registry snapshots stay independent."""
    return replace(entry)
