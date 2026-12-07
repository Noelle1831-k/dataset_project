"""Tokenizing and strictly validated integer argument parsing."""

MAX_ID = 1000000000
MAX_BYTES = 1000000000
MAX_PORT = 65535
MAX_FLAGS = 15
MAX_COUNT = 1000000
NAME_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_.-"


def tokenize(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def is_name(text):
    if text is None:
        return False
    if len(text) < 1 or len(text) > 16:
        return False
    for ch in text:
        if ch not in NAME_CHARS:
            return False
    return True


def parse_int(text):
    if text is None or text == "":
        return None
    body = text
    negative = False
    if body[0] == "-":
        negative = True
        body = body[1:]
    if body == "":
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    value = int(body)
    if negative:
        value = -value
    if value > MAX_ID or value < -MAX_ID:
        return None
    return value


def parse_bounded(tokens, index, low, high):
    if index >= len(tokens):
        return None
    value = parse_int(tokens[index])
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def expect_count(tokens, wanted):
    return len(tokens) == wanted


def classify_error(tokens, index, low, high):
    """Map a rejected numeric field to the precise ERR code."""
    if index >= len(tokens):
        return "ERR ARGS"
    value = parse_int(tokens[index])
    if value is None:
        return "ERR NUM"
    if value < low or value > high:
        return "ERR RANGE"
    return None
