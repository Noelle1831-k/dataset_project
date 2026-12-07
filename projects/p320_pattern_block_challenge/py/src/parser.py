"""Token and scalar validation helpers for the puzzle line protocol."""

VALID_SHAPES = ("SQ", "LN", "L", "T", "Z")
ID_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")
INT_LIMIT = 1000000000


def tokenize(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def parse_int(token):
    if token is None or token == "":
        return None
    signless = token[1:] if token[0] in "+-" else token
    if signless == "" or not signless.isdigit():
        return None
    value = int(token)
    if value < -INT_LIMIT or value > INT_LIMIT:
        return None
    return value


def valid_id(token):
    if token is None or len(token) < 1 or len(token) > 32:
        return False
    for char in token:
        if char not in ID_CHARS:
            return False
    return True


def valid_shape(token):
    return token in VALID_SHAPES


def int_in_range(value, low, high):
    return value is not None and value >= low and value <= high


def parse_dimensions(tokens):
    if len(tokens) != 3:
        return None
    width = parse_int(tokens[1])
    height = parse_int(tokens[2])
    if not int_in_range(width, 1, 40) or not int_in_range(height, 1, 40):
        return None
    return width, height


def command_error(code):
    return "ERR " + code
