"""Tokenizer and strict argument validators for the MealBox protocol."""

MAX_ID = 999999
MAX_PREP = 1440
MAX_PRICE = 500000
MAX_CALS = 5000
MAX_DAY = 6
NAME_LIMIT = 24


def tokenize(line):
    """Split a raw protocol line into whitespace separated tokens."""
    return line.split()


def parse_int(tok):
    """Parse a signed decimal integer strictly; return None when malformed."""
    if tok is None or len(tok) == 0:
        return None
    index = 0
    sign = 1
    if tok[0] == "-":
        sign = -1
        index = 1
    if index >= len(tok):
        return None
    value = 0
    while index < len(tok):
        ch = tok[index]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > 1000000000000:
            return None
        index += 1
    return sign * value


def in_range(value, low, high):
    """True when value parsed cleanly and sits inside the inclusive range."""
    if value is None:
        return False
    if value < low:
        return False
    return value <= high


def is_name(tok):
    """Accept short alphanumeric identifiers with underscore or hyphen."""
    if tok is None:
        return False
    if len(tok) < 1 or len(tok) > NAME_LIMIT:
        return False
    for ch in tok:
        if "a" <= ch <= "z":
            continue
        elif "A" <= ch <= "Z":
            continue
        elif "0" <= ch <= "9":
            continue
        elif ch == "_" or ch == "-":
            continue
        else:
            return False
    return True


def parse_command(line):
    """Return the uppercased token list for a line, or an empty list."""
    toks = tokenize(line)
    if len(toks) == 0:
        return []
    toks[0] = toks[0].upper()
    return toks


def check_arity(toks, expected):
    """Guard used by every router branch before touching arguments."""
    if len(toks) != expected:
        return False
    return True
