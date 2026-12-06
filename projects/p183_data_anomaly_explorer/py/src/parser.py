"""Line tokenizing, identifier validation and signed integer helpers."""

MAX_ID_LEN = 16
MAX_METRIC_LEN = 16
VALUE_LIMIT = 1000000
MAX_BP = 1000000


def tokenize(line):
    """Split a protocol line into whitespace separated tokens."""
    return line.strip().split()


def is_ascii_alnum(ch):
    if "a" <= ch <= "z":
        return True
    if "A" <= ch <= "Z":
        return True
    return "0" <= ch <= "9"


def valid_ident(token, limit):
    """Identifiers are short and restricted to alphanumerics, '_' and '-'."""
    if not token or len(token) > limit:
        return False
    for ch in token:
        if is_ascii_alnum(ch):
            continue
        if ch == "_" or ch == "-":
            continue
        return False
    return True


def parse_int(token):
    """Parse an optionally signed decimal integer, rejecting any extra chars."""
    if not token:
        return None
    body = token[1:] if token[0] in "+-" else token
    if not body:
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    sign = -1 if token[0] == "-" else 1
    magnitude = int(body)
    return sign * magnitude


def in_value_range(value):
    return -VALUE_LIMIT <= value <= VALUE_LIMIT


def trunc_div(num, den):
    """Divide toward zero so every language agrees on negative operands."""
    if den <= 0:
        return 0
    if num >= 0:
        return num // den
    return -((-num) // den)


def parse_count(token):
    """Positive bounded count used by TOP/SCAN."""
    value = parse_int(token)
    if value is None or value < 1 or value > 1000:
        return None
    return value


def parse_bp(token):
    """Basis point threshold in [0, MAX_BP]."""
    value = parse_int(token)
    if value is None or value < 0 or value > MAX_BP:
        return None
    return value


def valid_metric(token):
    """The wildcard selector '*' is always accepted, others follow id rules."""
    if token == "*":
        return True
    return valid_ident(token, MAX_METRIC_LEN)
