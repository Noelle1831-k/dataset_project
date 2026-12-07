"""Line lexer for the SecurityAnalyzer protocol."""

MAX_TOKEN = 64
INT_LIMIT = 9


class LexError(Exception):
    """Raised when a protocol line cannot be tokenized."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_tokens(line):
    """Split a raw input line on arbitrary whitespace."""
    return line.split()


def decode_int(raw):
    """Decode a base-10 integer token, or None when its shape is invalid."""
    if not raw or len(raw) > INT_LIMIT:
        return None
    sign = 1
    body = raw
    if raw[0] in "+-":
        if raw[0] == "-":
            sign = -1
        body = raw[1:]
    if not body or not body.isdigit():
        return None
    return sign * int(body)


def range_code(value, low, high):
    """Report RANGE when a decoded integer sits outside its domain."""
    if value < low or value > high:
        return "RANGE"
    return None


def decode_word(raw, limit=MAX_TOKEN):
    """Validate a short opaque identifier token."""
    if not raw or len(raw) > limit:
        return None
    for ch in raw:
        if not (ch.isalnum() or ch in "_.:-"):
            return None
    return raw


def decode_upper(raw, choices):
    """Decode a case-insensitive symbolic token against a fixed set."""
    if not raw or len(raw) > 8:
        return None
    value = raw.upper()
    if value in choices:
        return value
    return None


def parse_line(line):
    """Return (command, fields) for one non-blank line."""
    tokens = split_tokens(line.strip())
    if not tokens:
        return None, None
    command = tokens[0].upper()
    for ch in command:
        if not ch.isalpha():
            raise LexError("SYNTAX")
    fields = {}
    for token in tokens[1:]:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, raw = token.split("=", 1)
        key = key.lower()
        if not key or not raw or key in fields:
            raise LexError("SYNTAX")
        fields[key] = raw
    return command, fields
