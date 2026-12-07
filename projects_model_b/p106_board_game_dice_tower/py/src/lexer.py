"""Line tokenizer and scalar validators for the dice tower CLI."""


class ParseError(Exception):
    """Raised when a command line cannot be decoded."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a line on whitespace and return its cleaned tokens."""
    return [part for part in line.strip().split() if part]


def decode_int(text, low, high):
    """Decode an integer token and enforce an inclusive range."""
    try:
        value = int(text)
    except (TypeError, ValueError):
        raise ParseError("ARG")
    if value < low or value > high:
        raise ParseError("RANGE")
    return value


def decode_name(text, limit=24):
    """Validate a compact lowercase player or tower name."""
    if not text or len(text) > limit:
        raise ParseError("ARG")
    for ch in text:
        if ch < "a" or ch > "z":
            raise ParseError("ARG")
    return text


def split_fields(tokens):
    """Turn key=value tokens into a dictionary without duplicates."""
    fields = {}
    for token in tokens:
        if "=" not in token:
            raise ParseError("SYNTAX")
        key, value = token.split("=", 1)
        if not key or not value or key in fields:
            raise ParseError("ARG")
        if any(ch not in "abcdefghijklmnopqrstuvwxyz0123456789_" for ch in key):
            raise ParseError("ARG")
        fields[key] = value
    return fields


def parse_line(line):
    """Return (command, fields), or raise ParseError for malformed input."""
    tokens = tokenize(line)
    if not tokens:
        return None, {}
    command = tokens[0].upper()
    if command != tokens[0]:
        raise ParseError("SYNTAX")
    fields = split_fields(tokens[1:])
    return command, fields
