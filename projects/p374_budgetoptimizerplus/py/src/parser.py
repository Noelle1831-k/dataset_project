"""Tokenisation and strict integer/identifier validation for the CLI protocol."""

MAX_MONEY = 1000000000
MAX_BALANCE = 1000000000000
MAX_ID = 1000000
MAX_DAY = 365
MAX_CATEGORY = 16

def split_line(line):
    """Split a raw protocol line into whitespace-delimited tokens."""
    return line.strip().split()

def is_digits(text):
    """Return True when text is an optional sign followed by digits only."""
    if not text:
        return False
    start = 1 if text[0] in "+-" else 0
    if start == len(text):
        return False
    for ch in text[start:]:
        if ch < "0" or ch > "9":
            return False
    return True

def parse_int(text, limit):
    """Parse a bounded non-negative integer, returning None on any defect."""
    if not is_digits(text):
        return None
    value = int(text)
    if value < 0 or value > limit:
        return None
    return value

def parse_id(text):
    """Parse an entity id in the inclusive range 1..MAX_ID."""
    value = parse_int(text, MAX_ID)
    if value is None or value == 0:
        return None
    return value

def parse_money(text):
    """Parse a non-negative cents amount up to MAX_MONEY."""
    return parse_int(text, MAX_MONEY)

def parse_day(text):
    """Parse a day-of-year in the inclusive range 1..MAX_DAY."""
    value = parse_int(text, MAX_DAY)
    if value is None or value == 0:
        return None
    return value

def valid_category(text):
    """Validate a lowercase category token (digits, dashes, underscores)."""
    if len(text) == 0 or len(text) > MAX_CATEGORY:
        return False
    for ch in text:
        if "a" <= ch <= "z":
            continue
        if "0" <= ch <= "9":
            continue
        if ch == "_" or ch == "-":
            continue
        return False
    return True

def arg_count(args, expected):
    """Return True when the argument vector has exactly the expected size."""
    return len(args) == expected
