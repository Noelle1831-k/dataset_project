"""Domain entities, canonical mode tables and the integer trip cost model."""
from dataclasses import dataclass

RATE_CENTS = {"car": 90, "rail": 55, "bus": 35, "air": 120}
FEE_CENTS = {"car": 200, "rail": 300, "bus": 100, "air": 1500}
PACE_CENTI = {"car": 120, "rail": 45, "bus": 160, "air": 15}
FIXED_MIN = {"car": 10, "rail": 25, "bus": 15, "air": 90}
COMFORT_BP = {"car": 6000, "rail": 9000, "bus": 5000, "air": 7000}
TRAFFIC_MODES = ("car", "bus")
MODES = ("car", "rail", "bus", "air")
MAX_DISTANCE = 20000
MAX_BUDGET = 10000000
MAX_PRIORITY = 100


class DomainError(Exception):
    """Raised when an invariant breaks; carries a canonical ERR code."""

    def __init__(self, code):
        Exception.__init__(self, code)
        self.code = code


@dataclass
class Route:
    """A planned journey between two stations on one transport mode."""

    rid: str
    origin: str
    dest: str
    mode: str
    distance: int
    budget: int
    priority: int = 50
    cost: int = 0
    minutes: int = 0
    score: int = 0
    over: int = 0


def jam_percent(distance):
    """Deterministic congestion percentage for road-bound modes."""
    return (distance * 7 + 11) % 25


def compute_cost(mode, distance):
    """Return the integer cent cost before any operator budget clamp."""
    base = distance * RATE_CENTS[mode] + FEE_CENTS[mode]
    if mode in TRAFFIC_MODES:
        return base + base * jam_percent(distance) // 100
    return base


def compute_minutes(mode, distance):
    """Return the integer minute duration for one journey."""
    base = distance * PACE_CENTI[mode] // 100 + FIXED_MIN[mode]
    if mode in TRAFFIC_MODES:
        return base + base * jam_percent(distance) // 100
    return base


def compute_score(route, cost, minutes):
    """Score a journey 0..1000: cheaper, faster and comfier ranks higher."""
    if route.budget > 0:
        cost_term = min(450, cost * 450 // route.budget)
    else:
        cost_term = 0
    time_term = min(300, minutes // 4)
    comfort_term = (10000 - COMFORT_BP[route.mode]) // 40
    pref_term = route.priority // 5 - 10
    score = 1000 - cost_term - time_term - comfort_term + pref_term
    if score < 0:
        return 0
    if score > 1000:
        return 1000
    return score


def refresh(route):
    """Recompute every derived field after a create or update."""
    route.cost = compute_cost(route.mode, route.distance)
    route.minutes = compute_minutes(route.mode, route.distance)
    route.score = compute_score(route, route.cost, route.minutes)
    if route.budget > 0 and route.cost > route.budget:
        route.over = 1
    else:
        route.over = 0
    return route


def check_range(name, value, high):
    """Guard one integer invariant and normalise the error code."""
    if value < 0:
        raise DomainError("RANGE")
    if value > high:
        raise DomainError("RANGE")
    return value


def build(rid, origin, dest, mode, distance, budget, priority):
    """Validate raw decoded fields and produce a refreshed Route."""
    if mode not in MODES:
        raise DomainError("RANGE")
    if origin == dest:
        raise DomainError("RANGE")
    check_range("distance", distance, MAX_DISTANCE)
    check_range("budget", budget, MAX_BUDGET)
    check_range("priority", priority, MAX_PRIORITY)
    route = Route(rid, origin, dest, mode, distance, budget, priority)
    return refresh(route)


def copy_of(route):
    """Deep-copy one Route so journal snapshots stay immutable."""
    return Route(route.rid, route.origin, route.dest, route.mode, route.distance,
                 route.budget, route.priority, route.cost, route.minutes,
                 route.score, route.over)


def describe(route):
    """Render the shared key=value summary used by every listing command."""
    return "id=%s mode=%s cost=%d time=%d score=%d over=%d" % (
        route.rid, route.mode, route.cost, route.minutes, route.score, route.over)
