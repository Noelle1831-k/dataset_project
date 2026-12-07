"""Trip entities, travel modes and integer score rules."""

MODE_PAST = "PAST"
MODE_PLANNED = "PLANNED"
MODES = (MODE_PAST, MODE_PLANNED)
SCORE_CAP = 10000
SCORE_UNIT = 25
DAYS_MIN = 1
DAYS_MAX = 45
BUDGET_MIN = 0
BUDGET_MAX = 60000
ID_MIN = 3
ID_MAX = 12
DEST_MIN = 1
DEST_MAX = 20


class AppError(Exception):
    """Application error carrying a protocol ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


class Trip:
    """One travel record with a derived basis-point score."""

    def __init__(self, trip_id, dest, days, budget, mode):
        self.trip_id = trip_id
        self.dest = dest
        self.days = days
        self.budget = budget
        self.mode = mode
        self.score = compute_score(budget, days)

    def daily_cost(self):
        return self.budget // self.days

    def copy(self):
        return Trip(self.trip_id, self.dest, self.days, self.budget, self.mode)


def compute_score(budget, days):
    """Cap daily spend scaled by 25 into 0..10000 basis points."""
    if days <= 0:
        return 0
    daily = budget // days
    return min(SCORE_CAP, daily * SCORE_UNIT)


def build_trip(trip_id, dest, days, budget, mode):
    """Validate scalar invariants then build a Trip."""
    if mode not in MODES:
        raise AppError("ARG")
    if days < DAYS_MIN or days > DAYS_MAX:
        raise AppError("RANGE")
    if budget < BUDGET_MIN or budget > BUDGET_MAX:
        raise AppError("RANGE")
    return Trip(trip_id, dest, days, budget, mode)


def parse_mode(text):
    if text not in MODES:
        raise AppError("ARG")
    return text
