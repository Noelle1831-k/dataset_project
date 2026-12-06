"""Line tokenizing and strict primitive validation helpers."""

ID_MAX = 16
NAME_MAX = 24
INT_MAX_LEN = 9


def split_tokens(line):
    return line.split()


def is_word(tok, limit):
    if len(tok) == 0 or len(tok) > limit:
        return False
    i = 0
    while i < len(tok):
        ch = tok[i]
        if not (("a" <= ch <= "z") or ("A" <= ch <= "Z") or ("0" <= ch <= "9") or ch == "_" or ch == "-"):
            return False
        i += 1
    return True


def is_id(tok):
    return is_word(tok, ID_MAX)


def is_name(tok):
    return is_word(tok, NAME_MAX)


def parse_int(tok):
    if len(tok) == 0 or len(tok) > INT_MAX_LEN:
        return None
    i = 0
    if tok[0] == "-":
        i = 1
        if len(tok) == 1:
            return None
    while i < len(tok):
        ch = tok[i]
        if ch < "0" or ch > "9":
            return None
        i += 1
    value = 0
    i = 0
    if tok[0] == "-":
        i = 1
    while i < len(tok):
        value = value * 10 + (ord(tok[i]) - 48)
        i += 1
    if tok[0] == "-":
        value = -value
    return value


def in_range(value, low, high):
    if value is None:
        return False
    if value < low or value > high:
        return False
    return True


def parse_ranged(tok, low, high):
    """Return a validated integer or None when syntax/range fails."""
    value = parse_int(tok)
    if not in_range(value, low, high):
        return None
    return value
