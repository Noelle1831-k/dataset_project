"""Domain entities, modes and invariant checks for fare quotes."""
from lexer import InputError, int_field, text_field, require

MODES = ("bus", "rail", "taxi", "rideshare")
MAX_DISTANCE_M = 1000000
MAX_DURATION_S = 86400
MAX_MONEY = 100000000
MAX_DISCOUNT_BP = 9000


class Provider:
    """A transportation provider with an integer tariff and promotion."""

    def __init__(self, ident, mode, base, per_km, per_min, discount_bp=0):
        self.ident = ident
        self.mode = mode
        self.base = base
        self.per_km = per_km
        self.per_min = per_min
        self.discount_bp = discount_bp

    def fare(self, distance_m, duration_s):
        """Return the exact non-negative fare in cents."""
        subtotal = self.base
        subtotal += (self.per_km * distance_m) // 1000
        subtotal += (self.per_min * duration_s) // 60
        return subtotal - (subtotal * self.discount_bp) // 10000


class Quote:
    """One immutable fare observation produced by a QUOTE command."""

    def __init__(self, route, provider, mode, fare, best):
        self.route = route
        self.provider = provider
        self.mode = mode
        self.fare = fare
        self.best = best


def registration(pairs):
    """Build a provider from a validated REGISTER payload."""
    require(pairs, ("provider", "mode", "base", "km", "min"))
    ident = text_field(pairs, "provider", 16)
    mode = pairs["mode"]
    if mode not in MODES:
        raise InputError("BAD_VALUE")
    base = int_field(pairs, "base", 0, MAX_MONEY)
    per_km = int_field(pairs, "km", 0, 10000)
    per_min = int_field(pairs, "min", 0, 10000)
    return Provider(ident, mode, base, per_km, per_min)


def update_request(pairs):
    """Validate an UPDATE promotion request."""
    require(pairs, ("provider", "discount"))
    ident = text_field(pairs, "provider", 16)
    discount = int_field(pairs, "discount", 0, MAX_DISCOUNT_BP)
    return ident, discount


def quote_request(pairs):
    """Validate route metrics used to compare all providers."""
    require(pairs, ("route", "distance_m", "duration_s"))
    route = text_field(pairs, "route", 24)
    distance = int_field(pairs, "distance_m", 1, MAX_DISTANCE_M)
    duration = int_field(pairs, "duration_s", 1, MAX_DURATION_S)
    return route, distance, duration


def filter_request(pairs):
    """Validate a historical quote filter."""
    require(pairs, ("mode", "max_fare"))
    mode = pairs["mode"]
    if mode not in MODES:
        raise InputError("BAD_VALUE")
    maximum = int_field(pairs, "max_fare", 0, MAX_MONEY)
    return mode, maximum


def k_request(pairs):
    """Validate a leaderboard depth."""
    require(pairs, ("k",))
    return int_field(pairs, "k", 1, 20)


def steps_request(pairs):
    """Validate a rollback depth."""
    require(pairs, ("steps",))
    return int_field(pairs, "steps", 1, 1000)
