"""Tokenizing and primitive validation helpers for the stargazer CLI."""

ID_MAX = 32
NAME_MAX = 48
CONS_MAX = 24

def tokenize(line):
    """Split a raw input line into whitespace separated tokens."""
    return line.split()

def is_name_char(ch):
    if "a" <= ch <= "z":
        return True
    if "A" <= ch <= "Z":
        return True
    if "0" <= ch <= "9":
        return True
    return ch == "_" or ch == "-" or ch == "."

def valid_token(text, limit):
    """Validate an identifier-like token: charset check plus length bound."""
    if text is None:
        return False
    if len(text) < 1 or len(text) > limit:
        return False
    for ch in text:
        if not is_name_char(ch):
            return False
    return True

def is_int_token(text):
    """Accept an optional leading minus followed by at least one digit."""
    if text is None or text == "" or text == "-":
        return False
    start = 0
    if text[0] == "-":
        start = 1
    if start >= len(text):
        return False
    for i in range(start, len(text)):
        if text[i] < "0" or text[i] > "9":
            return False
    return True

def parse_int(text):
    """Return the integer value or None when the token is not a strict integer."""
    if not is_int_token(text):
        return None
    sign = 1
    start = 0
    if text[0] == "-":
        sign = -1
        start = 1
    value = 0
    while start < len(text):
        value = value * 10 + (ord(text[start]) - 48)
        start += 1
    return sign * value

def in_range(value, low, high):
    """Inclusive range predicate used by every domain guard."""
    if value is None:
        return False
    return value >= low and value <= high
