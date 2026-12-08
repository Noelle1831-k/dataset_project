"""Token decoding helpers for the password recipe line protocol."""


class LexError(Exception):
    """Structured syntax or argument error raised by the lexer."""

    def __init__(self, code, message):
        super().__init__(message)
        self.code = code
        self.message = message


def is_key(text):
    """Return True when text is a non-empty lowercase protocol key."""
    if not text:
        return False
    for ch in text:
        if not (ch.isascii() and (ch.islower() or ch.isdigit() or ch == "_")):
            return False
    return True


def tokenize(line):
    """Split a trimmed line into an uppercase verb and a key/value map."""
    words = line.split()
    if not words:
        raise LexError("E_SYNTAX", "empty command")
    verb = words[0].upper()
    if not verb.isascii() or not verb.isalpha():
        raise LexError("E_SYNTAX", "bad command token")
    values = {}
    for word in words[1:]:
        if word.count("=") != 1:
            raise LexError("E_SYNTAX", "expected key=value")
        key, raw = word.split("=", 1)
        key = key.lower()
        if not is_key(key) or raw == "":
            raise LexError("E_SYNTAX", "bad key or value")
        if key in values:
            raise LexError("E_ARG", "duplicate key " + key)
        values[key] = raw
    return verb, values


def parse_int(values, key, low, high, default=None, required=False):
    """Decode a bounded decimal integer, rejecting signs and leading zeros."""
    if key not in values:
        if required:
            raise LexError("E_ARG", "missing " + key)
        return default
    raw = values[key]
    if not raw.isascii() or not raw.isdigit():
        raise LexError("E_ARG", key + " must be an integer")
    if len(raw) > 1 and raw[0] == "0":
        raise LexError("E_ARG", key + " has a leading zero")
    try:
        number = int(raw, 10)
    except ValueError as exc:
        raise LexError("E_ARG", key + " is not numeric") from exc
    if number < low or number > high:
        raise LexError("E_RANGE", key + " out of range")
    return number


def parse_bool(values, key, required=True, default=None):
    """Decode a strict 0/1 policy flag."""
    if key not in values:
        if required:
            raise LexError("E_ARG", "missing " + key)
        return default
    raw = values[key]
    if raw == "0":
        return 0
    if raw == "1":
        return 1
    raise LexError("E_ARG", key + " must be 0 or 1")


def parse_id(values, key, required=True):
    """Decode a compact entity identifier."""
    if key not in values:
        if required:
            raise LexError("E_ARG", "missing " + key)
        return None
    raw = values[key]
    if not (1 <= len(raw) <= 32):
        raise LexError("E_RANGE", "id length out of range")
    for ch in raw:
        if not (ch.isascii() and (ch.isalnum() or ch in "_-")):
            raise LexError("E_ARG", "id contains forbidden characters")
    return raw


def reject_unknown(values, allowed):
    """Raise an argument error when a command carries an unknown key."""
    for key in values:
        if key not in allowed:
            raise LexError("E_ARG", "unknown key " + key)
