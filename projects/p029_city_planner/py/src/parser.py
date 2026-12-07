"""Line tokenizer plus strict integer and building-type parsers."""

TYPE_NAMES = ["RES", "COM", "IND", "PARK", "ROAD"]
TYPE_CODES = {"RES": 0, "COM": 1, "IND": 2, "PARK": 3, "ROAD": 4}
COST = [1000, 1500, 2000, 500, 100]
UPKEEP = [10, 12, 15, 5, 2]
MAX_LEVEL = 5
MAX_DIM = 80
MAX_BUILDINGS = 1024
MAX_BUDGET = 5000000
INT_MAX = 2147483647


def tokenize(line):
    """Split a protocol line on arbitrary runs of whitespace."""
    return line.split()


def parse_int(text):
    """Strict base-10 parser; returns None for anything that is not an integer."""
    if text is None or len(text) == 0:
        return None
    sign = 1
    pos = 0
    if text[0] == "-":
        sign = -1
        pos = 1
    elif text[0] == "+":
        pos = 1
    if pos >= len(text):
        return None
    value = 0
    while pos < len(text):
        ch = text[pos]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if sign > 0 and value > INT_MAX:
            return None
        if sign < 0 and value > INT_MAX:
            return None
        pos += 1
    return sign * value


def parse_type(text):
    """Map a type token to its integer code, or -1 when unknown."""
    if text in TYPE_CODES:
        return TYPE_CODES[text]
    return -1


def type_name(code):
    if code < 0 or code >= len(TYPE_NAMES):
        return "NONE"
    return TYPE_NAMES[code]


def in_range(value, low, high):
    return value >= low and value <= high


def format_err(code):
    return "ERR " + code


def join_fields(parts):
    """Space-join protocol fields, stringifying integers exactly."""
    return " ".join([str(part) for part in parts])


def join_ints(prefix, values):
    """Append a run of integers to a prefix, keeping a single trailing space."""
    out = prefix
    for value in values:
        out = out + " " + str(value)
    return out
