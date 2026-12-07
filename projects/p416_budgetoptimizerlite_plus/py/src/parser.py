"""Tokenizing and strict field validation for the budget ledger protocol."""

MAX_AMOUNT = 100000000000
MAX_DAY = 366
MAX_ID = 15
MAX_CAT = 24


def tokenize(line):
    """Split a raw protocol line into whitespace separated tokens."""
    return line.split()


def parse_int(tok):
    """Parse a canonical signed decimal integer, rejecting junk padding."""
    if tok is None or tok == "":
        return None
    body = tok[1:] if tok[0] in "+-" else tok
    if body == "":
        return None
    for ch in body:
        if ch < "0" or ch > "9":
            return None
    neg = tok[0] == "-"
    value = 0
    for ch in body:
        value = value * 10 + (ord(ch) - 48)
    return -value if neg else value


def valid_id(text):
    if text is None or len(text) == 0 or len(text) > MAX_ID:
        return False
    for ch in text:
        if ch.isalnum() or ch == "_" or ch == "-":
            continue
        return False
    return True


def valid_category(text):
    if text is None or len(text) == 0 or len(text) > MAX_CAT:
        return False
    for ch in text:
        if ch.isalnum() or ch == "_":
            continue
        return False
    return True


def parse_kind(tok):
    if tok == "inc":
        return "inc"
    if tok == "exp":
        return "exp"
    return None


def parse_amount(tok):
    value = parse_int(tok)
    if value is None or value < 1 or value > MAX_AMOUNT:
        return None
    return value


def parse_day(tok):
    value = parse_int(tok)
    if value is None or value < 1 or value > MAX_DAY:
        return None
    return value


def parse_limit(tok):
    value = parse_int(tok)
    if value is None or value < 0 or value > MAX_AMOUNT:
        return None
    return value


def parse_bound(tok):
    value = parse_int(tok)
    if value is None or value < 0 or value > MAX_AMOUNT * 10:
        return None
    return value
