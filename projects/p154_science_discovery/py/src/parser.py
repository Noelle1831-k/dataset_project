"""Line tokenizer and strict integer/field validators for the lab engine."""

FIELD_MAX = 32
MAX_BUDGET = 1000000000


def tokenize(line):
    parts = line.split()
    return parts


def parse_int(tok):
    """Parse a plain base-10 integer; returns None when malformed."""
    if tok is None:
        return None
    s = tok.strip()
    if len(s) == 0:
        return None
    start = 0
    neg = False
    if s[0] in "+-":
        neg = s[0] == "-"
        start = 1
        if len(s) == 1:
            return None
    i = start
    digits = 0
    val = 0
    while i < len(s):
        code = ord(s[i])
        if code < 48 or code > 57:
            return None
        val = val * 10 + (code - 48)
        digits += 1
        if digits > 12:
            return None
        i += 1
    if digits == 0:
        return None
    return -val if neg else val


def parse_positive(tok):
    v = parse_int(tok)
    if v is None or v <= 0:
        return None
    return v


def parse_nonneg(tok):
    v = parse_int(tok)
    if v is None or v < 0:
        return None
    return v


def valid_field(tok):
    if tok is None or len(tok) == 0 or len(tok) > FIELD_MAX:
        return False
    for ch in tok:
        code = ord(ch)
        ok = (48 <= code <= 57) or (65 <= code <= 90) or (97 <= code <= 122)
        if not ok and ch != "_" and ch != "-":
            return False
    return True


def parse_state(tok):
    if tok == "OPEN":
        return "OPEN"
    if tok == "LOCKED":
        return "LOCKED"
    if tok == "ARCHIVED":
        return "ARCHIVED"
    return None


def check_arity(parts, want):
    return len(parts) == want
