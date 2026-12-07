"""Tokenizers and validation helpers for the SavingsPlanner line protocol."""

MAX_TOKEN = 32
INT_LIMIT = 9000000000000000


def tokenize(line):
    """Split a raw input line into whitespace-separated tokens."""
    out = []
    i = 0
    n = len(line)
    while i < n:
        while i < n and line[i] in " \t\r\n":
            i += 1
        if i >= n:
            break
        start = i
        while i < n and line[i] not in " \t\r\n":
            i += 1
        out.append(line[start:i])
    return out


def parse_int(text):
    """Parse an optionally signed integer; return (ok, value)."""
    if text is None or len(text) == 0 or len(text) > 18:
        return (False, 0)
    neg = False
    pos = 0
    if text[0] == "+":
        pos = 1
    elif text[0] == "-":
        neg = True
        pos = 1
    if pos >= len(text):
        return (False, 0)
    value = 0
    while pos < len(text):
        ch = text[pos]
        if ch < "0" or ch > "9":
            return (False, 0)
        value = value * 10 + (ord(ch) - 48)
        pos += 1
    if neg:
        value = -value
    if value > INT_LIMIT or value < -INT_LIMIT:
        return (False, 0)
    return (True, value)


def valid_id(text):
    """Identifiers are 1..32 chars from [A-Za-z0-9_-]."""
    if len(text) < 1 or len(text) > MAX_TOKEN:
        return False
    for ch in text:
        if ch.isalnum():
            continue
        if ch == "_" or ch == "-":
            continue
        return False
    return True


def valid_name(text):
    """Display names are 1..32 visible characters without separators."""
    if len(text) < 1 or len(text) > MAX_TOKEN:
        return False
    for ch in text:
        if ch in " \t\r\n":
            return False
    return True


def parse_positive(text):
    """Parse a strictly positive integer amount."""
    ok, value = parse_int(text)
    if not ok or value <= 0:
        return (False, 0)
    return (True, value)
