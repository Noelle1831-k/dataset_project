"""Tokenizing and validation helpers for the budgeting line protocol."""

MIN_AMOUNT = 0
MAX_AMOUNT = 100000000
MIN_PRIO = 1
MAX_PRIO = 100
MAX_STEPS = 64
MAX_HISTORY = 128

ID_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")


def tokenize(line):
    """Split a raw input line into whitespace separated tokens."""
    tokens = []
    i = 0
    n = len(line)
    while i < n:
        c = line[i]
        if c in (" ", "\t", "\r"):
            i += 1
            continue
        start = i
        while i < n and line[i] not in (" ", "\t", "\r"):
            i += 1
        tokens.append(line[start:i])
    return tokens


def is_blank(line):
    return len(tokenize(line)) == 0


def is_comment(line):
    toks = tokenize(line)
    if len(toks) == 0:
        return False
    return toks[0].startswith("#")


def parse_id(text):
    """Return (value, code) for an identifier token."""
    if not text or len(text) > 24:
        return None, "ID"
    for ch in text:
        if ch not in ID_CHARS:
            return None, "ID"
    return text, None


def parse_kind(text):
    low = text.lower()
    if low == "income":
        return "income", None
    if low == "expense":
        return "expense", None
    return None, "KIND"


def parse_int(text):
    """Non-negative decimal integer parse without sign characters."""
    if not text:
        return None
    start = 0
    if text[0] == "+":
        start = 1
    if start >= len(text):
        return None
    value = 0
    for i in range(start, len(text)):
        ch = text[i]
        if ch < "0" or ch > "9":
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > MAX_AMOUNT:
            return None
    return value


def parse_amount(text):
    value = parse_int(text)
    if value is None or value < MIN_AMOUNT or value > MAX_AMOUNT:
        return None, "RANGE"
    return value, None


def parse_prio(text):
    value = parse_int(text)
    if value is None or value < MIN_PRIO or value > MAX_PRIO:
        return None, "RANGE"
    return value, None


def parse_count(text, upper):
    value = None
    if text:
        ok = True
        for ch in text:
            if ch < "0" or ch > "9":
                ok = False
                break
        if ok:
            value = int(text)
    if value is None:
        return None, "ARG"
    if value < 1 or value > upper:
        return None, "RANGE"
    return value, None


def parse_cat(text):
    if not text or len(text) > 24:
        return None, "ID"
    for ch in text:
        if ch not in ID_CHARS:
            return None, "ID"
    return text, None


def parse_selector(text):
    low = text.lower()
    if low in ("all", "*"):
        return "ALL", None
    if low == "income":
        return "income", None
    if low == "expense":
        return "expense", None
    return None, "KIND"
