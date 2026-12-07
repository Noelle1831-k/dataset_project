"""Domain entities, status vocabulary and invariant helpers."""

AMOUNT_MAX = 100000000
ID_MIN, ID_MAX = 1, 999999
DAY_MIN, DAY_MAX = 1, 31
K_MAX = 64
HORIZON_MIN, HORIZON_MAX = 1, 365
MAX_RECORDS = 512
MAX_CATS = 64
MAX_JOURNAL = 96

STATUS_UNDER = "UNDER"
STATUS_EXACT = "EXACT"
STATUS_OVER = "OVER"
STATUS_NOBUDGET = "NOBUDGET"
ALERT_WARN_BPS = 7500
ALERT_CRIT_BPS = 9000


class Expense:
    """A single tracked expense record."""

    def __init__(self, rid, category, cents, day):
        self.rid = rid
        self.category = category
        self.cents = cents
        self.day = day

    def clone(self):
        """Return a detached copy of the record."""
        return Expense(self.rid, self.category, self.cents, self.day)


def utilization(spent, budget):
    """Return spend as basis points of budget, floored."""
    if budget <= 0:
        return 0
    return spent * 10000 // budget


def status_for(spent, budget):
    """Classify budget coverage for one category."""
    if budget <= 0:
        return STATUS_NOBUDGET
    if spent > budget:
        return STATUS_OVER
    if spent == budget:
        return STATUS_EXACT
    return STATUS_UNDER


def alert_level(util_bps):
    """Map utilisation basis points onto an alert tier."""
    if util_bps >= ALERT_CRIT_BPS:
        return "CRITICAL"
    if util_bps >= ALERT_WARN_BPS:
        return "WARN"
    return None


def default_scope():
    """Build the default REPORT scope dictionary."""
    return {"category": None, "day_min": DAY_MIN, "day_max": DAY_MAX,
            "min_cents": 0, "max_cents": AMOUNT_MAX, "horizon": 30}


def in_scope(rec, scope):
    """Predicate: does a record satisfy the current report scope."""
    if scope["category"] is not None and rec.category != scope["category"]:
        return False
    if rec.day < scope["day_min"] or rec.day > scope["day_max"]:
        return False
    return scope["min_cents"] <= rec.cents <= scope["max_cents"]
