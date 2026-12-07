"""Tokenizer and typed value decoders for the FitnessMentor line protocol."""


class ParseError(Exception):
    """A recoverable command syntax or argument failure."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def _is_token_char(ch):
    """Return True for the ASCII identifier alphabet."""
    return (("a" <= ch <= "z") or ("A" <= ch <= "Z")
            or ("0" <= ch <= "9") or ch in ("_", "-"))


def tokenize(line):
    """Split one line into an uppercase command and a key/value mapping."""
    text = line.strip()
    if not text or text.startswith("#"):
        return "", {}
    parts = text.split()
    command = parts[0].upper()
    args = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            raise ParseError("SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value or key in args:
            raise ParseError("SYNTAX")
        if not all(_is_token_char(ch) for ch in key):
            raise ParseError("SYNTAX")
        args[key] = value
    return command, args


def require_keys(args, required, allowed=None):
    """Enforce an exact required set and an optional allowed superset."""
    names = set(args)
    wanted = set(required)
    permitted = wanted if allowed is None else set(allowed)
    if not wanted.issubset(names) or not names.issubset(permitted):
        raise ParseError("ARGS")


def as_int(args, key, low, high):
    """Decode a bounded decimal integer without accepting signs or spaces."""
    value = args[key]
    if not value or (value[0] == "-" and len(value) == 1):
        raise ParseError("ARGS")
    digits = value[1:] if value[0] == "-" else value
    if not digits or not all("0" <= ch <= "9" for ch in digits):
        raise ParseError("ARGS")
    number = int(value)
    if number < low or number > high:
        raise ParseError("ARGS")
    return number


def as_choice(args, key, choices):
    """Decode one canonical lowercase choice token."""
    value = args[key]
    if value not in choices:
        raise ParseError("ARGS")
    return value


def as_id(args, key, maximum=32):
    """Decode a bounded ASCII identifier token."""
    value = args[key]
    if not value or len(value) > maximum:
        raise ParseError("ARGS")
    if not all(_is_token_char(ch) for ch in value):
        raise ParseError("ARGS")
    return value
