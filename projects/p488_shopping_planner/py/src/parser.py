"""Tokenizer and strict integer/word validators for the shopping planner."""

MAX_TOKENS = 20
INT_CAP = 1000000000


def split_ws(line):
    """Split a protocol line into whitespace separated tokens."""
    fields = []
    current = ""
    for ch in line:
        if ch == " " or ch == "\t" or ch == "\r" or ch == "\n":
            if current != "":
                fields.append(current)
                current = ""
        else:
            current += ch
    if current != "":
        fields.append(current)
    return fields


def parse_int(token, low, high):
    """Return (status, value): 0 ok, 1 syntax error, 2 out of range."""
    if token is None or token == "":
        return (1, 0)
    for ch in token:
        if ch < "0" or ch > "9":
            return (1, 0)
    value = 0
    for ch in token:
        value = value * 10 + (ord(ch) - 48)
        if value > INT_CAP:
            return (2, 0)
    if value < low or value > high:
        return (2, 0)
    return (0, value)


def valid_word(token, max_len):
    """Accept alphanumeric words with underscores and dashes only."""
    if token is None or len(token) == 0 or len(token) > max_len:
        return False
    for ch in token:
        if ch.isalpha() or ch.isdigit() or ch == "_" or ch == "-":
            continue
        return False
    return True


def require_int(token, low, high):
    """Validate an integer token and print the canonical error when invalid."""
    status, value = parse_int(token, low, high)
    if status == 1:
        print("ERR ARG")
        return None
    if status == 2:
        print("ERR RANGE")
        return None
    return value


def parse_capacity(token):
    return require_int(token, 1, 1000)


def parse_zone(token):
    return require_int(token, 0, 999)


def parse_priority(token):
    return require_int(token, 0, 9)
