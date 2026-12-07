"""Tokenizing and strict ASCII-safe validation helpers."""

MAX_ID_LEN = 16
MAX_TAG_LEN = 24


def split_line(line):
    stripped = line.strip()
    if not stripped:
        return []
    return stripped.split()


def is_ascii_alnum(ch):
    if "a" <= ch <= "z":
        return True
    if "A" <= ch <= "Z":
        return True
    return "0" <= ch <= "9"


def is_valid_id(tok):
    if not tok or len(tok) > MAX_ID_LEN:
        return False
    index = 0
    while index < len(tok):
        ch = tok[index]
        if not is_ascii_alnum(ch) and ch != "_" and ch != "-":
            return False
        index += 1
    return True


def parse_int(tok):
    if not tok:
        return (False, 0)
    index = 0
    sign = 1
    if tok[0] == "+" or tok[0] == "-":
        if tok[0] == "-":
            sign = -1
        index = 1
        if index >= len(tok):
            return (False, 0)
    value = 0
    while index < len(tok):
        ch = tok[index]
        if ch < "0" or ch > "9":
            return (False, 0)
        value = value * 10 + (ord(ch) - 48)
        if value > 1000000000:
            return (False, 0)
        index += 1
    return (True, sign * value)


def parse_int_in(tok, low, high):
    ok, value = parse_int(tok)
    if not ok:
        return (False, 0)
    if value < low or value > high:
        return (False, 0)
    return (True, value)


def is_valid_tag(tok):
    if not tok:
        return False
    return 1 <= len(tok) <= MAX_TAG_LEN
