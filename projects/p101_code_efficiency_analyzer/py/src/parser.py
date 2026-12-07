"""Token scanning and validation helpers for the efficiency analyzer."""

MAX_ID = 16
MAX_NAME = 20
MAX_N = 1000000
MAX_OPS = 100000000
MAX_SPACE = 100000000
INT_CEIL = 10 ** 15

FIELDS = ("n", "ops", "space")


def tokenize(line):
    """Split one protocol line into whitespace separated tokens."""
    text = line.strip()
    if text == "":
        return []
    return text.split()


def parse_int(token):
    """Strict signed decimal parse; None when the token is not a small integer."""
    if token is None:
        return None
    text = token
    if text == "":
        return None
    sign = 1
    if text[0] == "-":
        sign = -1
        text = text[1:]
    elif text[0] == "+":
        text = text[1:]
    if text == "":
        return None
    value = 0
    for ch in text:
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > INT_CEIL:
            return None
    return sign * value


def valid_id(token):
    if token is None or len(token) < 1 or len(token) > MAX_ID:
        return False
    for ch in token:
        if "a" <= ch <= "z" or "A" <= ch <= "Z" or "0" <= ch <= "9":
            continue
        if ch == "_" or ch == "-":
            continue
        return False
    return True


def valid_name(token):
    if token is None or len(token) < 1 or len(token) > MAX_NAME:
        return False
    for ch in token:
        code = ord(ch)
        if code < 33 or code > 126:
            return False
    return True


def field_of(token):
    """Map a metric token to its canonical name, or None."""
    if token in FIELDS:
        return token
    return None


def in_metric_bounds(field, value):
    """Check the configured domain of a record metric."""
    if field == "n":
        return 1 <= value <= MAX_N
    if field == "ops":
        return 0 <= value <= MAX_OPS
    if field == "space":
        return 0 <= value <= MAX_SPACE
    return False
