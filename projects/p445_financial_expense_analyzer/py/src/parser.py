"""Line tokenizing and strict integer/argument parsing helpers."""

MAX_AMOUNT = 100000000
MAX_ID = 1000000
MAX_DAY = 365
MAX_TOP = 100
MAX_CAT = 12


def tokenize(line):
    """Split a raw input line into stripped, non-empty tokens."""
    text = line.strip().replace("\t", " ")
    return [tok for tok in text.split(" ") if tok != ""]


def parse_uint(text, limit):
    """Parse a decimal non-negative integer; return None on syntax/overflow."""
    if text is None or text == "":
        return None
    if not text.isdigit():
        return None
    if len(text) > 1 and text[0] == "0":
        return None
    value = 0
    for ch in text:
        digit = ord(ch) - ord("0")
        if digit < 0 or digit > 9:
            return None
        value = value * 10 + digit
        if value > limit:
            return None
    return value


def parse_id(text):
    """Expense id: digits only, in [1, MAX_ID]."""
    value = parse_uint(text, MAX_ID)
    if value is None or value < 1:
        return None
    return value


def valid_cat(text):
    """Category: 1..12 uppercase ASCII letters."""
    if text is None:
        return False
    if len(text) < 1 or len(text) > MAX_CAT:
        return False
    for ch in text:
        if ch < "A" or ch > "Z":
            return False
    return True


def parse_amount(text):
    return parse_uint(text, MAX_AMOUNT)


def parse_day(text):
    value = parse_uint(text, MAX_DAY)
    if value is None or value < 1:
        return None
    return value


def parse_k(text):
    value = parse_uint(text, MAX_TOP)
    if value is None or value < 1:
        return None
    return value


def arity(tokens, expected):
    """True when the token count matches the expected command arity."""
    return len(tokens) == expected
