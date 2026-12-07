"""Token decoding and strict scalar validation for the route protocol."""

MAX_NAME = 16


def _letter(ch):
    return ("A" <= ch <= "Z") or ("a" <= ch <= "z")


def _digit(ch):
    return "0" <= ch <= "9"


def valid_name(text):
    """Return True for a canonical road/node identifier."""
    if len(text) == 0 or len(text) > MAX_NAME or not _letter(text[0]):
        return False
    for ch in text[1:]:
        if not (_letter(ch) or _digit(ch) or ch == "_"):
            return False
    return True


def parse_int(text, low, high):
    """Parse an unsigned bounded decimal integer, or return None."""
    if not text:
        return None
    body = text[1:] if text[0] == "+" else text
    if not body or not all(_digit(ch) for ch in body):
        return None
    value = int(body)
    if value < low or value > high:
        return None
    return value


def tokenize(line):
    """Split on horizontal whitespace without interpreting quoting."""
    return line.strip().split()


def decode_pair(token):
    """Split a single key=value token; return None when malformed."""
    if "=" not in token:
        return None
    key, value = token.split("=", 1)
    if not key or not value or "=" in value:
        return None
    return key, value


def decode_fields(tokens, allowed):
    """Decode key=value fields, rejecting repeats and unknown keys."""
    fields = {}
    for token in tokens:
        pair = decode_pair(token)
        if pair is None:
            return None, "BAD_ARG"
        key, value = pair
        if key not in allowed:
            return None, "BAD_FIELD"
        if key in fields:
            return None, "BAD_ARG"
        fields[key] = value
    return fields, None
