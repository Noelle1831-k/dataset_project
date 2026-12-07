"""Goal entities, status vocabulary and integer basis-point invariants."""
from lexer import ProtocolError

MAX_ID_LEN = 24
MAX_CATEGORY_LEN = 24
MAX_AMOUNT = 10 ** 7
MAX_TARGET = 10 ** 7
MAX_DUE_DAY = 10 ** 6
BP_SCALE = 10000

STATUS_COMPLETE = "COMPLETE"
STATUS_ACTIVE = "ACTIVE"
STATUS_IDLE = "IDLE"
STATUS_ALL = (STATUS_COMPLETE, STATUS_ACTIVE, STATUS_IDLE)
ALERT_THRESHOLDS = (5000, 9000)


class Goal:
    """One savings goal expressed entirely in integer cents and bp."""

    __slots__ = ("goal_id", "target_cents", "funded_cents", "due_day", "seq")

    def __init__(self, goal_id, target_cents, due_day, seq):
        self.goal_id = goal_id
        self.target_cents = target_cents
        self.funded_cents = 0
        self.due_day = due_day
        self.seq = seq

    def progress_bp(self):
        return scale_bp(self.funded_cents, self.target_cents)

    def gap_cents(self):
        return gap_of(self.funded_cents, self.target_cents)

    def status(self):
        return status_for(self.progress_bp())


def scale_bp(funded, target):
    """Floor ratio in basis points, capped at 10000."""
    if target <= 0:
        return 0
    bp = (funded * BP_SCALE) // target
    if bp > BP_SCALE:
        return BP_SCALE
    if bp < 0:
        return 0
    return bp


def gap_of(funded, target):
    """Remaining cents, floored at zero."""
    missing = target - funded
    return missing if missing > 0 else 0


def status_for(bp):
    """Maps basis points onto the closed status vocabulary."""
    if bp >= BP_SCALE:
        return STATUS_COMPLETE
    if bp > 0:
        return STATUS_ACTIVE
    return STATUS_IDLE


def validate_id(value, what):
    """IDs are short, non-empty, whitespace-free tokens."""
    if len(value) == 0 or len(value) > MAX_ID_LEN:
        raise ProtocolError("RANGE")
    if "=" in value or "," in value:
        raise ProtocolError("SYNTAX")
    return value


def validate_category(value):
    """Category labels share the ID shape but are capped independently."""
    if len(value) == 0 or len(value) > MAX_CATEGORY_LEN:
        raise ProtocolError("RANGE")
    if "=" in value:
        raise ProtocolError("SYNTAX")
    return value


def validate_amount(value, allow_zero=False):
    """Money amounts are positive bounded integers (cents)."""
    if value < 0 or (value == 0 and not allow_zero):
        raise ProtocolError("RANGE")
    if value > MAX_AMOUNT:
        raise ProtocolError("RANGE")
    return value


def validate_target(value):
    """Savings targets must be strictly positive."""
    if value <= 0 or value > MAX_TARGET:
        raise ProtocolError("RANGE")
    return value


def validate_due(value):
    """Day indexes are non-negative and bounded."""
    if value < 0 or value > MAX_DUE_DAY:
        raise ProtocolError("RANGE")
    return value


def validate_status(value):
    """Only the three declared statuses may be used as filters."""
    if value not in STATUS_ALL:
        raise ProtocolError("RANGE")
    return value


def build_goal(goal_id, target_cents, due_day, seq):
    """Factory that applies every invariant before a goal enters the registry."""
    validate_id(goal_id, "goal")
    validate_target(target_cents)
    validate_due(due_day)
    return Goal(goal_id, target_cents, due_day, seq)
