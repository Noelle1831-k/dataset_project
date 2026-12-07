"""Line tokenizer, typed integer decoders and argument validators."""

MAX_ID_LEN = 16
MAX_INT = 100000


class ParseError(Exception):
    """Protocol-level failure carrying a stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def is_valid_id(text):
    """True when text is a legal 1..16 char task identifier."""
    if text is None or len(text) == 0 or len(text) > MAX_ID_LEN:
        return False
    for ch in text:
        if not (ch.isalnum() or ch == "_" or ch == "-"):
            return False
    return True


def tokenize_line(line):
    """Split one protocol line into (command, {key: value})."""
    parts = line.split()
    if not parts:
        raise ParseError("SYNTAX")
    command = parts[0].upper()
    fields = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            raise ParseError("SYNTAX")
        key, value = token.split("=")
        if not key or not value or key in fields:
            raise ParseError("SYNTAX")
        fields[key] = value
    return command, fields


def parse_int(text, low, high):
    """Decode a signed decimal integer inside [low, high]."""
    if text is None or len(text) == 0:
        raise ParseError("ARG")
    body = text[1:] if text[0] in "+-" else text
    if not body.isdigit() or not body.isascii():
        raise ParseError("ARG")
    value = int(body)
    if text[0] == "-":
        value = -value
    if value < low or value > high:
        raise ParseError("RANGE")
    return value


def require(fields, key):
    """Fetch a mandatory raw argument."""
    if key not in fields:
        raise ParseError("ARG")
    return fields[key]


def require_int(fields, key, low, high):
    """Fetch a mandatory bounded integer argument."""
    return parse_int(require(fields, key), low, high)


def optional_int(fields, key, low, high, fallback):
    """Fetch an optional bounded integer argument."""
    if key not in fields:
        return fallback
    return parse_int(fields[key], low, high)


def reject_unknown(fields, allowed):
    """Refuse keys outside the command's accepted vocabulary."""
    for key in fields:
        if key not in allowed:
            raise ParseError("ARG")
