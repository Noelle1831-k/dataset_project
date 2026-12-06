"""Tokenizer and strict scalar scanners for the travel line protocol.

Every scanner is total: it either returns a clean value or ``None``. No
exception is ever raised for malformed input, which keeps the driver loop
alive after an error line.
"""

ID_MAX = 16
DEST_MAX = 16
ACT_MAX = 12
MAX_ACTS = 8
INT_LIMIT = 1000000000


def tokenize(line):
    """Split a raw stdin line into whitespace separated tokens."""
    return line.split()


def valid_token(text, limit):
    """True when text is 1..limit chars of [A-Za-z0-9_]."""
    if len(text) < 1 or len(text) > limit:
        return False
    for ch in text:
        if "a" <= ch <= "z":
            continue
        if "A" <= ch <= "Z":
            continue
        if "0" <= ch <= "9":
            continue
        if ch == "_":
            continue
        return False
    return True


def parse_int(text):
    """Strict signed decimal scan; returns None on any syntax problem."""
    if len(text) == 0:
        return None
    pos = 0
    sign = 1
    if text[0] == "-":
        sign = -1
        pos = 1
    elif text[0] == "+":
        pos = 1
    if pos >= len(text):
        return None
    value = 0
    while pos < len(text):
        ch = text[pos]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > INT_LIMIT:
            return None
        pos += 1
    return sign * value


def parse_bounded(text, low, high):
    """Parse an integer that must fall inside the inclusive range."""
    value = parse_int(text)
    if value is None:
        return None
    if value < low or value > high:
        return None
    return value


def parse_activity_list(text):
    """Decode the optional comma separated activity column."""
    if text == "-":
        return []
    parts = text.split(",")
    if len(parts) > MAX_ACTS:
        return None
    acts = []
    seen = set()
    for part in parts:
        if not valid_token(part, ACT_MAX):
            return None
        if part in seen:
            return None
        seen.add(part)
        acts.append(part)
    return acts


def split_head(line):
    """Return (verb, rest-tokens) without validating the verb."""
    tokens = tokenize(line)
    if len(tokens) == 0:
        return None, []
    return tokens[0], tokens[1:]
