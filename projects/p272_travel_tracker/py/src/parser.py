"""Tokenizing and strict scalar validation helpers for the travel engine."""

FIELDS = ("dest", "year", "days", "rating", "cost")
INT_BOUNDS = {
    "year": (1900, 2100),
    "days": (1, 365),
    "rating": (0, 100),
    "cost": (0, 10000000),
}
NAME_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"


def tokenize(line):
    """Split a raw protocol line into whitespace tokens."""
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_int(token):
    """Strict signed base-10 parse; None means malformed."""
    if not token:
        return None
    start = 0
    if token[0] == "+" or token[0] == "-":
        start = 1
        if len(token) == 1:
            return None
    digits = token[start:]
    for ch in digits:
        if ch < "0" or ch > "9":
            return None
    return int(token)


def valid_name(token, limit):
    """Identifiers and destinations use a restricted portable alphabet."""
    if len(token) < 1 or len(token) > limit:
        return False
    for ch in token:
        if ch not in NAME_CHARS:
            return False
    return True


def in_bounds(field, value):
    low, high = INT_BOUNDS[field]
    return value >= low and value <= high


def validate_add(argv):
    """Return (trip, None) on success or (None, error_code) on rejection."""
    if len(argv) != 6:
        return None, "ERR SYNTAX"
    tid, dest, year_tok, days_tok, rating_tok, cost_tok = argv
    if not valid_name(tid, 16) or not valid_name(dest, 24):
        return None, "ERR DOMAIN"
    year = parse_int(year_tok)
    days = parse_int(days_tok)
    rating = parse_int(rating_tok)
    cost = parse_int(cost_tok)
    if year is None or days is None or rating is None or cost is None:
        return None, "ERR SYNTAX"
    values = {"year": year, "days": days, "rating": rating, "cost": cost}
    for field in ("year", "days", "rating", "cost"):
        if not in_bounds(field, values[field]):
            return None, "ERR DOMAIN"
    trip = {"id": tid, "dest": dest}
    trip.update(values)
    return trip, None


def validate_field(field, token):
    """Validate one UPDATE value; returns (value, None) or (None, code)."""
    if field == "dest":
        if not valid_name(token, 24):
            return None, "ERR DOMAIN"
        return token, None
    if field not in INT_BOUNDS:
        return None, "ERR ARG"
    value = parse_int(token)
    if value is None:
        return None, "ERR SYNTAX"
    if not in_bounds(field, value):
        return None, "ERR DOMAIN"
    return value, None
