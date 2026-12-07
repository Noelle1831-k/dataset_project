"""Line tokenizer and argument validation helpers."""

MAX_ABS = 1000000000

ERR_ARGS = "ERR ARGS"
ERR_RANGE = "ERR RANGE"
ERR_SKU = "ERR SKU"
ERR_STATE = "ERR STATE"
ERR_CASH = "ERR CASH"
ERR_CAPACITY = "ERR CAPACITY"
ERR_NOENT = "ERR NOENT"
ERR_UNDO = "ERR UNDO"
ERR_CMD = "ERR CMD"


def tokenize(line):
    return line.split()


def parse_int(text):
    """Return a signed integer, or None when the literal is malformed."""
    if not text:
        return None
    body = text[1:] if text[0] in "+-" else text
    if not body:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    return int(text)


def in_range(value):
    return -MAX_ABS <= value <= MAX_ABS


def is_nonneg(value):
    return value >= 0


def is_positive(value):
    return value >= 1


def arity(tokens, expected):
    return len(tokens) == expected


def valid_sku(text):
    if len(text) < 1 or len(text) > 12:
        return False
    for ch in text:
        good = ("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9") or ch == "_"
        if not good:
            return False
    return True


def int_arg(tokens, index):
    """Parse an integer argument and enforce the shared range window."""
    value = parse_int(tokens[index])
    if value is None or not in_range(value):
        return None
    return value
