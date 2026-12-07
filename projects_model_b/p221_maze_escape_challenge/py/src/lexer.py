"""Line tokenizer and strict primitive decoders for the maze CLI."""

DIRECTIONS = ("N", "E", "S", "W")


class LexError(Exception):
    """A recoverable protocol error carrying a stable output code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a command line and command/field tokens."""
    parts = line.strip().split()
    if not parts:
        raise LexError("SYNTAX")
    command = parts[0].upper()
    if not command.isalpha():
        raise LexError("SYNTAX")
    fields = {}
    for item in parts[1:]:
        if item.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = item.split("=", 1)
        if not key or not value or not key.replace("_", "a").isalnum():
            raise LexError("SYNTAX")
        key = key.lower()
        if key in fields:
            raise LexError("SYNTAX")
        fields[key] = value
    return command, fields


def parse_int(value, low, high):
    """Decode a bounded canonical base-10 integer."""
    body = value[1:] if value.startswith("-") else value
    if not body or not body.isdigit():
        raise LexError("BAD_ARG")
    number = int(value)
    if number < low or number > high:
        raise LexError("BAD_ARG")
    return number


def parse_cell(value, height, width):
    """Decode a row,column coordinate pair."""
    pieces = value.split(",")
    if len(pieces) != 2:
        raise LexError("BAD_ARG")
    row = parse_int(pieces[0], 0, height - 1)
    col = parse_int(pieces[1], 0, width - 1)
    return row, col


def parse_direction(value):
    """Validate and normalize a compass direction."""
    direction = value.upper()
    if direction not in DIRECTIONS:
        raise LexError("BAD_ARG")
    return direction


def require_keys(fields, required, optional=()):
    """Reject missing, duplicate or unknown command fields."""
    for key in required:
        if key not in fields:
            raise LexError("BAD_ARG")
    allowed = set(required) | set(optional)
    for key in fields:
        if key not in allowed:
            raise LexError("SYNTAX")
    if len(fields) > len(allowed):
        raise LexError("SYNTAX")
