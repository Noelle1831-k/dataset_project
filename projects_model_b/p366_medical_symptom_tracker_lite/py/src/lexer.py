"""Line tokenizer and typed field decoding for the tracker protocol."""

MAX_NAME_LEN = 32
NAME_CHARS = set("abcdefghijklmnopqrstuvwxyz0123456789-_")
DIGITS = set("0123456789")
KEY_CHARS = set("abcdefghijklmnopqrstuvwxyz_")


class ParseError(Exception):
    """Carries one of the canonical ERR codes."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a raw line on whitespace and drop empty fragments."""
    return [tok for tok in line.strip().split() if tok]


def split_fields(tokens):
    """Decode key=value tokens into a dict, rejecting malformed pairs."""
    fields = {}
    for tok in tokens:
        if "=" not in tok:
            raise ParseError("SYNTAX")
        key, value = tok.split("=", 1)
        if not key or not value or key in fields:
            raise ParseError("SYNTAX")
        for ch in key:
            if ch not in KEY_CHARS:
                raise ParseError("SYNTAX")
        fields[key] = value
    return fields


def decode_name(text, limit=MAX_NAME_LEN):
    """Validate an entity name and normalise it to lowercase."""
    if len(text) < 1 or len(text) > limit:
        raise ParseError("BAD_ARG")
    lowered = text.lower()
    for ch in lowered:
        if ch not in NAME_CHARS:
            raise ParseError("BAD_ARG")
    return lowered


def decode_int(text, low, high):
    """Parse a bounded decimal integer; signs and stray characters fail."""
    if not text:
        raise ParseError("BAD_ARG")
    for ch in text:
        if ch not in DIGITS:
            raise ParseError("BAD_ARG")
    value = int(text)
    if value < low or value > high:
        raise ParseError("BAD_ARG")
    return value


def decode_id(text):
    """Identifiers share the entity-name grammar but stay case sensitive."""
    if len(text) < 1 or len(text) > MAX_NAME_LEN:
        raise ParseError("BAD_ARG")
    for ch in text:
        if ch.lower() not in NAME_CHARS:
            raise ParseError("BAD_ARG")
    return text


def require_keys(fields, required, optional=()):
    """Enforce key presence and reject surplus keys."""
    for key in required:
        if key not in fields:
            raise ParseError("SYNTAX")
    for key in fields:
        if key not in required and key not in optional:
            raise ParseError("SYNTAX")


def parse_line(line):
    """Return (command, fields) for one protocol line."""
    tokens = tokenize(line)
    command = tokens[0]
    if not command.isalpha():
        raise ParseError("SYNTAX")
    return command.upper(), split_fields(tokens[1:])
