"""Tokenizer and strict integer parsing for the alpha-mask engine."""

MAX_DIM = 64
MAX_CELLS = 4096
MAX_UNDO = 128
MAX_TOP = 64
INT_LIMIT = 1000000000

COMMANDS = ("INIT", "SET", "RECT", "FLOOD", "CROP", "UNDO", "QUERY", "QUIT")
FIXED_ARITY = {
    "INIT": 2,
    "SET": 3,
    "RECT": 5,
    "FLOOD": 3,
    "CROP": 4,
    "UNDO": 0,
    "QUIT": 0,
}


def parse_int(token):
    """Strict `[+-]?[0-9]+` parse; None when the token is not a plain integer."""
    if token is None:
        return None
    text = token
    if text == "":
        return None
    pos = 0
    sign = 1
    if text[0] == "-" or text[0] == "+":
        if text[0] == "-":
            sign = -1
        pos = 1
    if pos >= len(text):
        return None
    value = 0
    while pos < len(text):
        ch = text[pos]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > INT_LIMIT:
            return None
        pos += 1
    return sign * value


def parse_all(tokens):
    out = []
    for token in tokens:
        num = parse_int(token)
        if num is None:
            return None
        out.append(num)
    return out


def in_range(value, low, high):
    if value < low:
        return False
    if value > high:
        return False
    return True


def capacity_ok(width, height):
    if not in_range(width, 1, MAX_DIM):
        return False
    if not in_range(height, 1, MAX_DIM):
        return False
    return width * height <= MAX_CELLS


def parse_line(line):
    """Return (kind, payload, args); kind is skip/quit/err/call."""
    text = line.strip()
    if text == "" or text.startswith("#"):
        return ("skip", None, None)
    tokens = text.split()
    name = tokens[0].upper()
    if name not in COMMANDS:
        return ("err", "UNKNOWN_CMD", None)
    args = tokens[1:]
    if name == "QUIT":
        if len(args) != 0:
            return ("err", "BAD_ARGS", None)
        return ("quit", None, None)
    if name == "QUERY":
        if len(args) < 1 or len(args) > 2:
            return ("err", "BAD_ARGS", None)
        return ("call", name, args)
    if len(args) != FIXED_ARITY[name]:
        return ("err", "BAD_ARGS", None)
    nums = parse_all(args)
    if nums is None:
        return ("err", "BAD_ARGS", None)
    return ("call", name, nums)
