"""Line tokenizer and strict typed lexemes for the ColorBlend engine."""

DIRECTIONS = ("horizontal", "vertical", "diagonal", "radial")
HEX_DIGITS = set("0123456789ABCDEFabcdef")
ID_CHARS = set("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_-")


class LexError(Exception):
    """A stable, printable command error."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a raw input line into whitespace-delimited tokens."""
    return line.strip().split()


def parse_int(text, low, high):
    """Decode a bounded decimal integer without accepting signs or blanks."""
    if not text or not text.isdigit():
        raise LexError("BAD_INT")
    value = int(text, 10)
    if value < low or value > high:
        raise LexError("RANGE")
    return value


def parse_id(text):
    """Validate an entity identifier and return it unchanged."""
    if not text or len(text) > 16:
        raise LexError("BAD_ID")
    for ch in text:
        if ch not in ID_CHARS:
            raise LexError("BAD_ID")
    return text


def parse_color(text):
    """Validate a #RRGGBB color and canonicalize its case."""
    if len(text) != 7 or text[0] != "#":
        raise LexError("BAD_COLOR")
    body = text[1:]
    for ch in body:
        if ch not in HEX_DIGITS:
            raise LexError("BAD_COLOR")
    return "#" + body.upper()


def parse_direction(text):
    """Validate a named blend direction."""
    if text not in DIRECTIONS:
        raise LexError("BAD_DIRECTION")
    return text


def parse_pair(text):
    """Split a single key=value token while rejecting empty sides."""
    if text.count("=") != 1:
        raise LexError("BAD_ARG")
    key, value = text.split("=")
    if not key or not value:
        raise LexError("BAD_ARG")
    return key, value
