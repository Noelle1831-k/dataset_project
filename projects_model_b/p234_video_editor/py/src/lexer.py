"""Line tokenization and strict key=value decoding."""


class LexError(Exception):
    """A recoverable protocol error with a stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(raw):
    """Split one input line into trimmed non-empty tokens."""
    text = raw.strip()
    if not text:
        return []
    return text.split()


def parse_int(text):
    """Parse a complete signed decimal integer, rejecting signs like '+'."""
    if not text:
        raise LexError("SYNTAX")
    start = 1 if text[0] == "-" else 0
    if start == len(text):
        raise LexError("SYNTAX")
    for i in range(start, len(text)):
        if text[i] < "0" or text[i] > "9":
            raise LexError("SYNTAX")
    try:
        return int(text)
    except ValueError:
        raise LexError("SYNTAX")


def parse_kv(tokens, allowed, required):
    """Decode tokens as key=value, enforcing unique, known and required keys."""
    values = {}
    for token in tokens:
        if "=" not in token:
            raise LexError("SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value or key in values or key not in allowed:
            raise LexError("SYNTAX")
        values[key] = value
    for key in required:
        if key not in values:
            raise LexError("SYNTAX")
    return values


def int_field(values, key, default=None, low=None, high=None):
    """Read an optional integer field with inclusive bounds."""
    if key not in values:
        if default is None:
            raise LexError("SYNTAX")
        return default
    number = parse_int(values[key])
    if low is not None and number < low:
        raise LexError("RANGE")
    if high is not None and number > high:
        raise LexError("RANGE")
    return number


def valid_id(text):
    """Return True for a non-empty 1..20 character identifier."""
    if not text or len(text) > 20:
        return False
    return all(ch.isalnum() or ch == "_" for ch in text)


def require_id(text):
    """Validate and return an identifier."""
    if not valid_id(text):
        raise LexError("SYNTAX")
    return text
