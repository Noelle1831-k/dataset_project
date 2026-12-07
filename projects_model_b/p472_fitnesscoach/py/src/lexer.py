"""Line lexer: tokenizes protocol lines and decodes typed values."""
MAX_TOKENS = 12
DIGITS = "0123456789"


class CliError(Exception):
    """Deterministic protocol error carrying a short code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def lex_line(line):
    """Split a raw line into (command, key/value pairs); None for blank lines."""
    parts = line.split()
    if not parts:
        return None
    if len(parts) > MAX_TOKENS + 1:
        raise CliError("TOO_MANY")
    pairs = {}
    for raw in parts[1:]:
        if raw.count("=") != 1:
            raise CliError("SYNTAX")
        key, val = raw.split("=")
        if not key or not key.isalpha() or not key.islower():
            raise CliError("BAD_KEY")
        if not val or key in pairs:
            raise CliError("DUP_KEY" if val else "SYNTAX")
        pairs[key] = val
    return parts[0], pairs


def require(pairs, needed, optional=()):
    """Enforce required keys, an optional allow-list and no extras."""
    for key in pairs:
        if key not in needed and key not in optional:
            raise CliError("BAD_KEY")
    for key in needed:
        if key not in pairs:
            raise CliError("MISSING")
    return pairs


def as_int(pairs, key, low, high):
    """Decode an unsigned decimal token and range-check it."""
    raw = pairs[key]
    if not raw or len(raw) > 9 or any(ch not in DIGITS for ch in raw):
        raise CliError("BAD_ARG")
    num = int(raw)
    if num < low or num > high:
        raise CliError("RANGE")
    return num


def as_id(pairs, key):
    """Decode a bounded ASCII identifier token."""
    raw = pairs[key]
    if not 1 <= len(raw) <= 12 or not raw.isascii() or not raw.isalnum():
        raise CliError("BAD_ARG")
    return raw


def as_enum(pairs, key, allowed):
    """Decode a symbolic token constrained to a known vocabulary."""
    raw = pairs[key]
    if raw not in allowed:
        raise CliError("BAD_ARG")
    return raw
