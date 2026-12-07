"""Strict token decoding and argument validation for Shadow Strike."""

MAX_TOKENS = 18
MAX_ID_LEN = 16
ID_EXTRA = "_-"


class ParseError(Exception):
    """A line-level or argument-level protocol fault."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def is_valid_id(text):
    """Return True only for a compact ASCII identifier."""
    if not text or len(text) > MAX_ID_LEN:
        return False
    for ch in text:
        if not (ch.isascii() and (ch.isalnum() or ch in ID_EXTRA)):
            return False
    return True


def parse_int(text):
    """Decode one strict decimal integer, including an optional sign."""
    if not text:
        raise ParseError("SYNTAX")
    body = text[1:] if text[0] in "+-" else text
    if not body:
        raise ParseError("SYNTAX")
    for ch in body:
        if ch < "0" or ch > "9":
            raise ParseError("SYNTAX")
    return int(text)


def tokenize(line):
    """Split a command line and build a duplicate-free parameter map."""
    parts = line.split()
    if not parts or len(parts) > MAX_TOKENS:
        raise ParseError("SYNTAX")
    command = parts[0]
    if not command.isascii() or not command.isalpha() or not command.isupper():
        raise ParseError("SYNTAX")
    pairs = {}
    for part in parts[1:]:
        if "=" not in part:
            raise ParseError("SYNTAX")
        key, value = part.split("=", 1)
        if not key or not key.isascii() or not key.islower() or key in pairs:
            raise ParseError("SYNTAX")
        pairs[key] = value
    return command, pairs


def ensure_keys(pairs, allowed):
    """Reject unknown parameter names for a selected command branch."""
    for key in pairs:
        if key not in allowed:
            raise ParseError("SYNTAX")


def require_int(pairs, name, low, high):
    """Return a required bounded integer field."""
    if name not in pairs:
        raise ParseError("SYNTAX")
    value = parse_int(pairs[name])
    if value < low or value > high:
        raise ParseError("RANGE")
    return value


def optional_int(pairs, name, low, high, default):
    """Return an optional bounded integer field or its default."""
    if name not in pairs:
        return default
    return require_int(pairs, name, low, high)


def require_id(pairs, name):
    """Return a required validated entity identifier."""
    if name not in pairs or not is_valid_id(pairs[name]):
        raise ParseError("SYNTAX")
    return pairs[name]
