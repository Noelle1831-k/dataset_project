"""Line tokenizer and strict scalar decoders."""


class LexError(Exception):
    """Carries a stable protocol error code."""

    def __init__(self, code, detail=""):
        super().__init__(detail or code)
        self.code = code
        self.detail = detail


def tokenize(line):
    """Split one input line into whitespace-delimited tokens."""
    return line.strip().split()


def split_key_value(token):
    """Decode a single key=value token with non-empty sides."""
    if "=" not in token:
        raise LexError("SYNTAX", "missing equals")
    key, value = token.split("=", 1)
    if not key or not value or "=" in value:
        raise LexError("SYNTAX", "bad key value")
    return key, value


def parse_key_values(tokens, allowed, required):
    """Validate keys and return a decoded argument dictionary."""
    args = {}
    for token in tokens:
        key, value = split_key_value(token)
        if key not in allowed:
            raise LexError("SYNTAX", "unknown key")
        if key in args:
            raise LexError("SYNTAX", "duplicate key")
        args[key] = value
    for key in required:
        if key not in args:
            raise LexError("BAD_ARG", "missing key")
    return args


def parse_int(value, low, high):
    """Parse a bounded non-negative base-10 integer."""
    if not value or not value.isdigit():
        raise LexError("BAD_ARG", "not an integer")
    try:
        number = int(value)
    except ValueError as exc:
        raise LexError("BAD_ARG", "integer failure") from exc
    if number < low or number > high:
        raise LexError("BAD_ARG", "integer out of range")
    return number


def is_track_id(value):
    """Check the canonical identifier grammar."""
    if not value or len(value) > 16:
        return False
    if not value[0].isalpha():
        return False
    for ch in value[1:]:
        if not (ch.isalnum() or ch in "_-"):
            return False
    return True
