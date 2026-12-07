"""Tokenization and strict scalar decoding for the complexity CLI."""


class LexError(Exception):
    """A malformed line or scalar argument."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_line(line):
    """Return the uppercase command token and raw key/value pairs."""
    parts = line.strip().split()
    if not parts:
        return None, {}
    cmd = parts[0].upper()
    pairs = {}
    for raw in parts[1:]:
        if "=" not in raw:
            raise LexError("SYNTAX")
        key, value = raw.split("=", 1)
        key = key.strip().lower()
        if not key or not value:
            raise LexError("ARG")
        if key in pairs:
            raise LexError("ARG")
        pairs[key] = value
    return cmd, pairs


def parse_int(value, low, high, field):
    """Parse a base-10 unsigned integer within inclusive bounds."""
    if not value or not value.isascii() or not value.isdigit():
        raise LexError("ARG")
    number = int(value, 10)
    if number < low or number > high:
        raise LexError("ARG")
    return number


def parse_choice(value, choices, field):
    """Return a validated lower-case choice token."""
    token = value.lower()
    if token not in choices:
        raise LexError("ARG")
    return token


def ensure_keys(pairs, allowed, required=()):
    """Reject unknown keys and report the first missing requirement."""
    for key in pairs:
        if key not in allowed:
            raise LexError("ARG")
    for key in required:
        if key not in pairs:
            raise LexError("ARG")


def parse_metrics(pairs, need_any=False):
    """Decode the four bounded complexity metrics."""
    values = {}
    bounds = {"loc": (1, 100000), "cyclo": (1, 10000),
              "depth": (0, 1000), "dup": (0, 1000)}
    for key, (low, high) in bounds.items():
        if key in pairs:
            values[key] = parse_int(pairs[key], low, high, key)
    if need_any and not values:
        raise LexError("ARG")
    if "loc" in values and "dup" in values and values["dup"] > values["loc"]:
        raise LexError("ARG")
    return values
