"""Token decoding and syntax validation for the fare engine."""
MAX_ID = 24


class InputError(Exception):
    """A recoverable protocol error carrying a stable code."""

    def __init__(self, code):
        Exception.__init__(self, code)
        self.code = code


def _ascii_digits(value):
    if not value:
        return False
    for ch in value:
        if ch < "0" or ch > "9":
            return False
    return True


def valid_id(value, limit=MAX_ID):
    """Accept a compact ASCII identifier."""
    if not value or len(value) > limit:
        return False
    for ch in value:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            return False
    return True


def parse_line(line):
    """Split one input line into an upper command and unique key/value pairs."""
    parts = line.strip().split()
    if not parts:
        return None, {}
    command = parts[0].upper()
    if not command.isascii() or not command.isalpha():
        raise InputError("BAD_SYNTAX")
    pairs = {}
    for token in parts[1:]:
        if "=" not in token:
            raise InputError("BAD_SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value or key in pairs:
            raise InputError("BAD_SYNTAX")
        if not key.isascii() or not key.replace("_", "a").isalnum():
            raise InputError("BAD_SYNTAX")
        pairs[key] = value
    return command, pairs


def require(pairs, keys):
    """Require an exact argument set."""
    if len(pairs) != len(keys) or any(key not in pairs for key in keys):
        raise InputError("BAD_SYNTAX")


def int_field(pairs, key, low, high):
    """Decode a bounded base-10 integer without locale or sign surprises."""
    raw = pairs.get(key, "")
    sign = raw.startswith("-")
    digits = raw[1:] if sign else raw
    if not _ascii_digits(digits):
        raise InputError("BAD_VALUE")
    value = int(raw)
    if value < low or value > high:
        raise InputError("BAD_VALUE")
    return value


def text_field(pairs, key, limit=MAX_ID):
    """Decode and validate a provider or route identifier."""
    value = pairs.get(key, "")
    if not valid_id(value, limit):
        raise InputError("BAD_VALUE")
    return value
