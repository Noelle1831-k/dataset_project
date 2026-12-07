"""Line tokenizer, integer parsing and domain validation helpers."""

CLASSES = ("interceptor", "bomber", "stealth")
STAT_FIELDS = ("atk", "def", "speed")
QUERY_FIELDS = ("atk", "def", "speed", "power", "missions", "kills", "damage")
OPS = ("lt", "le", "eq", "ge", "gt", "ne")

MAX_STAT = 200


def tokenize(line):
    """Split a raw protocol line into whitespace separated tokens."""
    parts = []
    for token in line.split():
        parts.append(token)
    return parts


def parse_int(text, low, high):
    """Parse a strictly decimal signed integer inside an inclusive range."""
    if text is None or len(text) == 0:
        return None
    body = text
    sign = 1
    if body[0] == "+":
        body = body[1:]
    elif body[0] == "-":
        sign = -1
        body = body[1:]
    if len(body) == 0 or len(body) > 12:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = sign * int(body)
    if value < low or value > high:
        return None
    return value


def parse_word(text, limit):
    """Accept a short identifier made of letters, digits, underscore and dash."""
    if text is None or len(text) == 0 or len(text) > limit:
        return None
    for ch in text:
        if ch.isalnum() or ch == "_" or ch == "-":
            continue
        return None
    return text


def parse_choice(text, choices):
    if text is None:
        return None
    for item in choices:
        if text == item:
            return item
    return None


def valid_class(text):
    return parse_choice(text, CLASSES)


def valid_stat_field(text):
    if parse_choice(text, STAT_FIELDS) is None:
        return None
    return text


def valid_query_field(text):
    if parse_choice(text, QUERY_FIELDS) is None:
        return None
    return text


def valid_op(text):
    if parse_choice(text, OPS) is None:
        return None
    return text


def compare(left, op, right):
    """Apply a comparison operator, defaulting to inequality."""
    if op == "lt":
        return left < right
    if op == "le":
        return left <= right
    if op == "eq":
        return left == right
    if op == "ge":
        return left >= right
    if op == "gt":
        return left > right
    return left != right
