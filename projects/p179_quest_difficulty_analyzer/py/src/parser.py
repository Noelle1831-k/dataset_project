"""Token and scalar parsers for the quest analyzer protocol."""

ERR_UNKNOWN = "UNKNOWN_CMD"
ERR_ARGS = "ARG_COUNT"
ERR_ID = "BAD_ID"
ERR_NUM = "BAD_NUM"
ERR_RANGE = "BAD_RANGE"
ERR_DUP = "DUP_ID"
ERR_MISS = "NOT_FOUND"
ERR_HISTORY = "EMPTY_HISTORY"
ERR_GRADE = "BAD_GRADE"
ERR_K = "BAD_K"
ERR_FULL = "FULL"

ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-"


def valid_id(text):
    """Return true only for the ASCII identifier alphabet."""
    if not text or len(text) > 24:
        return False
    for ch in text:
        if ch not in ID_CHARS:
            return False
    return True


def parse_int(token):
    """Parse a base-10 integer without accepting fractional syntax."""
    if not token:
        return None
    start = 0
    if token[0] in "+-":
        if len(token) == 1:
            return None
        start = 1
    for ch in token[start:]:
        if ch < "0" or ch > "9":
            return None
    try:
        return int(token, 10)
    except ValueError:
        return None


def parse_params(tokens):
    """Parse three numeric parameters, returning None on any syntax failure."""
    if len(tokens) != 3:
        return None
    values = []
    for token in tokens:
        value = parse_int(token)
        if value is None:
            return None
        values.append(value)
    return (values[0], values[1], values[2])


def in_param_range(enemy, skill, time):
    """Check the inclusive quest parameter domain."""
    return 1 <= enemy <= 100 and 1 <= skill <= 100 and 1 <= time <= 1000


def valid_grade(token):
    """Grade filters accepted by TOP and the grade helper."""
    return token in ("S", "A", "B", "C", "D", "ALL")


def positive_k(token):
    """Decode a ranking width, requiring a strictly positive integer."""
    value = parse_int(token)
    if value is None or value <= 0:
        return None
    return value
