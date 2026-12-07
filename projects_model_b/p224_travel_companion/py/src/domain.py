"""Domain entities, status constants and score invariants."""

from dataclasses import dataclass

STATUS_ACTIVE = "ACTIVE"
STATUS_PAUSED = "PAUSED"
STATUS_CLOSED = "CLOSED"

STATUSES = (STATUS_ACTIVE, STATUS_PAUSED, STATUS_CLOSED)

MAX_BPS = 10000
MIN_DIST = 1
MAX_BUDGET = 10 ** 12
MAX_DIST = 10 ** 9
MAX_MINS = 10 ** 9


class DomainError(Exception):
    """Raised when a value violates a domain invariant."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


@dataclass
class Trip:
    """A registered trip with its derived integer score."""

    trip_id: int
    name: str
    route: str
    dist: int
    mins: int
    budget: int
    status: str = STATUS_ACTIVE
    score: int = 0


def speed_bps(dist, mins):
    """Distance-per-minute rate expressed in basis points, capped."""
    if mins <= 0:
        return MAX_BPS
    raw = (dist * 600000) // mins
    return MAX_BPS if raw > MAX_BPS else raw


def value_bps(dist, budget):
    """Distance-per-cent value rate in basis points, capped."""
    if budget <= 0:
        return 0
    raw = (dist * 100000) // budget
    return MAX_BPS if raw > MAX_BPS else raw


def compute_score(dist, mins, budget):
    """Weighted blend: speed 3/5 and value 2/5, integer only."""
    fast = speed_bps(dist, mins)
    worth = value_bps(dist, budget)
    blended = (fast * 3 + worth * 2) // 5
    return MAX_BPS if blended > MAX_BPS else blended


def check_ranges(dist, mins, budget):
    """Validate numeric invariants prior to entity construction."""
    if dist < MIN_DIST or dist > MAX_DIST:
        raise DomainError("BAD_DIST")
    if mins < 0 or mins > MAX_MINS:
        raise DomainError("BAD_MINS")
    if budget < 0 or budget > MAX_BUDGET:
        raise DomainError("BAD_BUDGET")


def build_trip(trip_id, name, route, dist, mins, budget, status):
    """Construct a validated Trip with a freshly derived score."""
    if trip_id <= 0:
        raise DomainError("BAD_ID")
    if status not in STATUSES:
        raise DomainError("BAD_ENUM")
    check_ranges(dist, mins, budget)
    score = compute_score(dist, mins, budget)
    return Trip(trip_id, name, route, dist, mins, budget, status, score)


def status_transition(current, target):
    """Guard the allowed status transition graph."""
    if current == target:
        return target
    if current == STATUS_CLOSED:
        raise DomainError("CLOSED")
    if current == STATUS_PAUSED and target == STATUS_PAUSED:
        return target
    return target


def is_open(trip):
    """True when the trip still accepts mutations."""
    return trip.status != STATUS_CLOSED


def clone_trip(trip):
    """Return an independent copy used by journal snapshots."""
    return Trip(
        trip.trip_id,
        trip.name,
        trip.route,
        trip.dist,
        trip.mins,
        trip.budget,
        trip.status,
        trip.score,
    )
